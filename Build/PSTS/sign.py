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
import time
import secrets


class sign:
    def __init__(self, argv):
        self.version = "0.4"
        self.inhibit_messages = False # set to true for requests to inhibit messages in command line mode
        self.hash_algorithms_dict = tf.load_json_file("hash_algorithms.json")
        self.ds_alg_dict = tf.load_json_file("pkcs_subtypes_dict.json")
        self.ecdsa_curve_dict = tf.load_json_file("ecdsa_curves.json")
        self.working_folder = ""
        self.output_filename = ""
        self.parse_command_line(sys.argv)

    def parse_command_line(self, command_line_list):
        infile = ""
        has_infile = False
        inkey = ""
        has_inkey = False
        hashalg = ""
        has_hash = False
        timversion = ""
        has_version = False
        tokenlen = ""
        has_token_len = False
        token = ""
        has_token = False
        dsalg = ""
        has_dsalg = False
        sig_format = ""
        has_format = False
        keyid = ""
        has_keyid = False
        align = 0
        has_align = False
        authcmd = ""
        has_authcmd = False
        challenge = ""
        has_challenge = False
        working_folder_set = False
        has_outfile = False

        if len(command_line_list) <= 1:
            print(tf.get_delimited_segment_from_helpfile("help_install"))
            print(tf.get_delimited_segment_from_helpfile("help_sign"))
            exit(0)
        else:
            for i in range (0, len(command_line_list)):
                if command_line_list[i].lower() == "-in_file":
                    infile = command_line_list[i+1].replace("\"", "")
                    has_infile = True
                elif command_line_list[i].lower() == "-out_file":
                    self.output_filename = command_line_list[i+1].replace("\"", "")
                    has_outfile = True
                elif command_line_list[i].lower() == "-authcmd":
                    authcmd = command_line_list[i+1]
                    has_authcmd = True
                elif command_line_list[i].lower() == "-challenge":
                    challenge = command_line_list[i+1].replace("\"", "")
                    has_challenge = True
                elif command_line_list[i].lower() == "-in_key":
                    inkey = command_line_list[i+1].replace("\"", "")
                    has_inkey = True
                elif command_line_list[i].lower() == "-hash":
                    hashalg = command_line_list[i+1]
                    has_hash = True
                elif command_line_list[i].lower() == "-tim_version":
                    timversion = command_line_list[i+1]
                    has_version = True
                elif command_line_list[i].lower() == "-token_length":
                    tokenlen = command_line_list[i+1]
                    has_token_len = True
                elif command_line_list[i].lower() == "-token":
                    token = command_line_list[i+1]
                    has_token = True
                elif command_line_list[i].lower() == "-ds_alg":
                    dsalg = command_line_list[i+1]
                    has_dsalg = True
                elif command_line_list[i].lower() == "-format":
                    sig_format = command_line_list[i+1]
                    has_format = True
                elif command_line_list[i].lower() == "-key_id":
                    keyid = command_line_list[i+1]
                    has_keyid = True
                elif command_line_list[i].lower() == "-help":
                    print(tf.get_delimited_segment_from_helpfile("help_sign"))
                elif command_line_list[i].lower() == "-about":
                    print(self.version)
                    exit(0)
                elif command_line_list[i].lower() == "-quiet":
                    self.inhibit_messages = True
                elif command_line_list[i].lower() == "-working":
                    self.working_folder = command_line_list[i+1]
                    tf.create_new_working_folder(self.working_folder)
                    working_folder_set = True
                elif command_line_list[i] == "-align":
                    align = int(command_line_list[i+1])
                    has_align = True

        # check for params
        # check for working folder and create if not specified
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages)
        if not has_infile and not has_authcmd:
            tf.message("Either an in_file or an authcmd must be specified. Use -in_file or -authcmd parameters to specify.", "fatal", False)
        if has_infile and has_authcmd:
            tf.message("-in_file and -authcmd cannot be used at the same time.", "fatal", False)
        if has_authcmd and not has_challenge:
            tf.message("Use of -authcmd requires the use of -challenge.", "info", self.inhibit_messages)
            challenge = secrets.token_hex(12)
            has_challenge = True
            tf.message("Automatically generating challenge of: " + challenge, "info", self.inhibit_messages)
        if not has_format:
            tf.message("Format has not been specified! Use -format to specify.", "fatal", False)
        if not has_inkey:
            tf.message("Input key has not been specified! Use -in_key to specify a PEM formatted signing key.", "fatal", False)
        if not has_dsalg:
            tf.message("The DS algorithm has not been specified! Use -ds_alg to specify.", "fatal", False)
        if not has_token_len:
            tf.message("The Token Length has not been specified! Use -token_length to specify.", "fatal", False)
        if not has_token:
            tf.message("The Token has not been specified! Use -token to specify.", "fatal", False)
        if not has_hash:
            tf.message("The hash algorithm has not been specified! Use -hash to specify.", "fatal", False)
        if not has_version:
            tf.message("The version has not been specified! Use -tim_version to specify.", "fatal", False)
        if not has_keyid:
            tf.message("The key ID has not been specified! Use -key_id to specify.", "fatal", False)

        if has_infile:
            if sig_format == "timv4_nt":
                message_only = False
                self.sign_timv4_nt_mo(infile, inkey, keyid, hashalg, dsalg, timversion, tokenlen, token, message_only, align, has_outfile)
            elif sig_format == "timv4_mo":
                message_only = True
                self.sign_timv4_nt_mo(infile, inkey, keyid, hashalg, dsalg, timversion, tokenlen, token, message_only, align, has_outfile)
            elif sig_format == "timv4":
                self.sign_timv4(infile, inkey, keyid, hashalg, dsalg, tokenlen, token, align, has_outfile)
            else:
                tf.message("Unknown signature format of: \'" + sig_format + "\'. Unable to complete operations.", "fatal", False)
        else: # we must be doing an authcmd
            self.sign_auth_command(authcmd, challenge, inkey, keyid, hashalg, dsalg, timversion, tokenlen, token, align)

    def sign_auth_command(self, authcmd, challenge, inkey, keyid, hashalg, dsalg, timversion, tokenlen, token, align):
        authcmd_bytes = tf.universal_convert_string_to_LE_bytes(authcmd, 4)
        challenge_bytes = tf.get_token_bytes(challenge, 12) # force token bytes processing to 96 bits for challenge bytes
        keyid_bytes = tf.universal_convert_string_to_LE_bytes(keyid, 4)
        hash_alg_bytes = tf.convert_int_to_little_endian(self.hash_algorithms_dict.get(hashalg, 9999), 4)
        dsalg_bytes = tf.convert_int_to_little_endian(self.ds_alg_dict.get(dsalg, 9999), 2)
        version_bytes = tf.universal_convert_string_to_LE_bytes(timversion, 4)
        tokenlen_bytes, tokenlen_int = tf.universal_return_string_to_LE_bytes_and_int(tokenlen, 4)
        token_bytes = tf.get_token_bytes(token, tokenlen_int)

         # construct the key block
        # analyze the key
        keytype_str, keysize_int, curve_str = tf.interrogate_pem_key(inkey, self.working_folder)
        if keytype_str == "RSA":
            # build an rsa key with token block
            ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("RSAT"), 4)
            opcode_bytes = tf.convert_int_to_little_endian(32, 2)
            mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(inkey, self.working_folder)
            keyblock_size = 28 + tokenlen_int + len(mod_bytes) + len(pub_bytes)
            keyblock_size_bytes = tf.convert_int_to_little_endian(keyblock_size, 2)
            full_key_block_bytes = ascii_bytes + opcode_bytes + keyblock_size_bytes + keyid_bytes + \
                tokenlen_bytes + tf.convert_int_to_little_endian(1,2) + dsalg_bytes + hash_alg_bytes + \
                    tf.convert_int_to_little_endian(keysize_int, 4) + pub_bytes + mod_bytes + token_bytes

            # build the signature structure
            sig_ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("DSNT"), 4)
            sig_op_bytes = tf.convert_int_to_little_endian(31, 2)
            sig_block_size_bytes = tf.convert_int_to_little_endian(20 + int(keysize_int / 8), 2)

            # got all the bytes here to sign. sign the blob.
            bytes_to_sign = authcmd_bytes + challenge_bytes + tf.convert_int_to_little_endian(0, 16)

            signature_bytes = tf.get_digital_signature_of_bytestream(bytes_to_sign, inkey, hashalg, dsalg, self.working_folder)
            output_filename = "rsa_signed_authcmd_" + tf.create_time_stamp() + ".bin"
            output_path = os.path.join(self.working_folder, output_filename)
            completed_bytes = bytes_to_sign + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + keyid_bytes + hash_alg_bytes + version_bytes + signature_bytes

            if not align == 0:
                completed_bytes = tf.pad_bytes_to_alignment(completed_bytes, align)
            else:
                pass

            tf.output_bytes_as_file(completed_bytes, output_path)
            tf.message("Created: " + output_path, "info", self.inhibit_messages)
            tf.message("Created Raw DER formatted digital signature at: " + str(os.path.join(self.working_folder, "tempsignature.bin")), "info", self.inhibit_messages)


        elif keytype_str == "ECDSA":
            # build an ecdsa key with token block
             # build an rsa key with token block
            ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("ECKT"), 4)
            opcode_bytes = tf.convert_int_to_little_endian(32, 2)
            x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(inkey, self.working_folder)
            curve_bytes = tf.convert_int_to_little_endian(self.ecdsa_curve_dict.get(curve_str, 9999), 2)
            keyblock_size = 28 + tokenlen_int + len(x_bytes) + len(y_bytes)
            keyblock_size_bytes = tf.convert_int_to_little_endian(keyblock_size, 2)
            full_key_block_bytes = ascii_bytes + opcode_bytes + keyblock_size_bytes + keyid_bytes + \
                tokenlen_bytes + tf.convert_int_to_little_endian(2,2) + curve_bytes + hash_alg_bytes + \
                    tf.convert_int_to_little_endian(keysize_int, 4) + x_bytes + y_bytes + token_bytes

            # build the signature structure
            sig_ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("DSNT"), 4)
            sig_op_bytes = tf.convert_int_to_little_endian(31, 2)
            # compute the signature size by key size
            translate_ecdsa_sig_dict = {256:64, 384:96, 521:136}
            ec_sig_size = translate_ecdsa_sig_dict.get(keysize_int, 9999)
            sig_block_size_bytes = tf.convert_int_to_little_endian(20 + ec_sig_size, 2)

            # got all the bytes here to sign. sign the blob.
            bytes_to_sign = authcmd_bytes + challenge_bytes + tf.convert_int_to_little_endian(0, 16)

            signature_bytes = tf.get_digital_signature_of_bytestream(bytes_to_sign, inkey, hashalg, dsalg, self.working_folder)
            output_filename = "ecdsa_signed_authcmd_" + tf.create_time_stamp() + ".bin"
            output_path = os.path.join(self.working_folder, output_filename)
            completed_bytes = bytes_to_sign + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + keyid_bytes + hash_alg_bytes + version_bytes + signature_bytes

            if not align == 0:
               completed_bytes = tf.pad_bytes_to_alignment(completed_bytes, align)
            else:
                pass

            tf.output_bytes_as_file(completed_bytes, output_path)
            tf.message("Created: " + output_path, "info", self.inhibit_messages)
            tf.message("Created Raw DER formatted digital signature at: " + str(os.path.join(self.working_folder, "tempsignature.bin")), "info", self.inhibit_messages)

        else:
            tf.message("Key is neither a private RSA or ECDSA key. Cannot perform digital signature.", "fatal", False)

    def sign_timv4_nt_mo(self, infile, inkey, keyid, hashalg, dsalg, timversion, tokenlen, token, message_only, align, has_outfile):
        infile_bytes = tf.input_file_as_bytes(infile)
        keyid_bytes = tf.universal_convert_string_to_LE_bytes(keyid, 4)
        hash_alg_bytes = tf.convert_int_to_little_endian(self.hash_algorithms_dict.get(hashalg, 9999), 4)
        dsalg_bytes = tf.convert_int_to_little_endian(self.ds_alg_dict.get(dsalg, 9999), 2)
        version_bytes = tf.universal_convert_string_to_LE_bytes(timversion, 4)
        tokenlen_bytes, tokenlen_int = tf.universal_return_string_to_LE_bytes_and_int(tokenlen, 4)
        token_bytes = tf.get_token_bytes(token, tokenlen_int)

        # construct the key block
        # analyze the key
        keytype_str, keysize_int, curve_str = tf.interrogate_pem_key(inkey, self.working_folder)
        if keytype_str == "RSA":
            # build an rsa key with token block
            ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("RSAT"), 4)
            opcode_bytes = tf.convert_int_to_little_endian(32, 2)
            mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(inkey, self.working_folder)
            keyblock_size = 28 + tokenlen_int + len(mod_bytes) + len(pub_bytes)
            keyblock_size_bytes = tf.convert_int_to_little_endian(keyblock_size, 2)
            full_key_block_bytes = ascii_bytes + opcode_bytes + keyblock_size_bytes + keyid_bytes + \
                tokenlen_bytes + tf.convert_int_to_little_endian(1,2) + dsalg_bytes + hash_alg_bytes + \
                    tf.convert_int_to_little_endian(keysize_int, 4) + pub_bytes + mod_bytes + token_bytes

            # build the signature structure
            sig_ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("DSNT"), 4)
            sig_op_bytes = tf.convert_int_to_little_endian(31, 2)
            sig_block_size_bytes = tf.convert_int_to_little_endian(20 + int(keysize_int / 8), 2)

            # got all the bytes here to sign. sign the blob.
            if not message_only:
                bytes_to_sign = infile_bytes + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + \
                keyid_bytes + hash_alg_bytes + version_bytes
            else:
                bytes_to_sign = infile_bytes

            signature_bytes = tf.get_digital_signature_of_bytestream(bytes_to_sign, inkey, hashalg, dsalg, self.working_folder)
            if not has_outfile:
                output_filename = "rsa_signed_image_" + tf.create_time_stamp() + ".bin"
            else:
                output_filename = self.output_filename
            output_path = os.path.join(self.working_folder, output_filename)
            completed_bytes = infile_bytes + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + keyid_bytes + hash_alg_bytes + version_bytes + signature_bytes

            if not align == 0:
                completed_bytes = tf.pad_bytes_to_alignment(completed_bytes, align)
            else:
                pass

            tf.output_bytes_as_file(completed_bytes, output_path)
            tf.message("Created: " + output_path, "info", self.inhibit_messages)
            tf.message("Created Raw DER formatted digital signature at: " + str(os.path.join(self.working_folder, "tempsignature.bin")), "info", self.inhibit_messages)

        elif keytype_str == "ECDSA":
            # build an ecdsa key with token block
             # build an rsa key with token block
            ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("ECKT"), 4)
            opcode_bytes = tf.convert_int_to_little_endian(32, 2)
            x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(inkey, self.working_folder)
            curve_bytes = tf.convert_int_to_little_endian(self.ecdsa_curve_dict.get(curve_str, 9999), 2)
            keyblock_size = 28 + tokenlen_int + len(x_bytes) + len(y_bytes)
            keyblock_size_bytes = tf.convert_int_to_little_endian(keyblock_size, 2)
            full_key_block_bytes = ascii_bytes + opcode_bytes + keyblock_size_bytes + keyid_bytes + \
                tokenlen_bytes + tf.convert_int_to_little_endian(2,2) + curve_bytes + hash_alg_bytes + \
                    tf.convert_int_to_little_endian(keysize_int, 4) + x_bytes + y_bytes + token_bytes

            # build the signature structure
            sig_ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("DSNT"), 4)
            sig_op_bytes = tf.convert_int_to_little_endian(31, 2)
            # compute the signature size by key size
            translate_ecdsa_sig_dict = {256:64, 384:96, 521:136}
            ec_sig_size = translate_ecdsa_sig_dict.get(keysize_int, 9999)
            sig_block_size_bytes = tf.convert_int_to_little_endian(20 + ec_sig_size, 2)

            # got all the bytes here to sign. sign the blob.
            if not message_only:
                bytes_to_sign = infile_bytes + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + \
                keyid_bytes + hash_alg_bytes + version_bytes
            else:
                bytes_to_sign = infile_bytes

            signature_bytes = tf.get_digital_signature_of_bytestream(bytes_to_sign, inkey, hashalg, dsalg, self.working_folder)
            if not has_outfile:
                output_filename = "ecdsa_signed_image_" + tf.create_time_stamp() + ".bin"
            else:
                output_filename = self.output_filename
            output_path = os.path.join(self.working_folder, output_filename)
            completed_bytes = infile_bytes + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + keyid_bytes + hash_alg_bytes + version_bytes + signature_bytes

            if not align == 0:
               completed_bytes = tf.pad_bytes_to_alignment(completed_bytes, align)
            else:
                pass

            tf.output_bytes_as_file(completed_bytes, output_path)
            tf.message("Created: " + output_path, "info", self.inhibit_messages)
            tf.message("Created Raw DER formatted digital signature at: " + str(os.path.join(self.working_folder, "tempsignature.bin")), "info", self.inhibit_messages)

        else:
            tf.message("Key is neither a private RSA or ECDSA key. Cannot perform digital signature.", "fatal", False)


    def sign_timv4(self, infile, inkey, keyid, hashalg, dsalg, tokenlen, token, align, has_outfile):
        infile_bytes = tf.input_file_as_bytes(infile)
        keyid_bytes = tf.universal_convert_string_to_LE_bytes(keyid, 4)
        hash_alg_bytes = tf.convert_int_to_little_endian(self.hash_algorithms_dict.get(hashalg, 9999), 4)
        dsalg_bytes = tf.convert_int_to_little_endian(self.ds_alg_dict.get(dsalg, 9999), 2)
        tokenlen_bytes, tokenlen_int = tf.universal_return_string_to_LE_bytes_and_int(tokenlen, 4)
        token_bytes = tf.get_token_bytes(token, tokenlen_int)

        # construct the key block
        # analyze the key
        keytype_str, keysize_int, curve_str = tf.interrogate_pem_key(inkey, self.working_folder)
        if keytype_str == "RSA":
            # build an rsa key with token block
            ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("RSAK"), 4)
            opcode_bytes = tf.convert_int_to_little_endian(10, 2)
            mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(inkey, self.working_folder)
            keyblock_size = 24 + len(mod_bytes) + len(pub_bytes)
            keyblock_size_bytes = tf.convert_int_to_little_endian(keyblock_size, 2)
            full_key_block_bytes = ascii_bytes + opcode_bytes + keyblock_size_bytes + keyid_bytes + \
                tf.convert_int_to_little_endian(1,2) + dsalg_bytes + hash_alg_bytes + \
                    tf.convert_int_to_little_endian(keysize_int, 4) + pub_bytes + mod_bytes

            # build the signature structure
            sig_ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("DSIG"), 4)
            sig_op_bytes = tf.convert_int_to_little_endian(6, 2)
            sig_block_size_bytes = tf.convert_int_to_little_endian(20 + tokenlen_int + (keysize_int / 8), 2)

            # got all the bytes here to sign. sign the blob.
            bytes_to_sign = infile_bytes + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + \
            keyid_bytes + hash_alg_bytes + tokenlen_bytes + token_bytes

            signature_bytes = tf.get_digital_signature_of_bytestream(bytes_to_sign, inkey, hashalg, dsalg, self.working_folder)
            if not has_outfile:
                output_filename = "rsa_signed_image_" + tf.create_time_stamp() + ".bin"
            else:
                output_filename = self.output_filename
            output_path = os.path.join(self.working_folder, output_filename)
            completed_bytes = bytes_to_sign + signature_bytes

            if not align == 0:
                completed_bytes = tf.pad_bytes_to_alignment(completed_bytes, align)
            else:
                pass

            tf.output_bytes_as_file(completed_bytes, output_path)
            tf.message("Created: " + output_path, "info", self.inhibit_messages)
            tf.message("Created Raw DER formatted digital signature at: " + str(os.path.join(self.working_folder, "tempsignature.bin")), "info", self.inhibit_messages)

        elif keytype_str == "ECDSA":
            # build an ecdsa key with token block
             # build an rsa key with token block
            ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("ECKY"), 4)
            opcode_bytes = tf.convert_int_to_little_endian(10, 2)
            x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(inkey, self.working_folder)
            curve_bytes = tf.convert_int_to_little_endian(self.ecdsa_curve_dict.get(curve_str, 9999), 2)
            keyblock_size = 24 +  len(x_bytes) + len(y_bytes)
            keyblock_size_bytes = tf.convert_int_to_little_endian(keyblock_size, 2)
            full_key_block_bytes = ascii_bytes + opcode_bytes + keyblock_size_bytes + keyid_bytes + \
                tf.convert_int_to_little_endian(2,2) + curve_bytes + hash_alg_bytes + \
                    tf.convert_int_to_little_endian(keysize_int, 4) + x_bytes + y_bytes

            # build the signature structure
            sig_ascii_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("DSIG"), 4)
            sig_op_bytes = tf.convert_int_to_little_endian(6, 2)
            # compute the signature size by key size
            translate_ecdsa_sig_dict = {256:64, 384:96, 521:136}
            ec_sig_size = translate_ecdsa_sig_dict.get(keysize_int, 9999)
            sig_block_size_bytes = tf.convert_int_to_little_endian(20 + tokenlen_int + ec_sig_size, 2)

            # got all the bytes here to sign. sign the blob.
            bytes_to_sign = infile_bytes + full_key_block_bytes + sig_ascii_bytes + sig_op_bytes + sig_block_size_bytes + \
            keyid_bytes + hash_alg_bytes + tokenlen_bytes + token_bytes

            signature_bytes = tf.get_digital_signature_of_bytestream(bytes_to_sign, inkey, hashalg, dsalg, self.working_folder)
            if not has_outfile:
                output_filename = "ecdsa_signed_image_" + tf.create_time_stamp() + ".bin"
            else:
                output_filename = self.output_filename
            output_path = os.path.join(self.working_folder, output_filename)
            completed_bytes = bytes_to_sign + signature_bytes

            if not align == 0:
                completed_bytes = tf.pad_bytes_to_alignment(completed_bytes, align)
            else:
                pass

            tf.output_bytes_as_file(completed_bytes, output_path)
            tf.message("Created: " + output_path, "info", self.inhibit_messages)
            tf.message("Created Raw DER formatted digital signature at: " + os.path.join(self.working_folder, "tempsignature.bin"), "info", self.inhibit_messages)

        else:
            tf.message("Key is neither a private RSA or ECDSA key. Cannot perform digital signature.", "fatal", False)

program = sign(sys.argv)
