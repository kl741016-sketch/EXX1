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

class extsign:
    def __init__(self, argv):
        self.version = "0.2"
        self.inhibit_messages = False
        self.working_folder = ""
        self.parse_command_line(sys.argv)

    def parse_command_line(self, command_line_list):
        in_timbin = ""
        has_timbin = False
        out_file_path = ""
        has_out_file = False
        in_key = ""
        has_in_key = False
        in_signature = ""
        has_signature = False
        working_folder_set = False

        if len(command_line_list) <= 1:
            print(tf.get_delimited_segment_from_helpfile("help_install"))
            print(tf.get_delimited_segment_from_helpfile("help_ext_sign"))
            exit(0)
        else:
            for i in range(0, len(command_line_list)):
                if command_line_list[i].lower() == "-help":
                    print(tf.get_delimited_segment_from_helpfile("help_ext_sign"))
                    exit(0)
                elif command_line_list[i].lower() == "-in_timbin":
                    in_timbin = command_line_list[i+1].replace("\"", "")
                    has_timbin = True
                elif command_line_list[i].lower() == "-in_key":
                    in_key = command_line_list[i+1].replace("\"", "")
                    has_in_key = True
                elif command_line_list[i].lower() == "-signature_path":
                    in_signature = command_line_list[i+1].replace("\"","")
                    has_signature = True
                elif command_line_list[i].lower() == "-out_file":
                    out_file_path = command_line_list[i+1].replace("\"", "")
                    has_out_file = True
                
                
                elif command_line_list[i].lower() == "-about":
                    print(self.version)
                    exit(0)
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

            if not has_timbin:
                tf.message("TIM binary to sign has not been specified! Use -in_timbin to specify.", "fatal", False)
            if not has_in_key:
                tf.message("The public key to authenticate this signature has not been specified!\nUse -in_key to specify.", "fatal", False)
            if not has_out_file:
                out_file_name = "externally_signed_tim.bin"
                out_file_path = os.path.join(self.working_folder, out_file_name)
            if not has_signature:
                tf.message("The DER formatted signature file has not been specified! Use -in_signature to specify.", "fatal", False)
                        
            keytype, keysize, curve = tf.interrogate_pem_key(in_key, self.working_folder)
            if not keytype in ["RSA_PUBLIC", "ECDSA_PUBLIC"]:
                tf.message("The input key is not a public key! Please specify a public RSA or ECDSA key.", "fatal", False)


            self.perform_signature_attach(in_timbin, in_key, in_signature, out_file_path, keytype)
            
    def perform_signature_attach(self, in_timbin, in_key, in_signature, out_file_path, keytype):
        # confirm that the signed_size in tim header is accurate
        length_of_tim = tf.get_file_size(in_timbin)
        in_signature_bytes = tf.input_file_as_bytes(in_signature)
        if keytype == "ECDSA_PUBLIC":
            # process the DER from the ECDSA key
            sig_bytes_to_attach = tf.process_ecdsa_signature(in_signature_bytes, self.working_folder)
            length_of_signature = len(sig_bytes_to_attach)
        else: # key must be an RSA
            # just invert the bytes for an RSA key
            sig_bytes_to_attach = tf.invert_bytestream(in_signature_bytes)
            length_of_signature = len(sig_bytes_to_attach)
        expected_signed_size = length_of_tim + length_of_signature
        # read the signed length in the TIM binary
        timbin_bytes = tf.input_file_as_bytes(in_timbin)
        # verify that this is a TIM. If not then skip this step but send a message.
        if (int.from_bytes(timbin_bytes[0:4], "little") == tf.convertASCII2Int("TIMH")):
            # get the signed tim size from the binary
            registered_signed_tim_size = int.from_bytes(timbin_bytes[12:16], "little")
            if registered_signed_tim_size == expected_signed_size:
                tf.message("Confirmed signed size in TIM is correct!", "info", self.inhibit_messages)
            else:
                tf.message("Incorrect signed size in TIM for this signature!", "fatal", False)
        else:
            tf.message("Signed image is not a TIM binary! Skipping the size confirmation!", "info", self.inhibit_messages)

        # attach the processed signature onto the tim binary
        completed_bytes = timbin_bytes + sig_bytes_to_attach
        tf.output_bytes_as_file(completed_bytes, out_file_path)
        tf.message("Generated combined file with signature at: " + out_file_path, "info", self.inhibit_messages)
                

program = extsign(sys.argv)