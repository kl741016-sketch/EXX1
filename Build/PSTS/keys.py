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




from cryptography.hazmat.primitives.ciphers import (
    Cipher, algorithms, modes
)
from cryptography.hazmat.backends import default_backend
from cryptography.hazmat.primitives.keywrap import (
    aes_key_unwrap, aes_key_wrap
)

class keys:
    def __init__(self, argv):
        self.version = "0.4"
        self.inhibit_messages = False # set to true for requests to inhibit messages in command line mode
        self.using_gui = False
        self.key_type = ""
        self.number_of_keys = 1
        self.input_format = ""
        self.output_format = ""
        self.key_size_bits = 0
        self.input_key_path = ""
        self.output_key_path = ""
        self.wrapping_key_path = ""
        self.keytypes_list = ["rsa", "ecdsa", "aes", "random_bytes"]
        self.curves_list = ["prime256v1", "secp384r1", "secp521r1"]
        self.valid_hash_list = tf.load_json_file("valid_hash_types.json")
        self.working_folder = ""
        self.parse_command_line(sys.argv)

    def parse_command_line(self, command_line_list):
        # mode is set with the first command line argument
        if not self.using_gui:
            command_line_list = sys.argv
            if len(command_line_list) <= 1:
                print(tf.get_delimited_segment_from_helpfile("help_keys"))
            else:
                # get mode
                mode = command_line_list[1]
                if mode == "-generate":
                    self.generate_keys(command_line_list[2:])
                elif mode == "-convert":
                    self.convert_key(command_line_list[2:])
                elif mode == "-wrap":
                    self.wrap_key(command_line_list[2:])
                elif mode == "-unwrap":
                    self.unwrap_key(command_line_list[2:])
                elif mode == "-analyze":
                    self.analyze_key(command_line_list[2:])
                elif mode == "-about":
                    print(self.version)
                elif mode in ["-help", "help"]:
                    print(tf.get_delimited_segment_from_helpfile("help_keys"))
                else:
                    print(tf.get_delimited_segment_from_helpfile("help_keys"))


    def generate_keys(self, command_line_list):
        keytype_str = ""
        keysize_str = ""
        keycount_str = ""
        keycount = 1
        out_file_str = ""
        curve_str = ""
        do_hash = False
        hash_value =""
        keylength = 0
        outfile = ""
        working_folder_set = False
        ec_key_length_dict = {"secp521r1": "521","secp384r1": "384", "prime256v1": "256", "sec224r1": "224"}
        for i in range(0, len(command_line_list)):
            if command_line_list[i].lower() == "-key_type":
                keytype_str = command_line_list[i+1]
            elif command_line_list[i].lower() == "-bit_size":
                keysize_str = command_line_list[i+1]
            elif command_line_list[i].lower() == "-count":
                keycount_str = command_line_list[i+1]
            elif command_line_list[i].lower() == "-out_file":
                out_file_str = command_line_list[i+1].replace("\"", "")
            elif command_line_list[i].lower() == "-curve":
                curve_str = command_line_list[i+1]
                if curve_str in ["secp521r1","secp384r1", "prime256v1","sec224r1"]:
                    keysize_str = ec_key_length_dict.get(curve_str, 9999)
                else:
                    tf.message("Unknown curve specified for ECDSA key!", "fatal", False)
            elif command_line_list[i].lower() == "-quiet":
                self.inhibit_messages = True
            elif command_line_list[i].lower() == "-working":
                self.working_folder = command_line_list[i+1]
                tf.create_new_working_folder(self.working_folder)
                working_folder_set = True
            elif command_line_list[i].lower() == "-hash":
                hash_value = command_line_list[i+1]
                do_hash = True
        
        # check for working folder and create if not specified
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages) 
        
        # check for valid key types 
        if keytype_str.lower() not in self.keytypes_list:
            tf.message("Unknown key type. Valid types are: rsa, ecdsa, aes or random_bytes", "fatal", False)
        # set the count to 1 unless specified as something else
        if keycount_str.strip() == "":
            keycount = 1
        else:
            dummybytes, keycount = tf.universal_return_string_to_LE_bytes_and_int(keycount_str, 4)
            if not out_file_str.strip() == "":
                tf.message("Requested output filename ignored when multiple keys are requested!", "info", self.inhibit_messages)
        # -------------- deal with rsa keys ------------------
        if keytype_str.lower() == "rsa":
            # ensure that the key size has been specified
            if keysize_str.strip() == "":
                tf.message("Invalid key size in bits. Use -bit_size to set the size", "fatal", False)
            else:
                dummybytes, keylength = tf.universal_return_string_to_LE_bytes_and_int(keysize_str, 4)
            # if an output file has not been specified, then create a reasonable name 
            if out_file_str.strip() == "":
                ts_string = tf.create_time_stamp()
                outfile = os.path.join(self.working_folder, "RSA_Key_" + str(keylength) + "_" + ts_string + ".pem")
                hashfile = os.path.join(self.working_folder, "Hash_of_RSA_Key_" + str(keylength) + "_" + ts_string + ".bin")
                key_struct_filename = "RSA_public_key_structure_" + ts_string + ".bin"
                key_struct_file = os.path.join(self.working_folder, key_struct_filename)
            else:
                outfile = os.path.join(self.working_folder, out_file_str)
                hashfile = os.path.join(self.working_folder, out_file_str.replace(".","_") + "_Hash.bin")
                key_struct_filename = out_file_str.replace(".","_") + "_RSA_public_key_structure.bin"
                key_struct_file = os.path.join(self.working_folder, key_struct_filename)

            # parameters are done. Do some work 
            if keycount == 1:
                tf.call_openssl(["genrsa", "-out", outfile, str(keylength)], self.inhibit_messages)
                tf.message("Created file: " + outfile, "info", self.inhibit_messages)
                if do_hash:
                    mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(outfile, self.working_folder)
                    temp_file_to_hash = os.path.join(self.working_folder, "temp_data_to_hash.bin")
                    tf.output_bytes_as_file(pub_bytes+mod_bytes, temp_file_to_hash)
                    tf.output_bytes_as_file(tf.get_hash_from_file(temp_file_to_hash, hash_value, self.working_folder), hashfile)
                    tf.message("Created file: " + hashfile, "info", self.inhibit_messages)

                # generate the key structure used for deployment tools
                mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(outfile, self.working_folder)
                key_length_bytes = tf.universal_convert_string_to_LE_bytes(keylength, 4)
                struct_bytes = key_length_bytes + mod_bytes + pub_bytes
                tf.output_bytes_as_file(struct_bytes, key_struct_file)
                tf.message("Created file: " + key_struct_file, "info", self.inhibit_messages)

            elif keycount > 1:
                for i in range(0, keycount):
                    ts_string = tf.create_time_stamp()
                    ts_filename = "RSA_Key_" + str(keylength) + "_" + ts_string + ".pem"
                    hash_filename = "Hash_of_RSA_Key_" + str(keylength) + "_" + ts_string + ".bin"
                    key_struct_filename = "RSA_Public_Key_structure_" + ts_string + ".bin"
                    outfile = os.path.join(self.working_folder, ts_filename)
                    hash_outfile = os.path.join(self.working_folder, hash_filename)
                    key_struct_file = os.path.join(self.working_folder, key_struct_filename)
                    time.sleep(0.1)
                    tf.call_openssl(["genrsa", "-out", outfile, str(keylength)], self.inhibit_messages)
                    tf.message("Created file: " + outfile, "info", self.inhibit_messages)
                    if do_hash:
                        mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(outfile, self.working_folder)
                        temp_file_to_hash = os.path.join(self.working_folder, "temp_data_to_hash.bin")
                        tf.output_bytes_as_file(pub_bytes+mod_bytes, temp_file_to_hash)
                        tf.output_bytes_as_file(tf.get_hash_from_file(temp_file_to_hash, hash_value, self.working_folder), hash_outfile)
                        tf.message("Created file: " + hash_outfile, "info", self.inhibit_messages)
                    # generate the key structure used for deployment tools
                    mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(outfile, self.working_folder)
                    key_length_bytes = tf.universal_convert_string_to_LE_bytes(keylength, 4)
                    struct_bytes = key_length_bytes + mod_bytes + pub_bytes
                    tf.output_bytes_as_file(struct_bytes, key_struct_file)
                    tf.message("Created file: " + key_struct_file, "info", self.inhibit_messages)
                    
        # ------- ECDSA Key work -----------------
        if keytype_str.lower() == "ecdsa":
            # if an output file has not been specified, then create a reasonable name 
            if curve_str.strip() == "":
                tf.message("ECDSA keys require a curve name. Use -curve to specify.", "fatal", False)
            if out_file_str.strip() == "":
                ts_string = tf.create_time_stamp()
                outfile = os.path.join(self.working_folder, "ECDSA_Key_" + curve_str + "_" + ts_string + ".pem")
                hashfile = os.path.join(self.working_folder, "Hash_of_ECDSA_Key_" + curve_str + "_" + ts_string + ".bin")
                key_struct_filename = "ECDSA_public_key_structure_" + ts_string + ".bin"
                key_struct_file = os.path.join(self.working_folder, key_struct_filename)
            else:
                outfile = os.path.join(self.working_folder, out_file_str)
                hashfile = os.path.join(self.working_folder, out_file_str.replace(".","_") + "_Hash.bin")
                key_struct_filename = out_file_str.replace(".","_") + "_ECDSA_public_key_structure.bin"
                key_struct_file = os.path.join(self.working_folder, key_struct_filename)

                
            if keycount == 1:
                tf.call_openssl(["ecparam", "-name", curve_str, "-genkey", "-out", outfile], self.inhibit_messages)
                tf.message("Created file: " + outfile, "info", self.inhibit_messages)
                if do_hash:
                    x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(outfile, self.working_folder)
                    temp_file_to_hash = os.path.join(self.working_folder, "temp_data_to_hash.bin")
                    tf.output_bytes_as_file(x_bytes+y_bytes, temp_file_to_hash)
                    tf.output_bytes_as_file(tf.get_hash_from_file(temp_file_to_hash, hash_value, self.working_folder), hashfile)
                    tf.message("Created file: " + hashfile, "info", self.inhibit_messages)
                # generate the key structure used for deployment tools
                x_bytes, y_bytes, pub_bytes = tf.get_ecdsa_x_y_p_components(outfile, self.working_folder)
                key_length_bytes = tf.universal_convert_string_to_LE_bytes(keysize_str, 4)
                struct_bytes = key_length_bytes + x_bytes + y_bytes
                tf.output_bytes_as_file(struct_bytes, key_struct_file)
                tf.message("Created file: " + key_struct_file, "info", self.inhibit_messages)

            elif keycount > 1:
                for i in range(0, keycount):
                    ts_string = tf.create_time_stamp()
                    ts_filename = "ECDSA_Key_" + curve_str + "_" + ts_string + ".pem"
                    hashfile = os.path.join(self.working_folder, "Hash_of_ECDSA_Key_" + curve_str + "_" + ts_string + ".bin")
                    outfile = os.path.join(self.working_folder, ts_filename)
                    key_struct_filename = "ECDSA_Public_Key_structure_" + ts_string + ".bin"
                    key_struct_file = os.path.join(self.working_folder, key_struct_filename)
                    time.sleep(0.1)
                    tf.call_openssl(["ecparam", "-name", curve_str, "-genkey", "-out", outfile], self.inhibit_messages)
                    tf.message("Created file: " + outfile, "info", self.inhibit_messages)
                    if do_hash:
                        x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(outfile, self.working_folder)
                        temp_file_to_hash = os.path.join(self.working_folder, "temp_data_to_hash.bin")
                        tf.output_bytes_as_file(x_bytes+y_bytes, temp_file_to_hash)
                        tf.output_bytes_as_file(tf.get_hash_from_file(temp_file_to_hash, hash_value, self.working_folder), hashfile)
                        tf.message("Created file: " + hashfile, "info", self.inhibit_messages)
                    # generate the key structure used for deployment tools
                    x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(outfile, self.working_folder)
                    key_length_bytes = tf.universal_convert_string_to_LE_bytes(keysize_str, 4)
                    struct_bytes = key_length_bytes + x_bytes + y_bytes
                    tf.output_bytes_as_file(struct_bytes, key_struct_file)
                    tf.message("Created file: " + key_struct_file, "info", self.inhibit_messages)

        # ------- AES Key work -----------------
        if keytype_str.lower() == "aes":
           # ensure that the key size has been specified
            if keysize_str.strip() == "":
                tf.message("Invalid key size in bits. Use -bit_size to set the size", "fatal", False)
            else:
                dummybytes, keylength = tf.universal_return_string_to_LE_bytes_and_int(keysize_str, 4)
            # if an output file has not been specified, then create a reasonable name 
            if out_file_str.strip() == "":
                ts_string = tf.create_time_stamp()
                outfile = os.path.join(self.working_folder, "AES_Key_" + str(keylength) + "_" + ts_string + ".base64")
                hashfile = os.path.join(self.working_folder, "Hash_of_AES_Key_" + str(keylength) + "_" + ts_string + ".bin")
                iv_outfile = os.path.join(self.working_folder, "IV_128_bits_" + ts_string + ".bin")
                aad_outfile = os.path.join(self.working_folder, "AAD_128_bits_" + ts_string + ".bin")
            else:
                outfile = os.path.join(self.working_folder, out_file_str)
                hashfile = os.path.join(self.working_folder, out_file_str.replace(".","_") + "_Hash.bin")
                iv_outfile = os.path.join(self.working_folder, "IV_128_bits_for_" + out_file_str.replace(".","_") + ".bin")
                aad_outfile = os.path.join(self.working_folder, "AAD_128_bits_for_" + out_file_str.replace(".","_") + ".bin")
            if keycount == 1:
                tempfile = os.path.join(self.working_folder, "temp_aes_binary_key.bin")
                tf.output_bytes_as_file(secrets.token_bytes(int(keylength/8)), tempfile)
                tf.output_bytes_as_file(secrets.token_bytes(16) , iv_outfile)
                tf.output_bytes_as_file(secrets.token_bytes(16) , aad_outfile)
                aesbase64 = tf.encode_binary_to_base64(tempfile)
                tf.output_string_as_file(aesbase64, outfile)
                tf.message("Created file: " + outfile, "info", self.inhibit_messages)
                tf.message("Created file: " + iv_outfile, "info", self.inhibit_messages)
                tf.message("Created file: " + aad_outfile, "info", self.inhibit_messages)

                if do_hash:
                    aes_bytes = tf.decode_base64_to_binary(outfile)
                    temp_file_to_hash = os.path.join(self.working_folder, "temp_data_to_hash.bin")
                    tf.output_bytes_as_file(aes_bytes, temp_file_to_hash)
                    tf.output_bytes_as_file(tf.get_hash_from_file(temp_file_to_hash, hash_value, self.working_folder), hashfile)
                    tf.message("Created file: " + hashfile, "info", self.inhibit_messages)
            elif keycount > 1:
                for i in range(0, keycount):
                    time.sleep(0.1)
                    ts_string = tf.create_time_stamp()
                    ts_filename = "AES_Key_" + str(keylength) + "_" + ts_string + ".base64"
                    ts_iv_filename = "IV_128_bits_" + ts_string + ".bin"
                    ts_aad_filename = "AAD_128_bits_" + ts_string + ".bin"
                    hashfile = os.path.join(self.working_folder, "Hash_of_AES_Key_" + str(keylength) + "_" + ts_string + ".bin")
                    tempfile = os.path.join(self.working_folder, "temp_aes_binary_key.bin")
                    tf.output_bytes_as_file(secrets.token_bytes(int(keylength/8)), tempfile)
                    
                    outfile = os.path.join(self.working_folder, ts_filename)
                    iv_outfile = os.path.join(self.working_folder, ts_iv_filename)
                    aad_outfile = os.path.join(self.working_folder, ts_aad_filename)
                    tf.output_bytes_as_file(secrets.token_bytes(16), iv_outfile)
                    tf.output_bytes_as_file(secrets.token_bytes(16), aad_outfile)
                    tf.output_string_as_file(tf.encode_binary_to_base64(tempfile), outfile)
                    tf.message("Created file: " + outfile, "info", self.inhibit_messages)
                    tf.message("Created file: " + iv_outfile, "info", self.inhibit_messages)
                    tf.message("Created file: " + aad_outfile, "info", self.inhibit_messages)
                    if do_hash:
                        aes_bytes = tf.decode_base64_to_binary(outfile)
                        temp_file_to_hash = os.path.join(self.working_folder, "temp_data_to_hash.bin")
                        tf.output_bytes_as_file(aes_bytes, temp_file_to_hash)
                        tf.output_bytes_as_file(tf.get_hash_from_file(temp_file_to_hash, hash_value, self.working_folder), hashfile)
                        tf.message("Created file: " + hashfile, "info", self.inhibit_messages)
                        
        # ------- Random bytes work -----------------
        if keytype_str.lower() == "random_bytes":
           # ensure that the key size has been specified
            if keysize_str.strip() == "":
                tf.message("Invalid size in bits. Use -bit_size to set the size", "fatal", False)
            else:
                dummybytes, keylength = tf.universal_return_string_to_LE_bytes_and_int(keysize_str, 4)
                if not (keylength % 8) == 0:
                    tf.message("Length of byte stream truncated to " + str(int(keylength/8)) + " bytes.", "info", self.inhibit_messages)
                num_bytes = int(keylength/8)
            # if an output file has not been specified, then create a reasonable name 
            if out_file_str.strip() == "":
                ts_string = tf.create_time_stamp()
                outfile = os.path.join(self.working_folder, "Random_" + str(num_bytes) + "_bytes_" + ts_string + ".bin")
            else:
                outfile = os.path.join(self.working_folder, out_file_str)
                
            if keycount == 1:
                tf.output_bytes_as_file(secrets.token_bytes(num_bytes), outfile)
                tf.message("Created file: " + outfile, "info", self.inhibit_messages)
                
            elif keycount > 1:
                for i in range(0, keycount):
                    time.sleep(0.1)
                    ts_string = tf.create_time_stamp()
                    ts_filename = "Random_" + str(num_bytes) + "_bytes_" + ts_string + ".bin"
                    outfile = os.path.join(self.working_folder, ts_filename)
                    tf.output_bytes_as_file(secrets.token_bytes(num_bytes), outfile)
                    tf.message("Created file: " + outfile, "info", self.inhibit_messages)


    def convert_key(self, command_line_list):
        current_in_file = ""
        current_out_file = ""
        current_in_format = ""
        current_out_format = ""
        valid_informats_list = ["ecpem", "rsapem", "base64", "bin", "hex"]
        valid_outformats_list = ["public", "base64", "text", "bin", "hex", "pstruct"]
        rsa_ec_pem_allowed_outputs_list = ["public", "text", "bin", "pstruct"]
        base64_allowed_outputs_list = ["bin", "hex"]
        bin_allowed_outputs_list = ["base64", "hex"]
        hex_allowed_outputs_list = ["base64", "bin"]
        working_folder_set = False
        for i in range(0, len(command_line_list)):
            if command_line_list[i].lower() == "-in_file":
                current_in_file = command_line_list[i+1].replace("\"","")
            elif command_line_list[i].lower() == "-out_file":
                current_out_file = command_line_list[i+1].replace("\"", "")
            elif command_line_list[i].lower() == "-in_format":
                current_in_format = command_line_list[i+1].lower()
            elif command_line_list[i].lower() == "-out_format":
                current_out_format = command_line_list[i+1].lower()
            elif command_line_list[i].lower() == "-working":
                self.working_folder = command_line_list[i+1]
                tf.create_new_working_folder(self.working_folder)
                working_folder_set = True
            elif command_line_list[i].lower() == "-quiet":
                self.inhibit_messages = True

        # check validity of params
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages) 

        if not os.path.exists(current_in_file):
            tf.message("Invalid input file path: " + current_in_file, "fatal", False)
        if current_out_file == "":
            tf.message("Insufficient information! Please specify an output file with -out_file.", "fatal", False)
        if not current_in_format in valid_informats_list:
            tf.message("Invalid input format specified! Please use one of: " + str(valid_informats_list), "fatal", False)
        if not current_out_format in valid_outformats_list:
            tf.message("Invalid output format of: "+current_out_format+" specified! Please use one of: " + str(valid_outformats_list), "fatal", False)
        if current_out_file.strip() == "":
            tf.message("Output file name is required! Please use -out_file to specify.", "fatal", False)
        
        current_out_file = os.path.join(self.working_folder, current_out_file)

        if current_in_format.lower() == "rsapem":
            if not current_out_format.lower() in rsa_ec_pem_allowed_outputs_list:
                tf.message("Unsupported conversion for RSA of: " + current_out_format +"!\nPlease use one of: " + str(rsa_ec_pem_allowed_outputs_list), "fatal", False)
            # can be converted to public, text, or binary
            # analyze the input key
            keytype_str, keysize_int, curve_str = tf.interrogate_pem_key(current_in_file, self.working_folder)
            if current_out_format.lower() == "public":
                tf.call_openssl(["rsa", "-in", current_in_file, "-out", current_out_file, "-pubout"], self.inhibit_messages)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
            if current_out_format.lower() == "text":
                tf.output_string_as_file(tf.dump_pem_to_text(keytype_str, current_in_file, self.working_folder), current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
            if current_out_format.lower() == "bin":
                mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(current_in_file, self.working_folder)
                total_bytes = pub_bytes+mod_bytes+priv_bytes
                tf.output_bytes_as_file(total_bytes, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
                tf.message("Warning: The file created contains the Public, Modulus, and Private components in that order.\nThe data has been processed as they would be inserted into a TIM binary.\nThis means that the bytes are inverted, and any key Metadata has been removed.", "info", self.inhibit_messages)
            if current_out_format.lower() == "pstruct":
                mod_bytes, pub_bytes, priv_bytes = tf.get_rsa_components(current_in_file, self.working_folder)
                keytype_dummy, keysize_int, curve_dummy = tf.interrogate_pem_key(current_in_file, self.working_folder)
                keysize_bytes = tf.convert_int_to_little_endian(keysize_int, 4)
                total_bytes = keysize_bytes +pub_bytes+mod_bytes
                tf.output_bytes_as_file(total_bytes, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
               

        if current_in_format.lower() == "ecpem":
            if not current_out_format.lower() in rsa_ec_pem_allowed_outputs_list:
                tf.message("Unsupported conversion for ECDSA of: " + current_out_format +"!\nPlease use one of: " + str(rsa_ec_pem_allowed_outputs_list), "fatal", False)
            # can be converted to public, text, or binary
            # analyze the input key
            keytype_str, keysize_int, curve_str = tf.interrogate_pem_key(current_in_file, self.working_folder)
            if current_out_format.lower() == "public":
                tf.call_openssl(["ec", "-in", current_in_file, "-pubout","-out", current_out_file ], self.inhibit_messages)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
            if current_out_format.lower() == "text":
                tf.output_string_as_file(tf.dump_pem_to_text(keytype_str, current_in_file, self.working_folder), current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
            if current_out_format.lower() == "bin":
                x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(current_in_file, self.working_folder)
                total_bytes = x_bytes+y_bytes+p_bytes
                tf.output_bytes_as_file(total_bytes, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
                tf.message("Warning: The file created contains the X component, Y Component, and P component in that order.\nThe data has been processed as they would be inserted into a TIM binary.\nThis means that the bytes are inverted, and any key Metadata has been removed.", "info", self.inhibit_messages)
            if current_out_format.lower() == "pstruct":
                x_bytes, y_bytes, p_bytes = tf.get_ecdsa_x_y_p_components(current_in_file, self.working_folder) 
                keytype_dummy, keysize_int, curve_dummy = tf.interrogate_pem_key(current_in_file, self.working_folder)
                keysize_bytes = tf.convert_int_to_little_endian(keysize_int, 4)
                total_bytes = keysize_bytes +x_bytes+y_bytes
                tf.output_bytes_as_file(total_bytes, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
        
        if current_in_format.lower() == "base64":
            if not current_out_format.lower() in base64_allowed_outputs_list:
                tf.message("Unsupported output of: "+ current_out_format + " requested for a Base64 encoded file!\nPlease use one of " + str(base64_allowed_outputs_list), "fatal", False)
            if not tf.test_if_base64(current_in_file):
                tf.message("Input file is not a Base64 encoded file. Unable to process!", "fatal", False)
            if current_out_format.lower() == "bin":
                tf.output_bytes_as_file(tf.decode_base64_to_binary(current_in_file), current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
            if current_out_format.lower() == "hex":
                as_bytes = tf.decode_base64_to_binary(current_in_file)
                as_hex = tf.encode_binary_to_raw_hex_string(as_bytes)
                tf.output_string_as_file(as_hex, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
        if current_in_format.lower() == "bin":
            if not current_out_format.lower() in bin_allowed_outputs_list:
                tf.message("Unsupported output of: " + current_out_format + " requested for binary encoded file!\nPlease use one of "+ str(bin_allowed_outputs_list), "fatal", False)
            if current_out_format.lower() == "hex":
                as_bytes = tf.input_file_as_bytes(current_in_file)
                as_hex = tf.encode_binary_to_raw_hex_string(as_bytes)
                tf.output_bytes_as_file(as_hex, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
            if current_out_format.lower() == "base64":
                as_base64 = tf.encode_binary_to_base64(current_in_file)
                tf.output_string_as_file(as_base64, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
        if current_in_format.lower() == "hex":
            if not current_out_format.lower() in hex_allowed_outputs_list:
                tf.message("Unsupported output of: " + current_out_format + " requested for hex encoded file!\nPlease use one of "+ str(hex_allowed_outputs_list), "fatal", False)
            if current_out_format.lower() == "bin":
                hex_str = tf.input_file_as_string(current_in_file)
                as_bytes = bytearray.fromhex(hex_str)
                tf.output_bytes_as_file(as_bytes, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)
            if current_out_format.lower() == "base64":
                hex_str = tf.input_file_as_string(current_in_file)
                as_bytes = bytearray.fromhex(hex_str)
                as_base64 = base64.b64encode(as_bytes)
                tf.output_bytes_as_file(as_base64, current_out_file)
                tf.message("Created: " + current_out_file, "info", self.inhibit_messages)



    def wrap_key(self, command_line_list):
        informat = ""
        keypath = ""
        wrapkeypath = ""
        informat_list = ["hex", "bin"]
        working_folder_set = False
        for i in range(0, len(command_line_list)):
            if command_line_list[i].lower() == "-in_format":
                informat = command_line_list[i+1]
            elif command_line_list[i].lower() == "-key_to_wrap":
                keypath = command_line_list[i+1]
                keypath = keypath.replace("\"", "")
            elif command_line_list[i].lower() == "-wrapping_key":
                wrapkeypath = command_line_list[i+1]
                wrapkeypath = wrapkeypath.replace("\"", "")
            elif command_line_list[i].lower() == "-working":
                self.working_folder = command_line_list[i+1]
                tf.create_new_working_folder(self.working_folder)
                working_folder_set = True
            elif command_line_list[i].lower() == "-quiet":
                self.inhibit_messages = True
        
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages) 
        
        if informat == "":
            tf.message("Input format is required! Use -in_format to specify.", "fatal", False)
        if not informat in informat_list:
            tf.message("The specified input format of \'" + informat + "\' is invalid. Please use one of: " + str(informat_list), "fatal", False)
        if keypath == "":
            tf.message("Input key to wrap has not been specified! Use -key_to_wrap to specify.", "fatal", False)
        if wrapkeypath == "":
            tf.message("The wrapping key has not been specified! Use -wrapping_key to specify.", "fatal", False)
        if informat == "bin":
            # check for valid input files
            if not os.path.exists(keypath):
                tf.message("Path to: " + keypath + " is invalid! File does not exist.", "fatal", False)
            if not os.path.exists(wrapkeypath):
                tf.message("Path to: " + wrapkeypath + " is invalid! File does not exist.", "fatal", False)
        # ready to do some work
        if informat == "bin":
            inkey_bytes = tf.input_file_as_bytes(keypath)
            wrapkey_bytes = tf.input_file_as_bytes(wrapkeypath)
            wrapped_key_bytes = aes_key_wrap(wrapkey_bytes, inkey_bytes, backend=default_backend())
            outname = "wrapped_key_as_binary_" + tf.create_time_stamp() + ".bin"
            outfile = os.path.join(self.working_folder, outname)
            tf.output_bytes_as_file(wrapped_key_bytes, outfile)
            tf.message("File Created: " + outfile, "info", self.inhibit_messages)
        if informat == "hex":
            inkey_string = tf.input_file_as_string(keypath)
            inkey_bytes = bytearray.fromhex(inkey_string)
            wrapkey_string = tf.input_file_as_string(wrapkeypath)
            wrapkey_bytes = bytearray.fromhex(wrapkey_string)
            wrapped_key_bytes = aes_key_wrap(wrapkey_bytes, inkey_bytes, backend=default_backend())
            wrapped_key_hex_str = tf.encode_binary_to_raw_hex_string(wrapped_key_bytes)
            outname = "wrapped_key_as_hex_" + tf.create_time_stamp() + ".hex"
            outfile = os.path.join(self.working_folder, outname)
            tf.output_string_as_file(wrapped_key_hex_str, outfile)
            tf.message("Wrapped key as Hex: " + str(wrapped_key_hex_str), "info", self.inhibit_messages)
            tf.message("File Created: " + outfile, "info", self.inhibit_messages)
 
    def unwrap_key(self, command_line_list):
        informat = ""
        keypath = ""
        wrapkeypath = ""
        informat_list = ["hex", "bin"]
        working_folder_set = False
        for i in range(0, len(command_line_list)):
            if command_line_list[i].lower() == "-in_format":
                informat = command_line_list[i+1]
            elif command_line_list[i].lower() == "-key_to_unwrap":
                keypath = command_line_list[i+1]
                keypath = keypath.replace("\"", "")
            elif command_line_list[i].lower() == "-wrapping_key":
                wrapkeypath = command_line_list[i+1]
                wrapkeypath = wrapkeypath.replace("\"", "")
            elif command_line_list[i].lower() == "-working":
                self.working_folder = command_line_list[i+1]
                tf.create_new_working_folder(self.working_folder)
                working_folder_set = True
            elif command_line_list[i].lower() == "-quiet":
                self.inhibit_messages = True
        
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages)
        if informat == "":
            tf.message("Input format is required! Use -in_format to specify.", "fatal", False)
        if not informat in informat_list:
            tf.message("The specified input format of \'" + informat + "\' is invalid. Please use one of: " + str(informat_list), "fatal", False)
        if keypath == "":
            tf.message("Input key to unwrap has not been specified! Use -key_to_unwrap to specify.", "fatal", False)
        if wrapkeypath == "":
            tf.message("The wrapping key has not been specified! Use -wrapping_key to specify.", "fatal", False)
        if informat == "bin":
            # check for valid input files
            if not os.path.exists(keypath):
                tf.message("Path to: " + keypath + " is invalid! File does not exist.", "fatal", False)
            if not os.path.exists(wrapkeypath):
                tf.message("Path to: " + wrapkeypath + " is invalid! File does not exist.", "fatal", False)
        # ready to do some work
        if informat == "bin":
            inkey_bytes = tf.input_file_as_bytes(keypath)
            wrapkey_bytes = tf.input_file_as_bytes(wrapkeypath)
            unwrapped_key_bytes = aes_key_unwrap(wrapkey_bytes, inkey_bytes, backend=default_backend())
            outname = "unwrapped_key_as_binary_" + tf.create_time_stamp() + ".bin"
            outfile = os.path.join(self.working_folder, outname)
            tf.output_bytes_as_file(unwrapped_key_bytes, outfile)
            tf.message("File Created: " + outfile, "info", self.inhibit_messages)
        if informat == "hex":
            inkey_string = tf.input_file_as_string(keypath)
            inkey_bytes = bytearray.fromhex(inkey_string)
            wrapkey_string = tf.input_file_as_string(wrapkeypath)
            wrapkey_bytes = bytearray.fromhex(wrapkey_string)
            unwrapped_key_bytes = aes_key_unwrap(wrapkey_bytes, inkey_bytes, backend=default_backend())
            unwrapped_key_hex_str = tf.encode_binary_to_raw_hex_string(unwrapped_key_bytes)
            outname = "unwrapped_key_as_hex_" + tf.create_time_stamp() + ".hex"
            outfile = os.path.join(self.working_folder, outname)
            tf.output_string_as_file(unwrapped_key_hex_str, outfile)
            tf.message("Unwrapped key as Hex: " + str(unwrapped_key_hex_str), "info", self.inhibit_messages)
            tf.message("File Created: " + outfile, "info", self.inhibit_messages)
            


    def analyze_key(self, command_line_list):
        file_to_analyze = ""
        for i in range(0, len(command_line_list)):
            if command_line_list[i].lower() == "-in_file":
                file_to_analyze = command_line_list[i+1]
                file_to_analyze = file_to_analyze.replace("\"", "")
            
        if file_to_analyze == "":
            tf.message("Input file not specified. Use -in_file to specify.", "fatal", False)
        
        if not os.path.exists(file_to_analyze):
            tf.message("Invalid path to: " + file_to_analyze, "fatal", False)

        type, size, curve = tf.interrogate_pem_key(file_to_analyze, self.working_folder)
        if type in ["RSA", "RSA_PUBLIC", "AES"]:
            tf.message("File appears to be: " + type + " of size in bits: " + str(size), "info", self.inhibit_messages )
        elif type in ["ECDSA", "ECDSA_PUBLIC"]:
            tf.message("File appears to be: " + type + " of size in bits: " + str(size) + " and ECDSA curve name: " + curve, "info", self.inhibit_messages )
 
program = keys(sys.argv)        