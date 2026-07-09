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

class measure:
    def __init__(self, argv):
        self.version = "0.3"
        self.inhibit_messages = False
        self.working_folder = ""
        self.hash_alg_dict = tf.load_json_file("hash_algorithms.json")

        self.parse_command_line(sys.argv)

    def parse_command_line(self, command_line_list):
        if len(command_line_list) <= 1:
            print(tf.get_delimited_segment_from_helpfile("help_install"))
            print(tf.get_delimited_segment_from_helpfile("help_measure"))
            exit(0)
        else:
            mode = command_line_list[1]
            if mode == "-measure":
                self.parse_measure(command_line_list[2:])
            elif mode == "-derive_key":
                self.parse_derive_key(command_line_list[2:])
            elif mode == "-about":
                print(self.version)
                exit(0)
            elif mode == "-help":
                print(tf.get_delimited_segment_from_helpfile("help_measure"))
                exit(0)

            
    def parse_measure(self, command_line_list):
        #print(str(command_line_list))
        in_file = ""
        in_key = ""
        hash_alg = ""
        has_infile = False
        has_inkey = False
        has_hash_alg = False
        working_folder_set = False
        header_style = ""
        has_header_style = False
        has_out_file = False

        for i in range(0, len(command_line_list)):
            if command_line_list[i].lower() == "-in_file":
                in_file = command_line_list[i+1].replace("\"", "")
                has_infile = True
            elif command_line_list[i].lower() == "-out_file":
                out_file = command_line_list[i+1].replace("\"", "")
                has_out_file = True
            elif command_line_list[i].lower() == "-in_key":
                in_key = command_line_list[i+1].replace("\"", "")
                has_inkey = True
            elif command_line_list[i].lower() == "-hash":
                hash_alg = command_line_list[i+1].lower()
                has_hash_alg = True
            elif command_line_list[i].lower() == "-working":
               self.working_folder = command_line_list[i+1]
               tf.create_new_working_folder(self.working_folder)
               working_folder_set = True
            elif command_line_list[i].lower() == "-header":
                header_style = command_line_list[i+1].lower()
                has_header_style = True
                if not header_style in ["withhash", "nohash"]:
                    tf.message("Unknown header style specified! Use 'withhash' or 'nohash'.", "fatal", False)
               

            elif command_line_list[i].lower() == "-quiet":
               self.inhibit_messages = True
            elif command_line_list[i].lower == "-about":
                print(self.version)

            
        # check for working folder and create if not specified
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages)     

        if not has_infile:
            tf.message("No input file specified for measure operation! Use -in_file to specify.", "fatal", False)
        if not has_out_file:
            out_file = "measured_file_with_mih_header.bin"
        if not has_inkey:
            tf.message("No path to a base64 encoded AES key specified! Use -in_key to specify.", "fatal", False)
        if not has_hash_alg:
            tf.message("No hash algorithm specified! Use -hash to specify", "fatal", False)
        if not has_header_style:
            tf.message("No header style has been specified! Use -header to specify a style.", "fatal", False)

        self.perform_measure(in_file, in_key, hash_alg, header_style, out_file)

    def parse_derive_key(self, command_line_list):
        #print(str(command_line_list))
        has_cdi = False
        has_key = False
        has_outfile = False
        in_cdi = ""
        in_key = ""
        working_folder_set = False
        for i in range(0, len(command_line_list)):
            if command_line_list[i].lower() == "-in_cdi":
                in_cdi = command_line_list[i+1].replace("\"", "")
                has_cdi = True
            elif command_line_list[i].lower() == "-in_key":
                in_key = command_line_list[i+1].replace("\"", "")
                has_key = True
            elif command_line_list[i].lower() == "-out_file":
                out_file = command_line_list[i+1].replace("\"", "")
                has_outfile = True
            elif command_line_list[i].lower() == "-working":
               self.working_folder = command_line_list[i+1]
               tf.create_new_working_folder(self.working_folder)
               working_folder_set = True
            elif command_line_list[i].lower() == "-quiet":
               self.inhibit_messages = True

        # check for working folder and create if not specified
        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages) 

        if not has_cdi:
            tf.message("No path to a binary CDI specified! Use -in_cdi to specify.", "fatal", False)
        if not has_key:
            tf.message("No path to a base64 encoded AES Key specified! Use -in_key to specify", "fatal", False)
        if not has_outfile:
            out_file = "derived_key.base64"

        self.perform_derive_key(in_cdi, in_key, out_file)

    def perform_measure(self, in_file, in_key, hash_alg, header_style, out_file):
        # get hash of infile and convert to hex string
        hash_as_binary_file = os.path.join(self.working_folder, "hash_as_binary_file.bin") 
        hash_as_bytes = tf.get_hash_from_file(in_file, hash_alg, self.working_folder)
        tf.output_bytes_as_file(hash_as_bytes, hash_as_binary_file)
        # define name of cdi output file 
        cdi_filename = "raw_cdi.bin"
        cdi_output_file = os.path.join(self.working_folder, cdi_filename)
        # turn the base64 string into a raw hex string 
        in_key_as_binary = tf.decode_base64_to_binary(in_key)
        in_key_as_raw_hex = tf.encode_binary_to_raw_hex_string(in_key_as_binary)
        # add the format for the openssl command for the input key 
        formatted_key_string = "hexkey:" + in_key_as_raw_hex
        # compute the CDI 
        tf.call_openssl(["dgst", "-"+hash_alg, "-mac", "HMAC", "-macopt", formatted_key_string, "-out", cdi_output_file, "-binary", hash_as_binary_file], True)
        # get the cdi bytes
        cdi_bytes = tf.input_file_as_bytes(cdi_output_file)
        cdi_bytes_length = len(cdi_bytes)
        # get the input file as bytes
        in_file_as_bytes = tf.input_file_as_bytes(in_file)
        # build the MIH and prepend it to the input file 
        if header_style == "nohash":
            total_header_size_int = 8 + cdi_bytes_length
            mih_and_file_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("MBHD"), 4) + tf.convert_int_to_little_endian(35, 2) + tf.convert_int_to_little_endian(total_header_size_int, 2) + cdi_bytes + in_file_as_bytes
        else:
            total_header_size_int = 12 + cdi_bytes_length
            mih_and_file_bytes = tf.convert_int_to_little_endian(tf.convertASCII2Int("MBHH"), 4) + tf.convert_int_to_little_endian(39, 2) + tf.convert_int_to_little_endian(total_header_size_int, 2) + tf.convert_int_to_little_endian(self.hash_alg_dict.get(hash_alg, 9999), 4) + cdi_bytes + in_file_as_bytes
        
        # write the combined file out 
        combined_file_name = os.path.join(self.working_folder, out_file)
        tf.output_bytes_as_file(mih_and_file_bytes, combined_file_name)
        # display user messages 
        tf.message("Measured file with MIH created: " + combined_file_name, "info", self.inhibit_messages)
        tf.message("CDI file as binary created: " + cdi_output_file, "info", self.inhibit_messages)

    def perform_derive_key(self, in_cdi, in_key, out_file):
        # convert the binary cdi to a raw hex string
        cdi_bytes = tf.input_file_as_bytes(in_cdi)
        cdi_as_hex = tf.encode_binary_to_raw_hex_string(cdi_bytes)
        # convert the base 64 key into raw hex 
        key_as_bytes = tf.decode_base64_to_binary(in_key)
        key_as_hex = tf.encode_binary_to_raw_hex_string(key_as_bytes)
        key_length = len(key_as_bytes)
        mode_dict = {16:"-aes-128-ecb", 32:"-aes-256-ecb"}
        mode = mode_dict.get(key_length, "invalid")
        if mode == "invalid":
            tf.message("Invalid key size specified! Must be 128 or 256 bits.", "fatal", False)
        #derived_binary_key_filename = "derived_key.bin"
        derived_binary_key_file = os.path.join(self.working_folder, out_file)
        tf.call_openssl(["enc", mode, "-in", in_cdi, "-out", derived_binary_key_file, "-K", key_as_hex, "-nopad"], True)
        #convert the derived key to base64
        derived_key_as_base64 = tf.encode_binary_to_base64(derived_binary_key_file)
        derived_base64_key_file = os.path.join(self.working_folder, out_file)
        tf.output_string_as_file(derived_key_as_base64, derived_base64_key_file)
        # message the user
        tf.message("Created derived base64 aes key at: " + derived_base64_key_file, "info", self.inhibit_messages )


program = measure(sys.argv)