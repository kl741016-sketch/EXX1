#!/usr/bin/env python3
# ******************************************************************************
# Copyright (c) 2020 Marvell.  All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell’s standard Limited Use License Agreement
# ******************************************************************************

import os.path
from os import path
from pathlib import Path
import re
import sys
import subprocess
import base64
import os
import binascii
import json
import tf_utils as tf
import io
from contextlib import redirect_stdout
from io import StringIO
import secrets


from cryptography.hazmat.primitives.ciphers import (
    Cipher, algorithms, modes
)
from cryptography.hazmat.backends import default_backend
from cryptography.hazmat.primitives.keywrap import (
    aes_key_unwrap, aes_key_wrap
)
from cryptography.hazmat.backends.openssl import aead

class encrypt:
    def __init__(self, argv):
        self.version = "0.7"
        self.inhibit_messages = False
        self.modes_list = ["gcm", "ctr", "cbc"]
        self.keyid_subval_dict = {"gcm":7,"ctr":2,"cbc":1}
        self.working_folder = ""

        self.parse_command_line(sys.argv)

    def parse_command_line(self, command_line_list):
        in_file = ""
        out_file = ""
        mode = ""
        tag_length = 0
        in_iv = ""
        in_aad = ""
        apply_header = False
        apply_legacy_header = False
        has_token_length = False
        has_token = False
        has_keyid = False
        has_iv = False
        has_aad = False
        has_mode = False
        has_key = False
        has_infile = False
        has_outfile = False
        encryption_key_bytes = bytearray()
        is_l0kek = False
        key_id = 0
        real_key_id = 0
        token_data_str = ""
        token_length = 0
        token_bytes = bytearray()
        eihs_bytes = bytearray()
        working_folder_set = False

        if len(command_line_list) <= 1:
            print(tf.get_delimited_segment_from_helpfile("help_install"))
            print(tf.get_delimited_segment_from_helpfile("help_encrypt"))
            exit(0)
        else:
            for i in range(0, len(command_line_list)):
                if command_line_list[i].lower() == "-help":
                    print(tf.get_delimited_segment_from_helpfile("help_encrypt"))
                    exit(0)
                elif command_line_list[i] == "-about":
                    print(self.version)
                    exit(0)
                elif command_line_list[i].lower() == "-working":
                    self.working_folder = command_line_list[i+1]
                    tf.create_new_working_folder(self.working_folder)
                    working_folder_set = True
                elif command_line_list[i].lower() == "-in_file":
                    in_file = command_line_list[i+1].replace("\"", "")
                    if not os.path.exists(in_file):
                        tf.message("Invalid file path of: " + in_file , "fatal", False)
                    has_infile = True
                elif command_line_list[i].lower() == "-out_file":
                    out_file = command_line_list[i+1]
                    out_file = os.path.join(self.working_folder, out_file)
                    has_outfile = True
                elif command_line_list[i].lower() == "-mode":
                    mode = command_line_list[i+1]
                    if not mode in self.modes_list:
                        tf.message("Invalid encryption scheme of " + mode + " specified!\nPlease use one of: " + str(self.modes_list), "fatal",False)
                    has_mode = True
                elif command_line_list[i].lower() == "-header":
                    apply_header = True
                elif command_line_list[i].lower() == "-header_legacy":
                    apply_legacy_header = True
                elif command_line_list[i].lower() == "-in_key":
                    in_key = command_line_list[i+1]
                    if not os.path.exists(in_key):
                        tf.message("Invalid path to key at: " + in_key, "fatal", False)
                    encryption_key_bytes = tf.decode_base64_to_binary(in_key)
                    has_key = True
                elif command_line_list[i].lower() == "-key_id":
                    key_id_str = command_line_list[i+1]
                    dummy, key_id = tf.universal_return_string_to_LE_bytes_and_int(key_id_str, 4)
                    # check for valid id below
                    has_keyid = True
                elif command_line_list[i].lower() == "-is_l0kek":
                    is_l0kek = True
                elif command_line_list[i].lower() == "-in_iv":
                    in_iv = command_line_list[i+1]
                    if not os.path.exists(in_iv):
                        tf.message("Invalid path to IV at: " + in_iv, "fatal", False)
                    has_iv = True
                elif command_line_list[i].lower() == "-in_aad":
                    in_aad = command_line_list[i+1]
                    if not os.path.exists(in_aad):
                        tf.message("Invalid path to AAD at: " + in_aad, "fatal", False)
                    has_aad = True
                elif command_line_list[i].lower() == "-token_length":
                    token_length_str = command_line_list[i+1]
                    dummy, token_length = tf.universal_return_string_to_LE_bytes_and_int(token_length_str, 4)
                    has_token_length = True
                elif command_line_list[i].lower() == "-token":
                    token_data_str = command_line_list[i+1]
                    has_token = True
                    # compute token data below and ensure that token length is specified.
                elif command_line_list[i].lower() == "-quiet":
                    self.inhibit_messages = True

        # check for proper sets of parameters
        # check for working folder and create if not specified
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages)

        if apply_header and apply_legacy_header:
            tf.message("Both eHSM header and Legacy header have been specified! Please pick one or the other!", "fatal", False)
        if not has_key:
            tf.message("No AES key specified! Use -in_key to specify a path to a Base64 encoded AES key.", "fatal", False)
        if not has_iv:
            tf.message("No IV specified! Use -in_iv to specify a path to a binary IV file.", "fatal", False)
        if not has_infile:
            tf.message("No infile specified! Use -in_file to specify a file to encrypt.", "fatal", False)
        if not has_mode:
            tf.message("No Encryption Scheme selected! Use -mode to select one of " + str(self.modes_list), "fatal", False)
        if not mode in self.modes_list:
            tf.message("Unknown encryption mode selected! Please use one of " + str(self.modes_list), "fatal", False)
        if mode.lower() == "gcm":
            if not has_aad:
                tf.message("GCM encryption mode requires an AAD! Please use -in_aad to specify a path to the binary aad file.", "fatal", False)
        if not has_outfile:
            outfile_name = mode + "_encrypted_file_" + tf.create_time_stamp() + ".bin"
            out_file = os.path.join(self.working_folder, outfile_name)
        if apply_header:
            if not has_keyid:
                tf.message("A Key ID in the range of 0 to 0xffffff is required for a header to be applied!\nPlease use -key_id to specify the key ID.", "fatal", False)
            else:
                if is_l0kek:
                    # make sure that the keyid doesn't already have bit 31 set. If it does, then leave it alone.
                    kekbit = (key_id & 1 << 31) >> 31
                    if not kekbit == 1:
                        real_key_id = (1 << 31) + key_id
                    else:
                        real_key_id = key_id
                else:
                    real_key_id = key_id

            if not has_token_length:
                tf.message("A token length is required for a header to be applied!\nPlease use -token_length to specify the size of the token,", "fatal", False)
            if not has_token:
                tf.message("A token is required for a header to be applied!\nUse -token to specify a token.", "fatal", False)

            # if we have a token length and token string construct the token
            token_bytes = tf.get_token_bytes(token_data_str, token_length)

        # do the work

        out_file = path.join(self.working_folder, out_file)

        if mode.lower() == "gcm":
            infile_bytes = tf.input_file_as_bytes(in_file)
            iv_bytes = tf.input_file_as_bytes(in_iv)
            aad_bytes = tf.input_file_as_bytes(in_aad)
            aad_length = len(aad_bytes)
            encrypted_file_bytes = self.encrypt_gcm(encryption_key_bytes, infile_bytes, iv_bytes, aad_bytes)
            encrypted_file_size = len(encrypted_file_bytes)

            if apply_header:
                eihs_bytes = self.build_EIHS(mode, encryption_key_bytes, iv_bytes, aad_length, aad_bytes, token_length, token_bytes, real_key_id, encrypted_file_size  )
            elif apply_legacy_header: # using the eihs_bytes variable for the ECIH header
                eihs_bytes = self.build_ECIH(iv_bytes, aad_length, aad_bytes, encrypted_file_size)
            #return eihs_bytes + encrypted_file_bytes
            tf.output_bytes_as_file(eihs_bytes + encrypted_file_bytes, out_file)
            tf.message("Created File: " + out_file, "info", self.inhibit_messages)

        if mode.lower() == "ctr":
            infile_bytes = tf.input_file_as_bytes(in_file)
            iv_bytes = tf.input_file_as_bytes(in_iv)
            aad_bytes = tf.convert_int_to_little_endian(0, 4)
            aad_length = 0
            encrypted_file_bytes = self.encrypt_ctr(encryption_key_bytes, infile_bytes, iv_bytes, out_file)
            encrypted_file_size = len(encrypted_file_bytes)

            if apply_header:
                eihs_bytes = self.build_EIHS(mode, encryption_key_bytes, iv_bytes, aad_length, aad_bytes, token_length, token_bytes, real_key_id, encrypted_file_size  )
            elif apply_legacy_header: # using the eihs_bytes variable for the ECIH header
                eihs_bytes = self.build_ECIH(iv_bytes, aad_length, aad_bytes, encrypted_file_size)
            #return eihs_bytes + encrypted_file_bytes
            tf.output_bytes_as_file(eihs_bytes + encrypted_file_bytes, out_file)
            tf.message("Created File: " + out_file, "info", self.inhibit_messages)

        if mode.lower() == "cbc":
            infile_bytes = tf.input_file_as_bytes(in_file)
            iv_bytes = tf.input_file_as_bytes(in_iv)
            aad_bytes = tf.convert_int_to_little_endian(0, 4)
            aad_length = 0
            encrypted_file_bytes = self.encrypt_cbc(encryption_key_bytes, infile_bytes, iv_bytes, out_file)
            encrypted_file_size = len(encrypted_file_bytes)

            if apply_header:
                eihs_bytes = self.build_EIHS(mode, encryption_key_bytes, iv_bytes, aad_length, aad_bytes, token_length, token_bytes, real_key_id, encrypted_file_size  )
            elif apply_legacy_header: # using the eihs_bytes variable for the ECIH header
                eihs_bytes = self.build_ECIH(iv_bytes, aad_length, aad_bytes, encrypted_file_size)
            #return eihs_bytes + encrypted_file_bytes
            tf.output_bytes_as_file(eihs_bytes + encrypted_file_bytes, out_file)
            tf.message("Created File: " + out_file, "info", self.inhibit_messages)

    def encrypt_gcm(self, key, plaintext, iv, associated_data):
        '''
        key is a binary key.
        plaintext is a byte array.
        IV is a byte array.
        associated data is a byte array

        '''
        encryptor = Cipher(
        algorithms.AES(key),
        modes.GCM(iv), backend = default_backend()
        ).encryptor()
        # associated_data will be authenticated but not encrypted,
        # it must also be passed in on decryption.
        encryptor.authenticate_additional_data(associated_data)
        # Encrypt the plaintext and get the associated ciphertext.
        # GCM does not require padding.
        ciphertext = encryptor.update(plaintext) + encryptor.finalize()
        #print("debug --- tag: " + str(binascii.hexlify(encryptor.tag)))
        fulldata = ciphertext + encryptor.tag
        #print ("full data: " + str(binascii.hexlify(fulldata)))
        #return (iv, ciphertext, encryptor.tag)
        return fulldata

    def encrypt_ctr(self, key, plaintext, iv, out_file_name):
        '''
        Uses OpenSSL to do the encryption.
        The key needs to be handed in as a byte array but needs to beconverted to a hex string for openssl.
        The IV needs to be handed in as a byte array but needs to be converted to a raw hex string for openssl.
        The infile to be handed in as a string, needs to be converted to a file.
        '''
        # convert the key to a raw hex string.
        key_length = len(key)
        key_as_hex = binascii.hexlify(key)
        iv_as_hex = binascii.hexlify(iv)
        temp_enc_filename = "temp_file_to_encrypt.bin"
        temp_enc_file = os.path.join(self.working_folder, temp_enc_filename)
        tf.output_bytes_as_file(plaintext, temp_enc_file)
        ctr_alg_string_dict = {16:"-aes-128-ctr", 24:"-aes-192-ctr", 32:"-aes-256-ctr"}
        enc_alg = ctr_alg_string_dict.get(key_length, "Invalid Size")

        tf.call_openssl(["enc", enc_alg, "-in", temp_enc_file, "-out", out_file_name, "-K", key_as_hex, "-iv", iv_as_hex], self.inhibit_messages)
        fulldata = tf.input_file_as_bytes(out_file_name)
        return fulldata

    def encrypt_cbc(self, key, plaintext, iv, out_file_name):
        '''
        Uses OpenSSL to do the encryption.
        The key needs to be handed in as a byte array but needs to beconverted to a hex string for openssl.
        The IV needs to be handed in as a byte array but needs to be converted to a raw hex string for openssl.
        The infile to be handed in as a string, needs to be converted to a file.
        '''
        # convert the key to a raw hex string.
        key_length = len(key)
        key_as_hex = binascii.hexlify(key)
        iv_as_hex = binascii.hexlify(iv)
        temp_enc_filename = "temp_file_to_encrypt.bin"
        temp_enc_file = os.path.join(self.working_folder, temp_enc_filename)
        tf.output_bytes_as_file(plaintext, temp_enc_file)
        ctr_alg_string_dict = {16:"-aes-128-cbc", 24:"-aes-192-cbc", 32:"-aes-256-cbc"}
        enc_alg = ctr_alg_string_dict.get(key_length, "Invalid Size")

        tf.call_openssl(["enc", enc_alg, "-in", temp_enc_file, "-out", out_file_name, "-K", key_as_hex, "-iv", iv_as_hex], self.inhibit_messages)
        fulldata = tf.input_file_as_bytes(out_file_name)
        return fulldata

    def build_EIHS(self, mode, key_bytes, iv_bytes, aad_length, aad_bytes, token_size_int, token_bytes, version_int, enc_image_size ):
        mode_bytes = tf.convert_int_to_little_endian(self.keyid_subval_dict.get(mode, 9999), 2)
        iv_size = len(iv_bytes)
        iv_size_bytes = tf.convert_int_to_little_endian(iv_size, 4)
        key_size = len(key_bytes) * 8 # convert to bits
        key_size_bytes = tf.convert_int_to_little_endian(key_size, 4)
        aad_size = aad_length
        aad_size_bytes = tf.convert_int_to_little_endian(aad_size, 4)
        token_size_bytes = tf.convert_int_to_little_endian(token_size_int, 4)
        version_int_bytes = tf.convert_int_to_little_endian(version_int, 4)
        total_size = 40 + len(token_bytes) + len(iv_bytes) + aad_size
        block_header_ascii_bytes = tf.convert_int_to_little_endian( tf.convertASCII2Int("EIHS"), 4)
        block_opcode = tf.convert_int_to_little_endian(30, 2)

        # condition tag length on encryption mode
        if mode == "gcm":
            tag_length = 16
        else:
            tag_length = 0

        if not aad_size == 0:
            return block_header_ascii_bytes + block_opcode + tf.convert_int_to_little_endian(total_size, 2) + \
                tf.convert_int_to_little_endian(enc_image_size, 4) + tf.convert_int_to_little_endian(0, 2) + \
                    mode_bytes + key_size_bytes + iv_size_bytes + aad_size_bytes + token_size_bytes + \
                        tf.convert_int_to_little_endian(tag_length, 4) + version_int_bytes + token_bytes + iv_bytes + aad_bytes
        else:
            return block_header_ascii_bytes + block_opcode + tf.convert_int_to_little_endian(total_size, 2) + \
                tf.convert_int_to_little_endian(enc_image_size, 4) + tf.convert_int_to_little_endian(0, 2) + \
                    mode_bytes + key_size_bytes + iv_size_bytes + aad_size_bytes + token_size_bytes + \
                        tf.convert_int_to_little_endian(tag_length, 4) + version_int_bytes + token_bytes + iv_bytes

    def build_ECIH(self, iv_bytes, aad_length, aad_bytes, enc_image_size ):
        iv_size = len(iv_bytes)
        iv_size_bytes = tf.convert_int_to_little_endian(iv_size, 4)
        aad_size = aad_length
        aad_size_bytes = tf.convert_int_to_little_endian(aad_size, 4)
        total_size = 20 + len(iv_bytes) + aad_size
        block_header_ascii_bytes = tf.convert_int_to_little_endian( tf.convertASCII2Int("ECIH"), 4)
        block_opcode = tf.convert_int_to_little_endian(22, 2)

        if not aad_size == 0:
            return block_header_ascii_bytes + block_opcode + tf.convert_int_to_little_endian(total_size, 2) + \
                tf.convert_int_to_little_endian(enc_image_size, 4) + iv_size_bytes + aad_size_bytes + iv_bytes + aad_bytes
        else:
            return block_header_ascii_bytes + block_opcode + tf.convert_int_to_little_endian(total_size, 2) + \
                tf.convert_int_to_little_endian(enc_image_size, 4) + iv_size_bytes + aad_size_bytes + iv_bytes

program = encrypt(sys.argv)
