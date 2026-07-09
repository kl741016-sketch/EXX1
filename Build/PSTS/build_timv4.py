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


from cryptography.hazmat.primitives.ciphers import (
    Cipher, algorithms, modes
)
from cryptography.hazmat.backends import default_backend
from cryptography.hazmat.primitives.keywrap import (
    aes_key_unwrap, aes_key_wrap
)

class build_timv4:
    def __init__(self, argv):
        self.version = "1.5"
        self.using_gui = False # assume console mode. Set to True if GUI is active.
        self.tim_output_filename = "tim_binary.bin"
        self.inhibit_messages = False # set to true for requests to inhibit messages in command line mode
        self.architecture_width = 4
        self.timversion_bytes = bytearray()
        self.offset_from_top_of_tim = 48 # accounts for the size of the header
        self.tim_descriptor_path = ""
        self.block_names_list = list()
        self.block_contents_list = list() # use the index of the names list to find the contents
        self.block_consumed_list = list() # use to register whether this block has already been consumed if there are many like it.
        self.data_block_variable_name_list = list()
        self.data_block_variable_offset_list = list() # use the index of the name to get the offset
        self.keyid_list = list()
        self.keyid_hash_list = list() # used for tracking hashes defined in key blocks
        self.keyid_pkcs_type = list()
        self.keyid_pathlist = list()
        self.image_id_list = list()
        self.image_path_list = list() # use the image_id_list for the index into the this list
        self.tim_header_flag_int = 0
        self.all_keyword_data = tf.load_json_file("keyword.json")
        self.curves_dict = tf.load_json_file("ecdsa_curves.json")
        self.hash_alg_dict = tf.load_json_file("hash_algorithms.json")
        self.key_subtype_dict = tf.load_json_file("key_subtypes.json")
        self.pkcs_key_subtype_dict = tf.load_json_file("pkcs_subtypes_dict.json")
        self.reservedwords = tf.load_json_file("reserved_words.json")
        self.trusted_keywords_dict = tf.load_json_file("trusted_keywords.json")
        self.working_folder = ""

        self.parse_command_line(sys.argv)

    def unit_test(self):
        pass

    def create_block_header(self, ascii_str, size):
        # find the record in the database
        opcode = 0
        foundit = False
        for block in range(0, len(self.all_keyword_data)):
            if self.all_keyword_data[block][1] in ["B", "C"]:
                if self.all_keyword_data[block][2] == ascii_str:
                    opcode = int(self.all_keyword_data[block][3], base = 10)
                    foundit = True
        if foundit:
            ascii_int_bytes = tf.convert_int_to_little_endian( tf.convertASCII2Int(ascii_str), 4)
            opbytes = tf.convert_int_to_little_endian(opcode, 2)
            sizebytes = tf.convert_int_to_little_endian(size, 2)
            return (ascii_int_bytes + opbytes + sizebytes)
        else:
            tf.message("internal error: Cannot locate block with ascii code of: " + ascii_str, "fatal", self.inhibit_messages)



    def parse_command_line(self, command_line_list):
        # mode is set with the first command line argument
        if not self.using_gui:
            command_line_list = sys.argv
            if len(command_line_list) <= 1:
                print(tf.get_delimited_segment_from_helpfile("help_install") + tf.get_delimited_segment_from_helpfile("help_tim4"))
            else:
                # get mode
                mode = command_line_list[1]
                if mode == "-timv4":
                    self.build_tim(command_line_list[2:])
                elif mode == "-about":
                    print(self.version)
                elif mode in ["-help", "help"]:
                    print(tf.get_delimited_segment_from_helpfile("help_tim4"))
                else:
                    print(tf.get_delimited_segment_from_helpfile("help_install") + tf.get_delimited_segment_from_helpfile("help_tim4"))

    def build_tim(self, commands_list):
        inner_blocks = bytearray() # all blocks in order starting with the data block if it exists.
        timsig_blockcontents = ""
        tim_sig_style = ""
        has_signature = False
        patch_file = ""
        has_patch_file = False
        working_folder_set = False
        #print("in tim builder mode")
        for i in range(0, len(commands_list)):
            if commands_list[i] == "-in_timtext":
                self.tim_descriptor_path = commands_list[i+1].replace("\"","")
            if commands_list[i] == "-working":
                self.working_folder = commands_list[i+1]
                tf.create_new_working_folder(self.working_folder)
                working_folder_set = True
            if commands_list[i] == "-quiet":
                self.inhibit_messages = True
            if commands_list[i] == "-output_file":
                self.tim_output_filename = commands_list[i+1]
            if commands_list[i] == "-patch_file":
                patch_file = commands_list[i+1].replace("\"", "")
                has_patch_file = True

        # Check for sufficient parameters
        if not os.path.exists(self.tim_descriptor_path):
            print("Please enter a proper path to the TIM Text Descriptor to process.\n\n")
            tf.message("Unable to process due to errors", "fatal", False)

        if not working_folder_set:
            users_home = os.path.expanduser("~")
            work_folder = "pst_working"
            self.working_folder = os.path.join(users_home, work_folder)
            if not os.path.exists(self.working_folder):
                os.makedirs(self.working_folder)
                tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages)

        # process the tim

        processed_file = self.prep_tim_text_for_processing(self.tim_descriptor_path)
        if has_patch_file:
            if not os.path.exists(patch_file):
                tf.message("You specified a patch file that does not exist!", "fatal", False)
            else:
                processed_file = self.patch_tim_text_file(processed_file, patch_file)
        processed_tim = os.path.join(self.working_folder, "processed_tim_text_for_reference.txt")
        self.check_for_errors(processed_file)
        tf.output_string_as_file(processed_file, processed_tim)
        # collect the blocks
        self.build_block_array(processed_file)
        self.set_arch_width_and_tim_version()
        self.collect_keydata_by_id()
        self.collect_image_paths_by_id()
        # ensure the data block is first in the inner block binary
        for blocks in self.block_names_list:
            if blocks == "datablock:":
                inner_blocks += self.build_datablock_bin(self.get_block_contents_for_processing("datablock:"))
        # now collect the rest of the  binary streams from processed blocks.
        for blocks in self.block_names_list:
            if blocks == "aeskey:":
                inner_blocks += self.build_aeskey_bin(self.get_block_contents_for_processing("aeskey:"))
            elif blocks == "aeskeytoken:":
                inner_blocks += self.build_aeskey_token_bin(self.get_block_contents_for_processing("aeskeytoken:"))
            elif blocks == "corecontrol:":
                inner_blocks += self.build_core_control_bin(self.get_block_contents_for_processing("corecontrol:"))
            elif blocks == "decompressimage:":
                inner_blocks += self.build_decompress_block_bin(self.get_block_contents_for_processing("decompressimage:"))
            elif blocks == "decryptimage:":
                inner_blocks += self.build_decrypt_block_bin(self.get_block_contents_for_processing("decryptimage:"))
            elif blocks == "eckey:":
                inner_blocks += self.build_eckey_block_bin(self.get_block_contents_for_processing("eckey:"), False)
            elif blocks == "eckeytoken:":
                inner_blocks += self.build_eckey_block_bin(self.get_block_contents_for_processing("eckeytoken:"), True)
            elif blocks == "instructionblock:":
                inner_blocks += self.build_instruction_block_bin(self.get_block_contents_for_processing("instructionblock:"), False)
            elif blocks == "functionblock:":
                inner_blocks += self.build_instruction_block_bin(self.get_block_contents_for_processing("functionblock:"), True)
            elif blocks == "hashimage:":
                inner_blocks += self.build_hashimage_block_bin(self.get_block_contents_for_processing("hashimage:"))
            elif blocks == "hashxipimage:":
                inner_blocks += self.build_hash_xip_image_block_bin(self.get_block_contents_for_processing("hashxipimage:"))
            elif blocks == "keyrevocationcontrol:":
                inner_blocks += self.build_key_revocation_control_bin(self.get_block_contents_for_processing("keyrevocationcontrol:"))
            elif blocks == "jtagcontrol:":
                inner_blocks += self.build_jtag_control_bin(self.get_block_contents_for_processing("jtagcontrol:"))
            elif blocks == "loadencryptedtim:":
                inner_blocks += self.build_load_encrypted_tim_bin(self.get_block_contents_for_processing("loadencryptedtim:"))
            elif blocks == "loadtim:":
                inner_blocks += self.build_load_tim_bin(self.get_block_contents_for_processing("loadtim:"))
            elif blocks == "loadlinkedtim:":
                inner_blocks += self.build_load_linked_tim_bin()
            elif blocks == "loadlinkedencryptedtim:":
                inner_blocks += self.build_load_linked_encrypted_tim_bin(self.get_block_contents_for_processing("loadlinkedencryptedtim:"))
            elif blocks == "loadcompoundimage:":
                inner_blocks += self.build_load_compound_image_bin(self.get_block_contents_for_processing("loadcompoundimage:"))
            elif blocks == "manifest:":
                inner_blocks += self.build_manifest_bin(self.get_block_contents_for_processing("manifest:"))
            elif blocks == "manifesttoken:":
                inner_blocks += self.build_manifest_token_bin(self.get_block_contents_for_processing("manifesttoken:"))
            elif blocks == "manifesttokenvar:":
                inner_blocks += self.build_manifest_token_var_bin(self.get_block_contents_for_processing("manifesttokenvar:"))
            elif blocks == "measureimage:":
                inner_blocks += self.build_measure_image_bin(self.get_block_contents_for_processing("measureimage:"))
            elif blocks == "mediaiocontrol:":
                inner_blocks += self.build_mediaiocontrol_bin(self.get_block_contents_for_processing("mediaiocontrol:"))
            elif blocks == "opaquedata:":
                inner_blocks += self.build_opaquedata_bin(self.get_block_contents_for_processing("opaquedata:"))
            elif blocks == "rsakey:":
                inner_blocks += self.build_rsa_key_bin(self.get_block_contents_for_processing("rsakey:"), False)
            elif blocks == "rsakeytoken:":
                inner_blocks += self.build_rsa_key_bin(self.get_block_contents_for_processing("rsakeytoken:"), True)
            elif blocks == "transferkeymanifest:":
                inner_blocks += self.build_transfer_key_manifest_bin(self.get_block_contents_for_processing("transferkeymanifest:"))
            elif blocks == "unwrapkey:":
                inner_blocks += self.build_unwrap_key_bin(self.get_block_contents_for_processing("unwrapkey:"))
            elif blocks == "verifycompoundimage:":
                inner_blocks += self.build_verify_compound_image_bin(self.get_block_contents_for_processing("verifycompoundimage:"))
            elif blocks == "verifypieimage:":
                inner_blocks += self.build_verify_pie_image_bin(self.get_block_contents_for_processing("verifypieimage:"))
            elif blocks == "imagedigitalsignature:":
                inner_blocks += self.build_imagedigitalsignature_bin(self.get_block_contents_for_processing("imagedigitalsignature:"))
            elif blocks == "loadimage:":
                inner_blocks += self.build_load_image_bin(self.get_block_contents_for_processing("loadimage:"), False)
            elif blocks == "loadimagetocore:":
                inner_blocks += self.build_load_image_bin(self.get_block_contents_for_processing("loadimagetocore:"), True)

            else:
                pass

        # some test code
        hexrep, intrep, mintrep, bytes_rep = tf.compute_32bit_checksum(inner_blocks)
        #print("checksum of inner blocks: " + hexrep + " " + str(intrep) + " " + str(mintrep) + " " + str(bytes_rep) )
        #tf.output_bytes_as_file(bytes_rep, "csum.bin")

        out_tim_binary = os.path.join(self.working_folder, "timbin.bin")
        out_inner = os.path.join(self.working_folder, "inner_blocks.bin")

        tf.output_bytes_as_file(inner_blocks, out_inner)
        #end test code
        # compute the size of the signature block if there is one.
        digsigsize = 0
        for idx in range(0, len(self.block_names_list)):
            if "timdigitalsignaturenotoken:" == self.block_names_list[idx]:
                has_signature = True
                digsigsize = self.determine_tim_digital_signature_size(self.block_contents_list[idx], "timv4_nt")
                timsig_blockcontents = self.get_block_contents_for_processing("timdigitalsignaturenotoken:")
                tim_sig_style = "timv4_nt"
            if "timdigitalsignature:" == self.block_names_list[idx]:
                has_signature = True
                digsigsize = self.determine_tim_digital_signature_size(self.block_contents_list[idx], "timv4")
                timsig_blockcontents = self.get_block_contents_for_processing("timdigitalsignature:")
                tim_sig_style = "timv4"

        if not has_signature:
            digsigsize = 0

        #create the header block
        unsigned_tim_size = 48 + len(inner_blocks)
        signed_tim_size = unsigned_tim_size + digsigsize
        checksum_bytes = tf.convert_int_to_little_endian(0, 4)

        # need to start with a 0 checksum in the header, then replace it when computed
        timheader_bytes = self.build_tim_header_bin(self.get_block_contents_for_processing("header:"), signed_tim_size, unsigned_tim_size, checksum_bytes, self.tim_header_flag_int)

        # reset the consumed flag on the tim header because we need to process it against
        self.block_consumed_list[self.block_names_list.index("header:")] = "process_this"
        # compute the checksum which does not include the signature
        hexrep, intrep, mintrep, bytes_rep = tf.compute_32bit_checksum(timheader_bytes + inner_blocks)
        timheader_bytes = self.build_tim_header_bin(self.get_block_contents_for_processing("header:"), signed_tim_size, unsigned_tim_size, bytes_rep, self.tim_header_flag_int)

        intermediate_timbin = timheader_bytes + inner_blocks
        #tf.output_bytes_as_file(intermediate_timbin, out_tim_binary)
        #hexrep, intrep, mintrep, bytes_rep = tf.compute_32bit_checksum(intermediate_timbin)

        # TODO - condition this on whether there is a digital signature block

        if has_signature:
            full_tim_bytes = intermediate_timbin + self.build_tim_digital_signature_bin(timsig_blockcontents, intermediate_timbin, tim_sig_style )
            outtimfile = os.path.join(self.working_folder, self.tim_output_filename)
            tf.output_bytes_as_file(full_tim_bytes, outtimfile)
            tf.message("Successfully generated TIMV4 binary at: " + outtimfile, "info", self.inhibit_messages)
        else:
            full_tim_bytes = intermediate_timbin
            outtimfile = os.path.join(self.working_folder, self.tim_output_filename)
            tf.output_bytes_as_file(full_tim_bytes, outtimfile)
            tf.message("Successfully generated TIMV4 binary at: " + outtimfile, "info", self.inhibit_messages)

    def patch_tim_text_file(self, tim_text, patch_file_path):
        # open the patch file and turn it into two lists linked by index
        var_list = list()
        new_val_list = list()
        patched_file = ""
        patch_file = tf.input_file_as_string(patch_file_path)
        patch_file = patch_file.strip()
        patch_file_as_lines = patch_file.split("\n")
        for i in range(0, len(patch_file_as_lines)):
            line_as_tokens = patch_file_as_lines[i].split("=")
            var_list.append(line_as_tokens[0].strip())
            new_val_list.append(line_as_tokens[1].strip())
        # search each line in the tim_text file for the variable and replace it.
        tim_text_as_lines = tim_text.split("\n")
        for i in range(0, len(var_list)):
            for j in range(0, len(tim_text_as_lines)):
                if var_list[i] in tim_text_as_lines[j]:
                    tim_text_as_lines[j] = tim_text_as_lines[j].replace(var_list[i], new_val_list[i])
        # rebuild the tim file and send it back
        for i in range(0, len(tim_text_as_lines)):
            patched_file += tim_text_as_lines[i] + "\n"
        return patched_file

        # open the tim text file and search each line for the variable name, then replace it with the new value

        # return the processed text to the caller

    def get_element_type(self, element_string):
        # build a list of keywords
        foundit = False
        key_list = list()
        for records in self.all_keyword_data:
            key_list.append(records[0])
        if not element_string in key_list:
            if not element_string == "":
                tf.message("Keyword: " + element_string + " is invalid!", "fatal", False)
        for records in self.all_keyword_data:
            if (records[0] == element_string):
                foundit = True
                return records[1]

    def build_block_array(self, cleaned_descriptor_text):
        # input is the text of the descriptor file.
        # output is 2 arrays where the block name is used as an index into the array of block contents
        #break the file into an array of lines
        tf.progress_indicate(self.inhibit_messages)
        file_line_array = cleaned_descriptor_text.split("\n")
        block_number = 0
        begin_block = False
        element_type = ""
        block_as_string = ""
        for line in file_line_array:
            # get first element of line
            line = line.strip()
            line_as_tokens = line.split()
            if not line_as_tokens:
                break
            first_element = line_as_tokens[0].strip().lower()
            # get the element type to determine what to do with it
            if self.get_element_type(first_element) != None:
                element_type = self.get_element_type(first_element)
                if element_type == "B":
                    #register a block name
                    self.block_names_list.append(first_element)
                    block_number = self.block_names_list.index(first_element)
                elif element_type in ["M", "I", "K", "D"]:
                    if begin_block == True:
                        block_as_string += line + "\n"
                elif element_type == "L":
                    begin_block = True
                elif element_type == "R":
                    begin_block = False
                    self.block_contents_list.append(block_as_string)
                    block_as_string = ""
                elif element_type == "C":
                    self.block_names_list.append(first_element)
                    self.block_contents_list.append("")
                else:
                    tf.message("Unknown keyword found: " + first_element, "fatal", False)
        #confirm that all blocks have the required elements and throw an error if there is a problem
        for blocks in range(0, len(self.block_names_list)):
            #print("\n" + self.block_names_list[blocks] + "\n\t" + self.block_contents_list[blocks])
            theelementlist = self.get_required_block_elements(self.block_names_list[blocks])
            for elements in range(0, len(theelementlist)):
                #print("element=" + theelementlist[elements] + " The value is: " + \
                   #self.get_value_of_keyword_from_block(self.block_contents_list[blocks], theelementlist[elements]))
                if theelementlist[elements] not in self.block_contents_list[blocks]:
                    tf.message("Unable to process this TIM Descriptor.", "info", self.inhibit_messages)
                    tf.message("The block named: \"" + self.block_names_list[blocks] + "\" is missing the keyword: \"" + \
                        theelementlist[elements] + "\".", "fatal", self.inhibit_messages)
        # init the consumed list. If we have multiple blocks of the same name, we want to skip this entry
        # and look for the next one.
        for blocks in range(0, len(self.block_names_list)):
            self.block_consumed_list.append("process_this")

    def get_block_contents_for_processing(self, blockname):
        tf.progress_indicate(self.inhibit_messages)
        for block in range(0, len(self.block_names_list)):
            if blockname.casefold() == self.block_names_list[block].casefold():
                if self.block_consumed_list[block] == "process_this":
                    self.block_consumed_list[block] = "consumed"
                    return self.block_contents_list[block]

    def get_required_block_elements(self, blockname):
        tf.progress_indicate(self.inhibit_messages)
        num_elements = 0
        element_list = list()
        for record in range(0, len(self.all_keyword_data)):
            if blockname == self.all_keyword_data[record][0]:
                num_elements = int(self.all_keyword_data[record][4])
                for element in range(1, num_elements + 1):
                    element_list.append(self.all_keyword_data[record][4+element])
        return element_list

    def prep_tim_text_for_processing(self, tim_text_path):
        '''
            - look for included files and include them.
            - remove all comments
            - remove all blank lines
            - check for even number of curly braces
        '''
        tf.progress_indicate(self.inhibit_messages)
        new_tim_text = ""
        original_tim = tf.input_file_as_string(tim_text_path)
        # break the file into lines
        orig_tim_as_lines = original_tim.split("\n")
        for i in range(0, len(orig_tim_as_lines)):
            if "include:" in orig_tim_as_lines[i].lower():
                filepath = tf.get_quoted_value_from_line(orig_tim_as_lines[i])
                included_text = tf.input_file_as_string(filepath)
                orig_tim_as_lines[i] = included_text
        # recombine into a single string
        for i in range(0, len(orig_tim_as_lines)):
            new_tim_text += orig_tim_as_lines[i] + "\n"
        # remove all comments
        new_tim_text = tf.remove_all_comments(new_tim_text)
        new_tim_text = tf.remove_blank_lines(new_tim_text)
        # check for a full matching set of curly braces
        opencurly_count = new_tim_text.count("{")
        closedcurly_count = new_tim_text.count("}")
        if not opencurly_count == closedcurly_count:
            tf.message("Unmatch curly braces somewhere in the TIM Text.\nOpen curly count=" + str(opencurly_count) + "\nClosed curly count=" + str(closedcurly_count), "fatal", False)
        return new_tim_text

    def collect_keydata_by_id(self):
        tf.progress_indicate(self.inhibit_messages)
        # assumes the block content list is already created
        for i in range(0, len(self.block_names_list)):
            if self.block_names_list[i].lower() in ("rsakey:", "rsakeytoken:"):
                keyid_str = tf.get_value_of_keyword_from_block(self.block_contents_list[i], "keyid:")
                keyid_bytes, keyid_int = tf.universal_return_string_to_LE_bytes_and_int(keyid_str, 4)
                self.keyid_list.append(keyid_int)
                self.keyid_hash_list.append(tf.get_value_of_keyword_from_block(self.block_contents_list[i], "hashalgorithm:"))
                self.keyid_pathlist.append(tf.get_value_of_keyword_from_block(self.block_contents_list[i], "keypath:"))
                self.keyid_pkcs_type.append(tf.get_value_of_keyword_from_block(self.block_contents_list[i], "keysubtypeid:"))
            elif self.block_names_list[i].lower() in ("aeskey:", "aeskeytoken:", "eckey:","eckeytoken:"):
                keyid_str = tf.get_value_of_keyword_from_block(self.block_contents_list[i], "keyid:")
                keyid_bytes, keyid_int = tf.universal_return_string_to_LE_bytes_and_int(keyid_str, 4)
                self.keyid_list.append(keyid_int)
                self.keyid_hash_list.append(tf.get_value_of_keyword_from_block(self.block_contents_list[i], "hashalgorithm:"))
                self.keyid_pathlist.append(tf.get_value_of_keyword_from_block(self.block_contents_list[i], "keypath:"))
                self.keyid_pkcs_type.append("NA")

    def collect_image_paths_by_id(self):
        tf.progress_indicate(self.inhibit_messages)
        # assumes the block content list is already created
        for i in range(0, len(self.block_names_list)):
            if self.block_names_list[i].lower() == "loadimage:":
                image_id_str = tf.get_value_of_keyword_from_block(self.block_contents_list[i], "imageindex:")
                imageid_bytes, imageid_int = tf.universal_return_string_to_LE_bytes_and_int(image_id_str, 4)
                self.image_id_list.append(imageid_int)
                filepath = tf.get_quoted_value_from_block(self.block_contents_list[i], "filepath:")
                self.image_path_list.append(filepath)
            if self.block_names_list[i].lower() == "loadcompoundimage:":
                image_id_str = tf.get_value_of_keyword_from_block(self.block_contents_list[i], "imageindex:")
                imageid_bytes, imageid_int = tf.universal_return_string_to_LE_bytes_and_int(image_id_str, 4)
                self.image_id_list.append(imageid_int)
                filepath = tf.get_quoted_value_from_block(self.block_contents_list[i], "loadedfilepath:")
                self.image_path_list.append(filepath)
            if self.block_names_list[i].lower() == "hashxipimage:":
                image_id_str = tf.get_value_of_keyword_from_block(self.block_contents_list[i], "imageindex:")
                imageid_bytes, imageid_int = tf.universal_return_string_to_LE_bytes_and_int(image_id_str, 4)
                self.image_id_list.append(imageid_int)
                filepath = tf.get_quoted_value_from_block(self.block_contents_list[i], "filepath:")
                self.image_path_list.append(filepath)

        #print(self.image_id_list)
        #print(self.image_path_list)

    def build_aeskey_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        #return a binary stream
        keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        key_subtype_bytes = tf.convert_dict_value_to_bytes(blockcontents, "keysubtypeid:",self.key_subtype_dict, 2 )
        hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
        # get the key as a base64 and convert it to bytes
        keypath = tf.get_quoted_value_from_block(blockcontents, "keypath:")
        key_as_binary = tf.decode_base64_to_binary(keypath)
        key_length = len(key_as_binary) * 8
        key_length_bytes = tf.universal_convert_string_to_LE_bytes(key_length, 4)
        total_length = 24 + ((key_length) / 8)
        block_bytes = self.create_block_header("AESK", total_length) + \
            keyid_bytes + tf.universal_convert_string_to_LE_bytes(0, 2) + \
                key_subtype_bytes + hash_alg_bytes + key_length_bytes + key_as_binary
        self.offset_from_top_of_tim += total_length
        return block_bytes

    def build_aeskey_token_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        #return a binary stream
        keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        tokensize_bytes, tokensize_int = \
            tf.universal_return_string_to_LE_bytes_and_int(tf.get_value_of_keyword_from_block(blockcontents, "tokensize:"), 4)
        token_value = tf.get_value_of_keyword_from_block(blockcontents, "token:" )
        token_bytes = tf.get_token_bytes(token_value, tokensize_int)
        key_subtype_bytes = tf.convert_dict_value_to_bytes(blockcontents, "keysubtypeid:", self.key_subtype_dict, 2)
        hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
        # wrap the key
        keypath = tf.get_quoted_value_from_block(blockcontents, "keypath:")
        wrapperkeypath = tf.get_quoted_value_from_block(blockcontents, "wrapperkey:")
        wrapped_bin = self.wrap_base64aes_key(keypath, wrapperkeypath)
        total_length = 28 + len(wrapped_bin) + tokensize_int
        block_bytes = self.create_block_header("AEST", total_length) + \
            keyid_bytes + tokensize_bytes + tf.universal_convert_string_to_LE_bytes(0, 2) + \
                key_subtype_bytes + hash_alg_bytes + \
                    tf.universal_convert_string_to_LE_bytes(len(wrapped_bin) * 8, 4) + \
                        wrapped_bin + token_bytes
        self.offset_from_top_of_tim += total_length
        return block_bytes

    def build_core_control_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        coreid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "coreid:", 8)
        startaddr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "startaddress:", 8)
        total_length = 24
        block_bytes = self.create_block_header("CCTR", total_length) + \
            coreid_bytes + startaddr_bytes
        self.offset_from_top_of_tim += total_length
        return block_bytes

    def build_datablock_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        # we need to keep track of the variable names and offset from teh top of tim.
        # assumes the architecture is known to be either 32 or 64 bits to set the end padding to 4 or 8 bytes
        # definitions can be initialized or not, and this determines how the line is parsed.
        self.offset_from_top_of_tim += 8 # compensate for the data block header
        blockcontents = blockcontents.strip()
        quoted_value = ""

        local_offset = 0
        # define a size dict for the variable modifiers
        size_dict = {"u8:":1,
                     "U8:":1,
                     "u16:":2,
                     "U16:":2,
                     "u32:":4,
                     "U32:":4,
                     "u64:":8,
                     "U64:":8
                     }
        modifier_list = ["u8:","u16:", "u32:", "u64:", "string:"]
        blockdata_bytes = bytearray()
        # break the block into lines
        block_as_lines = blockcontents.split("\n")
        # for each line, get teh number of tokens in the line
        for line in range(0, len(block_as_lines)):
            block_as_lines[line] = block_as_lines[line].strip()
            tokens = tf.split_by_whitespace(block_as_lines[line])
            if not tokens[0].lower() in modifier_list:
                tf.message("Unknown modifier in data block: " + tokens[0], "fatal", False)
            if tokens[0].lower() == "string:":
                # get the string component out
                quoted_value = tf.get_quoted_value_from_line(block_as_lines[line])

            elif len(tokens) == 2: # uninitialized variable
                if tokens[0].lower() != "string:":
                    self.data_block_variable_name_list.append(tokens[1]) # store the variable name
                    self.data_block_variable_offset_list.append(self.offset_from_top_of_tim + local_offset )
                    local_offset += size_dict.get(tokens[0], 0)
                    blockdata_bytes += tf.universal_convert_string_to_LE_bytes("0", size_dict.get(tokens[0], 0))
            elif len(tokens) == 4: # initialized variable
                if tokens[0].lower() != "string:":
                    self.data_block_variable_name_list.append(tokens[1]) # store the variable name
                    self.data_block_variable_offset_list.append(self.offset_from_top_of_tim + local_offset )
                    local_offset += size_dict.get(tokens[0], 0)
                    blockdata_bytes += tf.universal_convert_string_to_LE_bytes(tokens[3], size_dict.get(tokens[0], 0))
            elif tokens[0].lower() == "string:":
                # we have a string
                stringbytes = bytearray()
                self.data_block_variable_name_list.append(tokens[1])
                self.data_block_variable_offset_list.append(self.offset_from_top_of_tim + local_offset)
                # convert string to bytes
                stringbytes = quoted_value.encode() + tf.convert_int_to_little_endian(0, 1)
                #print(str(stringbytes))
                local_offset += len(stringbytes)
                blockdata_bytes += stringbytes
            else:
                tf.message("Poorly formatted variable in data block: " + block_as_lines[line], "fatal", False)
        # pad the data
        blockdata_bytes =tf.pad_byte_array(blockdata_bytes, self.architecture_width)
        blocksize = 8 + len(blockdata_bytes)
        headerbytes = self.create_block_header("DATB", blocksize)

        self.offset_from_top_of_tim += blocksize
        return headerbytes + blockdata_bytes

    def build_decompress_block_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        d_algs_dict = {"lza":1}
        imageindex_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        decomp_address_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "decompressedaddress:", 8)
        alg_string = tf.get_value_of_keyword_from_block(blockcontents, "decompressionalgorithm:")
        alg_int = d_algs_dict.get(alg_string.lower() )
        algor_bytes = tf.universal_convert_string_to_LE_bytes(str(alg_int), 4)

        total_length = 24
        block_bytes = self.create_block_header("DCMI", total_length) + \
            imageindex_bytes + decomp_address_bytes + algor_bytes
        self.offset_from_top_of_tim += total_length
        return block_bytes

    def build_decrypt_block_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        imageindex_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        total_length = 16
        block_bytes = self.create_block_header("DCRI", total_length) + \
            imageindex_bytes + keyid_bytes
        self.offset_from_top_of_tim += total_length
        return block_bytes

    def build_eckey_block_bin(self, blockcontents, addtoken):
        tf.progress_indicate(self.inhibit_messages)
        tok_len_bytes = bytearray()
        token_bytes = bytearray()
        tok_len_int = 0
        keypath = tf.get_quoted_value_from_block(blockcontents, "keypath:")
        keytype, keysize, curve = tf.interrogate_pem_key(keypath, self.working_folder )
        keysize_bytes = tf.convert_int_to_little_endian(keysize, 4)
        if curve == "sec224r1":
            tf.message("The ECDSA key with curve sec224r1 is no longer considered secure.\nPlease use a different ECDSA key.", "info", self.inhibit_messages)
        x_comp_bytes, y_comp_bytes, p_comp_bytes = tf.get_ecdsa_x_y_p_components(keypath, self.working_folder )
        hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
        subkey_bytes = tf.convert_int_to_little_endian(self.curves_dict.get(curve, 9999), 2 )
        keyid_bytes = tf.universal_convert_string_to_LE_bytes(tf.get_value_of_keyword_from_block(blockcontents,"keyid:"), 4)
        if addtoken == True:
            tok_len_bytes, tok_len_int = tf.universal_return_string_to_LE_bytes_and_int(tf.get_value_of_keyword_from_block(blockcontents,"tokensize:"), 4)
            token_value = tf.get_value_of_keyword_from_block(blockcontents, "token:")
            token_bytes = tf.get_token_bytes(token_value, tok_len_int)
            blocksize = 28 + len(x_comp_bytes) + len(y_comp_bytes) + tok_len_int
            block_header_bytes = self.create_block_header("ECKT", blocksize)
            self.offset_from_top_of_tim += blocksize
            return block_header_bytes + keyid_bytes + tok_len_bytes + tf.convert_int_to_little_endian(2, 2) + \
                subkey_bytes + hash_alg_bytes + keysize_bytes + x_comp_bytes + y_comp_bytes + token_bytes
        else:
            blocksize = 24 + len(x_comp_bytes) + len(y_comp_bytes)
            self.offset_from_top_of_tim += blocksize
            return self.create_block_header("ECKY", blocksize) + keyid_bytes + tf.convert_int_to_little_endian(2, 2) + \
                subkey_bytes + hash_alg_bytes + keysize_bytes + x_comp_bytes + y_comp_bytes

    def build_imagedigitalsignature_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        # Combine the images in the list into a large concatenated image and sign it.
        all_image_bytes = bytearray()
        keypath = ""
        hash_alg = ""
        pkcs = ""
        image_count = 0
        image_id_list_bytes = bytearray()
        key_id_bytes = bytearray()
        hash_alg_bytes = bytearray()
        blockcontents = blockcontents.strip()
        blockcontents_as_array = blockcontents.split("\n")
        for i in range(0, len(blockcontents_as_array)):
            if "imageindex:" in blockcontents_as_array[i]:
                image_index = tf.get_value_of_keyword_from_block(blockcontents_as_array[i], "imageindex:")
                image_path = self.get_loaded_image_path_by_id(image_index)
                image_count += 1
                image_id_list_bytes += tf.convert_keyword_numeric_string_to_bytes(blockcontents_as_array[i], "imageindex:", 4)
                all_image_bytes += tf.input_file_as_bytes(image_path.replace("\"", ""))
            if "keyid:" in blockcontents_as_array[i]:
                keypath, pkcs, keyhash = self.get_key_data_by_id(tf.get_value_of_keyword_from_block(blockcontents_as_array[i], "keyid:"))
                key_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents_as_array[i], "keyid:", 4)
            # hash specified in imagedigitalsignature block overrides the hash defined in the key
            if "hashalgorithm:" in blockcontents_as_array[i]:
                hash_alg = tf.get_value_of_keyword_from_block(blockcontents_as_array[i], "hashalgorithm:")
                hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents_as_array[i], "hashalgorithm:", self.hash_alg_dict, 4)
        # sign the image blob
        signature_bytes = tf.get_digital_signature_of_bytestream(all_image_bytes, keypath, hash_alg, pkcs, self.working_folder)
        signature_length = len(signature_bytes)

        total_size = 20 + len(image_id_list_bytes) + signature_length
        return self.create_block_header("DSGI", total_size) + key_id_bytes + hash_alg_bytes + \
            tf.convert_int_to_little_endian(image_count, 4) + image_id_list_bytes + signature_bytes


    def get_loaded_image_path_by_id(self, imageid_str):
        tf.progress_indicate(self.inhibit_messages)
        imageid_bytes, imageid_int = tf.universal_return_string_to_LE_bytes_and_int(imageid_str, 4)
        for i in range(0, len(self.image_id_list)):
            if imageid_int == self.image_id_list[i]:
                return self.image_path_list[i]

    def get_key_data_by_id(self, keyid_str):
        '''
        Returns in order the keypath, pkcs_type, hash_alg.
        '''
        tf.progress_indicate(self.inhibit_messages)
        keyid_bytes, keyid_int = tf.universal_return_string_to_LE_bytes_and_int(keyid_str, 4)
        for i in range(0, len(self.keyid_list)):
            if keyid_int == self.keyid_list[i]:
                return self.keyid_pathlist[i], self.keyid_pkcs_type[i], self.keyid_hash_list[i]

    def determine_tim_digital_signature_size(self, blockcontents, style_str):
        tf.progress_indicate(self.inhibit_messages)
        keytype = ""
        keysize = 0
        found_key_id = False
        if style_str == "timv4_nt":
           # find the key
            keyid_str = tf.get_value_of_keyword_from_block(blockcontents, "keyid:")
            keyid_bytes, keyid_int = tf.universal_return_string_to_LE_bytes_and_int(keyid_str, 4)
            for idx in range(0, len(self.keyid_list)):
                if keyid_int == self.keyid_list[idx]:
                    keypath = self.keyid_pathlist[idx]
                    keytype, keysize, curve = tf.interrogate_pem_key(keypath, self.working_folder)
                    found_key_id = True
            if not found_key_id:
                tf.message("The key ID in the signature does not match any defined keys!", "fatal", False)

            if keytype in ["RSA", "RSA_PUBLIC"]:
                return 20 + int(keysize / 8)
            if keytype in ["ECDSA", "ECDSA_PUBLIC"]:
                size_translate_dict = {521:136, 384:96, 256:64}
                return 20 + size_translate_dict.get(keysize, 9999)
        if style_str == "timv4":
           # find the key
            keyid_str = tf.get_value_of_keyword_from_block(blockcontents, "keyid:")
            keyid_bytes, keyid_int = tf.universal_return_string_to_LE_bytes_and_int(keyid_str, 4)
            token_size_bytes, token_size_int = tf.universal_return_string_to_LE_bytes_and_int(tf.get_value_of_keyword_from_block(blockcontents, "tokensize:"), 4)
            for idx in range(0, len(self.keyid_list)):
                if keyid_int == self.keyid_list[idx]:
                    keypath = self.keyid_pathlist[idx]
                    keytype, keysize, curve = tf.interrogate_pem_key(keypath, self.working_folder)
            if keytype == "RSA":
                return 20 + int(keysize / 8) + token_size_int
            if keytype == "ECDSA":
                size_translate_dict = {521:136, 384:96, 256:64}
                return 20 + size_translate_dict.get(keysize, 9999) + token_size_int

    def check_for_errors(self, processed_tim_text):
        # check for proper linkages to functions and instructions blocks
        current_tim_as_lines = processed_tim_text.split("\n")
        list_of_calls = list()
        list_of_functions = list()
        list_of_keywords = list()
        for i in range(0, len(self.all_keyword_data)):
            list_of_keywords.append(self.all_keyword_data[i][0])
        for i in range(0, len(current_tim_as_lines)):
            line_as_tokens = tf.split_by_whitespace(current_tim_as_lines[i])
            if len(line_as_tokens[0]) > 0:
                if not line_as_tokens[0].lower() in list_of_keywords:
                    tf.message("Unknown keyword: " + line_as_tokens[0] + " found!", "fatal", False)

        for i in range(0, len(current_tim_as_lines)):
            line_as_tokens = tf.split_by_whitespace(current_tim_as_lines[i])
            if line_as_tokens[0].lower() == "call:":
                list_of_calls.append(tf.universal_return_string_as_int(line_as_tokens[1]))
            if line_as_tokens[0].lower() == "functionindex:":
                list_of_functions.append(tf.universal_return_string_as_int(line_as_tokens[1]))
            # check for illegal hash algs
            if line_as_tokens[0].lower() == "hashalgorithm:":
                if not line_as_tokens[1].lower() in self.hash_alg_dict:
                    tf.message("Hash algorithm of: " + line_as_tokens[1] + " is not valid!", "fatal", False)

        for i in range(0, len(list_of_calls)):
                if not list_of_calls[i] in list_of_functions:
                    tf.message ("Error: A call to functionindex: " + str(list_of_calls[i]) + " has been made but no function block exists with that index\n", "fatal", False)
        for i in range(0, len(list_of_functions)):
            if not list_of_functions[i] in list_of_calls:
                tf.message ("Error: A FunctionIndex: " + str(list_of_functions[i]) + " has been declared with no Instruction Block call to it.\n", "fatal", False)

    def build_tim_digital_signature_bin(self, blockcontents, tim_as_bytes, style_str):
        tf.progress_indicate(self.inhibit_messages)
        if style_str == "timv4_nt":
            # find the key
            keyid = tf.get_value_of_keyword_from_block(blockcontents, "keyid:")
            keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
            keypath, pkcs, keyhash = self.get_key_data_by_id(keyid)
            sig_hash_alg = tf.get_value_of_keyword_from_block(blockcontents, "hashalgorithm:")
            sig_hash_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
            # we might have a public-only key which means that this tim will be signed by
            # some external entity. We still want the block intact but not the signature.
            keytype, keysize, curve = tf.interrogate_pem_key(keypath, self.working_folder)
            if keytype in ["RSA", "ECDSA"]:
                # need to add the keyid, hash_alg and tim version to the data to sign
                signature_bytes_fake = tf.get_digital_signature_of_bytestream(tim_as_bytes, keypath, sig_hash_alg, pkcs, self.working_folder)
                total_length = 20 + len(signature_bytes_fake)
                tim_as_bytes += self.create_block_header("DSNT", total_length) + keyid_bytes + sig_hash_bytes + self.timversion_bytes
                signature_bytes = tf.get_digital_signature_of_bytestream(tim_as_bytes, keypath, sig_hash_alg, pkcs, self.working_folder)
                return self.create_block_header("DSNT", total_length) + keyid_bytes + sig_hash_bytes + \
                    self.timversion_bytes + signature_bytes
            elif keytype == "ECDSA_PUBLIC":
                size_translate_dict = {521:136, 384:96, 256:64}
                total_length = 20 + size_translate_dict.get(keysize, 9999)
                tf.message("Using a Public-only ECDSA key for a digitial signature.\nNo signature is being applied.", "info", self.inhibit_messages)
                return self.create_block_header("DSNT", total_length) + keyid_bytes + sig_hash_bytes + self.timversion_bytes
            elif keytype == "RSA_PUBLIC":
                total_length = 20 + ((keysize / 8) * 2)
                tf.message("Using a Public-only RSA key for a digitial signature.\nNo signature is being applied.", "info", self.inhibit_messages)
                return self.create_block_header("DSNT", total_length) + keyid_bytes + sig_hash_bytes + self.timversion_bytes
        elif style_str == "timv4":
            # find the key
            keyid = tf.get_value_of_keyword_from_block(blockcontents, "keyid:")
            keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
            keypath, pkcs, keyhash = self.get_key_data_by_id(keyid)
            sig_hash_alg = tf.get_value_of_keyword_from_block(blockcontents, "hashalgorithm:")
            sig_hash_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
            token_size_str = tf.get_value_of_keyword_from_block(blockcontents, "tokensize:")
            token_value_str = tf.get_value_of_keyword_from_block(blockcontents, "token:")
            token_size_bytes, token_size_int = tf.universal_return_string_to_LE_bytes_and_int(token_size_str, 4)
            token_bytes = tf.get_token_bytes(token_value_str, token_size_int)
            # we might have a public-only key which means that this tim will be signed by
            # some external entity. We still want the block intact but not the signature.
            keytype, keysize, curve = tf.interrogate_pem_key(keypath, self.working_folder)
            if keytype in ["RSA", "ECDSA"]:
                # need to add the keyid, hash_alg and tim version to the data to sign
                signature_bytes_fake = tf.get_digital_signature_of_bytestream(tim_as_bytes, keypath, sig_hash_alg, pkcs, self.working_folder)
                total_length = 20 + len(signature_bytes_fake) + token_size_int
                tim_as_bytes += self.create_block_header("DSIG", total_length) + keyid_bytes + sig_hash_bytes + token_size_bytes + token_bytes
                signature_bytes = tf.get_digital_signature_of_bytestream(tim_as_bytes, keypath, sig_hash_alg, pkcs, self.working_folder)
                return self.create_block_header("DSIG", total_length) + keyid_bytes + sig_hash_bytes + \
                    token_size_bytes + token_bytes + signature_bytes
            elif keytype == "ECDSA_PUBLIC":
                size_translate_dict = {521:136, 384:96, 256:64}
                total_length = 20 + size_translate_dict.get(keysize, 9999)
                tf.message("Using a Public-only ECDSA key for a digitial signature.\nNo signature is being applied.", "info", self.inhibit_messages)
                return self.create_block_header("DSIG", total_length) + keyid_bytes + sig_hash_bytes + token_size_bytes + token_bytes
            elif keytype == "RSA_PUBLIC":
                total_length = 20 + ((keysize / 8) * 2)
                tf.message("Using a Public-only RSA key for a digitial signature.\nNo signature is being applied.", "info", self.inhibit_messages)
                return self.create_block_header("DSIG", total_length) + keyid_bytes + sig_hash_bytes + token_size_bytes + token_bytes

    def build_tim_header_bin(self, blockcontents, signed_size_int, unsigned_size_int, checksum_bytes, flags_int):
        tf.progress_indicate(self.inhibit_messages)
        trusted_bytes = tf.convert_dict_value_to_bytes(blockcontents, "trusted:", self.trusted_keywords_dict, 4)
        signed_size_bytes = tf.convert_int_to_little_endian(signed_size_int, 4)
        unsigned_size_bytes = tf.convert_int_to_little_endian(unsigned_size_int, 4)
        uniqueid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "oemuniqueid:", 4)
        loadaddr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "loadaddress:", 8)
        flags_bytes = tf.convert_int_to_little_endian(flags_int, 4)
        swprotver_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "softwareprotocolversion:", 4)
        # get the number of blocks by counting the list
        numblocks = len(self.block_names_list)
        numblocks_bytes = tf.convert_int_to_little_endian(numblocks, 4)
        return self.create_block_header("TIMH", 48) + trusted_bytes + signed_size_bytes + unsigned_size_bytes + \
            uniqueid_bytes + loadaddr_bytes + flags_bytes + swprotver_bytes + numblocks_bytes + checksum_bytes


    def build_hashimage_block_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        imageindex_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        # get the path to the image and hash it
        image_index_str = tf.get_value_of_keyword_from_block(blockcontents, "imageindex:")
        imageind_bytes, imageindex_int = tf.universal_return_string_to_LE_bytes_and_int(image_index_str, 4)
        image_path = self.image_path_list[self.image_id_list.index(imageindex_int)]
        hash_alg_str = tf.get_value_of_keyword_from_block(blockcontents, "hashalgorithm:")
        hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
        image_hash_bytes = tf.get_hash_from_file(image_path, hash_alg_str, self.working_folder)
        total_length = 16 + len(image_hash_bytes)
        return self.create_block_header("HSHI", total_length) + imageindex_bytes + hash_alg_bytes + image_hash_bytes

    def build_hash_xip_image_block_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        imageindex_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        hash_alg_str = tf.get_value_of_keyword_from_block(blockcontents, "hashalgorithm:")
        hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
        source_addr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediasourceaddress:", 8)
        image_path = tf.get_quoted_value_from_block(blockcontents, "filepath:")
        hash_bytes = tf.get_hash_from_file(image_path, hash_alg_str, self.working_folder)
        image_size = tf.get_file_size(image_path)
        image_size_bytes = tf.convert_int_to_little_endian(image_size, 4)
        total_length = 28 + len(hash_bytes)
        return self.create_block_header("HXIP", total_length) + imageindex_bytes + hash_alg_bytes + source_addr_bytes + \
            image_size_bytes + hash_bytes

    def build_instruction_block_bin(self, blockcontents, is_function_block):
        tf.progress_indicate(self.inhibit_messages)
        blockcontents = blockcontents.strip()
        function_id_bytes = bytearray()
        mod_block_contents = "".strip()
        if is_function_block == True:
            function_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents,"functionindex:", 4)
            # remove this line so it doesn't confuse the instruction parser
            block_as_lines = blockcontents.split("\n")
            for line in block_as_lines:
                if "functionindex:" in line:
                    pass
                else:
                     mod_block_contents += line.strip() + "\n"
            blockcontents = mod_block_contents.strip() # a new block contents without the functionindex
            offset_into_block = 12
        else:
            offset_into_block = 8
        label_names = list()
        label_offset = list()
        branch_opcodes = (22, 23, 24, 25, 26, 27, 28)
        instruction_stream = bytearray()
        # break the block into lines
        block_as_lines = blockcontents.split("\n")
        # find and register labels with offsets into the block
        for line in block_as_lines:
            line_as_tokens = tf.split_by_whitespace(line)
            if tf.equals_ignore_case(line_as_tokens[0], "label:"):
                label_names.append(line_as_tokens[1])
                label_offset.append(offset_into_block)
            else:
                offset_into_block += self.get_instruction_length(line_as_tokens[0])

        # now start building a stream of bytes that contain the instructions.
        # some of these instructions may refer to labels so we have to substitute the name with the offset.
        for line in block_as_lines:
            line_as_tokens = tf.split_by_whitespace(line)
            if not tf.equals_ignore_case(line_as_tokens[0], "label:"):
                opcode, numparams = self.get_instruction_info(line_as_tokens[0])
                if opcode in branch_opcodes:
                    # substitute the label name for the offset
                    if not line_as_tokens[1] in label_names:
                        tf.message("Target of branch instruction does not exist!\n"+ line, "fatal", False)
                    line_as_tokens[1] = label_offset[label_names.index(line_as_tokens[1])]
                    newline = str(line_as_tokens[0]) + " " + str(line_as_tokens[1])
                    instruction_stream += self.build_instruction(newline)
                else:
                    instruction_stream += self.build_instruction(line)

        length_of_all_instructions = len(instruction_stream)

        if is_function_block == True:
            header_bytes = self.create_block_header("FUNB", length_of_all_instructions + 12)
            self.offset_from_top_of_tim += len(header_bytes + function_id_bytes + instruction_stream)
            return header_bytes + function_id_bytes + instruction_stream
        else:
            header_bytes = self.create_block_header("INSB", length_of_all_instructions + 8)
            self.offset_from_top_of_tim += len(header_bytes + instruction_stream)
            return header_bytes + instruction_stream

    def build_jtag_control_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        uuid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "uuid:", 8)
        adv_lc_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "advancelifecycle:", 4)
        total_length = 20
        block_bytes = self.create_block_header("JTAG", total_length) + uuid_bytes + adv_lc_bytes
        self.offset_from_top_of_tim += total_length
        return block_bytes

    def build_key_revocation_control_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        keyslot_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyslot:", 4)
        total_length = 16
        block_bytes = self.create_block_header("KREV", total_length) + keyid_bytes + keyslot_bytes
        self.offset_from_top_of_tim += total_length
        return block_bytes

    def build_load_compound_image_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        im_index_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        med_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediaid:", 4)
        partition_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "partition:", 4)
        # compute the image length by examining the path to the compound image
        loaded_size_int = os.path.getsize(tf.get_quoted_value_from_block(blockcontents, "loadedfilepath:"))
        if not loaded_size_int % 4 == 0:
            image_path_str = tf.get_quoted_value_from_block(blockcontents, "loadedfilepath:")
            tf.message("WARNING: Image length of file: " + str(image_path_str) + " is not 4-byte aligned!", "info", self.inhibit_messages)
        image_len_bytes = tf.convert_int_to_little_endian(loaded_size_int, 4)
        med_source_addr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediasourceaddress:", 8)
        load_addr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "loadaddress:", 8)
        # offset to key is computed by sizing the raw file path
        offset_to_key_int = os.path.getsize(tf.get_quoted_value_from_block(blockcontents, "rawfilepath:"))
        offset_to_key_bytes = tf.convert_int_to_little_endian(offset_to_key_int, 8)
        total_length = 48
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("LDCO", total_length) + im_index_bytes + med_id_bytes + \
            partition_bytes + image_len_bytes + med_source_addr_bytes + load_addr_bytes + offset_to_key_bytes

    def build_load_encrypted_tim_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        key_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        media_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediaid:", 4)
        partition_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "partition:", 4)
        med_source_addr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediasourceaddress:", 8)
        total_length = 28
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("LOET", total_length) + key_id_bytes + media_id_bytes + partition_bytes + med_source_addr_bytes

    def build_load_image_bin(self, blockcontents, to_core_bool):
        tf.progress_indicate(self.inhibit_messages)
        im_index_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        media_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediaid:", 4)
        partit_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "partition:", 4)
        file_path = tf.get_quoted_value_from_block(blockcontents, "filepath:")
        if not os.path.exists(file_path):
            tf.message("Invalid path to file at: " + str(file_path), "fatal", False)
        image_len_int = os.path.getsize(file_path)
        if not image_len_int % 4 == 0:
            image_path_str = tf.get_quoted_value_from_block(blockcontents, "filepath:")
            tf.message("WARNING: Image length of file: " + str(image_path_str) + " is not 4-byte aligned!", "info", self.inhibit_messages)
        image_len_bytes = tf.convert_int_to_little_endian(image_len_int, 4)
        med_src_addr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediasourceaddress:", 8)
        load_addr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "loadaddress:", 8)
        if to_core_bool == True:
            core_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "coreid:", 8)
            total_length = 48
            self.offset_from_top_of_tim += total_length
            return self.create_block_header("LITC", total_length) + im_index_bytes + \
                media_id_bytes + partit_bytes + image_len_bytes + core_id_bytes + med_src_addr_bytes + load_addr_bytes
        else:
            total_length = 40
            self.offset_from_top_of_tim += total_length
            return self.create_block_header("LODI", total_length) + im_index_bytes + \
                media_id_bytes + partit_bytes + image_len_bytes + med_src_addr_bytes + load_addr_bytes

    def build_load_linked_encrypted_tim_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        key_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        total_length = 12
        self.update_TIMHeader_flags(1,1) # Hint the bootrom that there is another TIM to load
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("LLET", total_length) + key_id_bytes

    def build_load_linked_tim_bin(self):
        tf.progress_indicate(self.inhibit_messages)
        self.offset_from_top_of_tim += 8
        self.update_TIMHeader_flags(1,1) # Hint the bootrom that there is another TIM to load
        return self.create_block_header("LLTM", 8)

    def build_load_tim_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        med_id_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediaid:", 4)
        partition_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "partition:", 4)
        med_src_addr_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "mediasourceaddress:", 8)
        total_length = 24
        self.update_TIMHeader_flags(1,1) # Hint the bootrom that there is another TIM to load
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("LODT", total_length) + med_id_bytes + partition_bytes + med_src_addr_bytes

    def build_manifest_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        # break the block into lines and create lists of the ids and key paths.
        man_id_bytes = bytearray()
        local_keyid_list = list()
        keyhash_list = list()
        hash_alg = "sha256" # hardcoded for this type of manifest
        block_as_lines = blockcontents.split("\n")
        for line in block_as_lines:
            if "manifestid:" in line:
                man_id_bytes = tf.convert_keyword_numeric_string_to_bytes(line, "manifestid:", 4)
            elif "keyid:" in line:
                local_keyid_list.append(tf.convert_keyword_numeric_string_to_bytes(line, "keyid:", 4))
            elif "keypath:" in line:
                #determine key type
                keypath = tf.get_quoted_value_from_line(line)
                keytype, keysize, curve = tf.interrogate_pem_key(keypath, self.working_folder )
                if keytype in ("RSA", "RSA_PUBLIC"):
                    modulus_bytes, public_bytes, private_bytes = tf.get_rsa_components(keypath , self.working_folder)
                    hash_bytes = tf.get_hash_from_bytestream(public_bytes + modulus_bytes, hash_alg, self.working_folder )
                    keyhash_list.append(hash_bytes)
                elif keytype in ("ECDSA", "ECDSA_PUBLIC"):
                    x_comp_bytes, y_comp_bytes, p_comp_bytes = tf.get_ecdsa_x_y_p_components(keypath, self.working_folder )
                    hash_bytes = tf.get_hash_from_bytestream(x_comp_bytes + y_comp_bytes, hash_alg , self.working_folder)
                    keyhash_list.append(hash_bytes)
                elif keytype == "AES":
                    aes_data = tf.decode_base64_to_binary(keypath)
                    hash_bytes = tf.get_hash_from_bytestream(aes_data, hash_alg , self.working_folder)
                    keyhash_list.append(hash_bytes)
                else:
                    tf.message("Unable to process file: " + str(keypath) + " in manifest.", "fatal", self.inhibit_messages)
            else:
                pass
        # We're now ready to construct the block.
        # get number of keys
        number_of_keys = len(local_keyid_list)
        #build a block of bytes containing key ids followed by hashes
        big_block = bytearray()
        for i in range(0, len(local_keyid_list)):
            big_block+=local_keyid_list[i] + keyhash_list[i]
        total_length = 8 + 4 + 4 + len(big_block)
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("MANF", total_length) + man_id_bytes + \
            tf.convert_int_to_little_endian(number_of_keys, 4) + big_block

    def build_manifest_token_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        # break the block into lines and create lists of the ids and key paths.
        man_id_bytes = bytearray()
        local_keyid_list = list()
        keyhash_list = list()
        tokensize_list_int = list()
        tokensize_list_bytes = list()
        token_string_list = list()
        hash_alg = ""
        block_as_lines = blockcontents.split("\n")
        hash_alg = "sha256" # hardcoded for this type of manifest
        for line in block_as_lines:
            if "manifestid:" in line:
                man_id_bytes = tf.convert_keyword_numeric_string_to_bytes(line, "manifestid:", 4)
            elif "keyid:" in line:
                local_keyid_list.append(tf.convert_keyword_numeric_string_to_bytes(line, "keyid:", 4))
            elif "tokensize:" in line:
                token_size_text = tf.get_value_of_keyword_from_block(line, "tokensize:")
                token_size_bytes, token_size_int = tf.universal_return_string_to_LE_bytes_and_int(token_size_text, 4)
                tokensize_list_int.append(token_size_int)
                tokensize_list_bytes.append(token_size_bytes)
            elif "token:" in line:
                token_string_list.append(tf.get_value_of_keyword_from_block(line, "token:"))
            elif "keypath:" in line:
                #determine key type, might be a raw hash
                keypath = tf.get_quoted_value_from_line(line)
                path_extension = os.path.splitext(keypath)
                if path_extension[1].lower() == ".hash":
                    hash_bytes = tf.input_file_as_bytes(keypath)
                    keyhash_list.append(hash_bytes)
                else:
                    keytype, keysize, curve = tf.interrogate_pem_key(keypath, self.working_folder )
                    if keytype in ("RSA", "RSA_PUBLIC"):
                        modulus_bytes, public_bytes, private_bytes = tf.get_rsa_components(keypath , self.working_folder)
                        hash_bytes = tf.get_hash_from_bytestream(public_bytes + modulus_bytes, hash_alg, self.working_folder )
                        keyhash_list.append(hash_bytes)
                    elif keytype in ("ECDSA", "ECDSA_PUBLIC"):
                        x_comp_bytes, y_comp_bytes, p_comp_bytes = tf.get_ecdsa_x_y_p_components(keypath, self.working_folder )
                        hash_bytes = tf.get_hash_from_bytestream(x_comp_bytes + y_comp_bytes, hash_alg , self.working_folder)
                        keyhash_list.append(hash_bytes)
                    elif keytype == "AES":
                        aes_data = tf.decode_base64_to_binary(keypath)
                        hash_bytes = tf.get_hash_from_bytestream(aes_data, hash_alg , self.working_folder)
                        keyhash_list.append(hash_bytes)
                    else:
                        tf.message("Unable to process file: " + str(keypath) + " in manifest.", "fatal", self.inhibit_messages)
            else:
                pass
        # We're now ready to construct the block.
        # get number of keys
        number_of_keys = len(local_keyid_list)
        #build a block of bytes containing key ids followed by hashes
        big_block = bytearray()
        for i in range(0, len(local_keyid_list)):
            big_block+=local_keyid_list[i] + tokensize_list_bytes[i] + \
                tf.get_token_bytes(token_string_list[i], tokensize_list_int[i]) + \
                    keyhash_list[i]
        total_length = 8 + 4 + 4 + len(big_block)
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("MANT", total_length) + man_id_bytes + \
            tf.convert_int_to_little_endian(number_of_keys, 4) + big_block

    def build_manifest_token_var_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        # break the block into lines and create lists of the ids and key paths.
        man_id_bytes = bytearray()
        local_keyid_list = list()
        keyhash_list = list()
        tokensize_list_int = list()
        tokensize_list_bytes = list()
        token_string_list = list()
        local_hash_alg_list = list()
        hash_alg = ""
        block_as_lines = blockcontents.split("\n")
        for line in block_as_lines:
            if "manifestid:" in line:
                man_id_bytes = tf.convert_keyword_numeric_string_to_bytes(line, "manifestid:", 4)
            elif "keyid:" in line:
                local_keyid_list.append(tf.convert_keyword_numeric_string_to_bytes(line, "keyid:", 4))
            elif "hashalgorithm:" in line:
                # We need to override the hash algs specified in key blocks
                hash_alg = tf.get_value_of_keyword_from_block(line, "hashalgorithm:")
                local_hash_alg_list.append(hash_alg)
            elif "tokensize:" in line:
                token_size_text = tf.get_value_of_keyword_from_block(line, "tokensize:")
                token_size_bytes, token_size_int = tf.universal_return_string_to_LE_bytes_and_int(token_size_text, 4)
                tokensize_list_int.append(token_size_int)
                tokensize_list_bytes.append(token_size_bytes)
            elif "token:" in line:
                token_string_list.append(tf.get_value_of_keyword_from_block(line, "token:"))
            elif "keypath:" in line:
                #determine key type, might be a raw hash
                keypath = tf.get_quoted_value_from_line(line)
                path_extension = os.path.splitext(keypath)
                if path_extension[1].lower() == ".hash":
                    hash_bytes = tf.input_file_as_bytes(keypath)
                    keyhash_list.append(hash_bytes)
                else:
                    keytype, keysize, curve = tf.interrogate_pem_key(keypath , self.working_folder)
                    if keytype in ("RSA", "RSA_PUBLIC"):
                        modulus_bytes, public_bytes, private_bytes = tf.get_rsa_components(keypath, self.working_folder )
                        hash_bytes = tf.get_hash_from_bytestream(public_bytes + modulus_bytes, hash_alg, self.working_folder )
                        keyhash_list.append(hash_bytes)
                    elif keytype in ("ECDSA", "ECDSA_PUBLIC"):
                        x_comp_bytes, y_comp_bytes, p_comp_bytes = tf.get_ecdsa_x_y_p_components(keypath, self.working_folder )
                        hash_bytes = tf.get_hash_from_bytestream(x_comp_bytes + y_comp_bytes, hash_alg, self.working_folder )
                        keyhash_list.append(hash_bytes)
                    elif keytype == "AES":
                        aes_data = tf.decode_base64_to_binary(keypath)
                        hash_bytes = tf.get_hash_from_bytestream(aes_data, hash_alg, self.working_folder )
                        keyhash_list.append(hash_bytes)
                    else:
                        tf.message("Unable to process file: " + str(keypath) + " in manifest.", "fatal", self.inhibit_messages)
            else:
                pass
        # We're now ready to construct the block.
        # get number of keys
        number_of_keys = len(local_keyid_list)
        #build a block of bytes containing key ids followed by hashes
        big_block = bytearray()
        for i in range(0, len(local_keyid_list)):
            big_block+=local_keyid_list[i] + tokensize_list_bytes[i] + \
                tf.convert_int_to_little_endian(self.hash_alg_dict.get(local_hash_alg_list[i], 9999), 4) + \
                tf.get_token_bytes(token_string_list[i], tokensize_list_int[i]) + \
                    keyhash_list[i]
        total_length = 8 + 4 + 4 + len(big_block)
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("MANV", total_length) + man_id_bytes + \
            tf.convert_int_to_little_endian(number_of_keys, 4) + big_block

    def build_measure_image_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        image_index_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        total_length = 12
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("MEAI", total_length) + image_index_bytes

    def build_mediaiocontrol_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        ioctl_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "ioctl:", 4)
        data_stream_bytes = bytearray()
        # collect the data elements of which there can be multiple
        block_as_lines = blockcontents.split("\n")
        for line in block_as_lines:
            if "data:".casefold() in line.casefold():
                data_stream_bytes += tf.convert_keyword_numeric_string_to_bytes(line, "data:", 4)
        total_length = 12 + len(data_stream_bytes)
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("MIOC", total_length) + ioctl_bytes + data_stream_bytes

    def build_opaquedata_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        dataid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "dataid:", 4)
        subdataid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "subdataid:", 2)
        opaque_data_value = tf.get_value_of_keyword_from_block(blockcontents, "hexorpath:")
        data_bytes = tf.get_hex_or_file_data_bytes(opaque_data_value)
        data_bytes = tf.pad_bytes_to_alignment(data_bytes, 4)
        data_len = len(data_bytes)
        data_len_bytes = tf.convert_int_to_little_endian(data_len, 2)
        total_length = 16 + data_len
        self.offset_from_top_of_tim += total_length
        return self.create_block_header("DATO", total_length) + dataid_bytes + subdataid_bytes + data_len_bytes + data_bytes

    def build_rsa_key_bin(self, blockcontents, addtoken_bool):
        tf.progress_indicate(self.inhibit_messages)
        keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:", self.hash_alg_dict, 4)
        keyalg_bytes = tf.convert_int_to_little_endian(1, 2)
        keysubtype_bytes = tf.convert_dict_value_to_bytes(blockcontents, "keysubtypeid:", self.pkcs_key_subtype_dict, 2)
       # hash_alg_bytes = tf.convert_dict_value_to_bytes(blockcontents, "hashalgorithm:",self.hash_alg_dict, 4)
        keypath = tf.get_quoted_value_from_block(blockcontents, "keypath:")
        keytype, keysize, curvename = tf.interrogate_pem_key(keypath, self.working_folder )
        keysize_bytes = tf.convert_int_to_little_endian(keysize, 4)
        modulus_bytes, public_bytes, private_bytes = tf.get_rsa_components(keypath, self.working_folder )

        if addtoken_bool:
            tokensize_bytes, token_size_int = tf.universal_return_string_to_LE_bytes_and_int(tf.get_value_of_keyword_from_block(blockcontents, "tokensize:"), 4)
            token_value_string = tf.get_value_of_keyword_from_block(blockcontents, "token:")
            token_bytes = tf.get_token_bytes(token_value_string, token_size_int)
            total_length = 28 +(int(keysize / 8) * 2) + token_size_int
            self.offset_from_top_of_tim += total_length
            return self.create_block_header("RSAT", total_length) + keyid_bytes + tokensize_bytes + \
                keyalg_bytes + keysubtype_bytes + hash_alg_bytes + keysize_bytes + public_bytes + \
                    modulus_bytes + token_bytes
        else:
            total_length = 24 + (int(keysize / 8) * 2)
            self.offset_from_top_of_tim += total_length
            return self.create_block_header("RSAK", total_length) + keyid_bytes + keyalg_bytes + keysubtype_bytes + \
                hash_alg_bytes + keysize_bytes + public_bytes + modulus_bytes

    def build_transfer_key_manifest_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        dest_address_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "destinationaddress:", 8)
        self.offset_from_top_of_tim += 16
        return self.create_block_header("TRKM", 16) + dest_address_bytes

    def build_unwrap_key_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        wrapperid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "wrapperid:", 4)
        keyid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "keyid:", 4)
        self.offset_from_top_of_tim += 16
        return self.create_block_header("UNWR", 16) + wrapperid_bytes + keyid_bytes

    def build_verify_compound_image_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        imageid_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        self.offset_from_top_of_tim += 12
        return self.create_block_header("VCOI", 12) + imageid_bytes

    def build_verify_pie_image_bin(self, blockcontents):
        tf.progress_indicate(self.inhibit_messages)
        pie_dict = {"false":0,"true":1}
        imageindex_bytes = tf.convert_keyword_numeric_string_to_bytes(blockcontents, "imageindex:", 4)
        lockpie_bytes = tf.convert_dict_value_to_bytes(blockcontents, "lockpie:", pie_dict, 4)
        self.offset_from_top_of_tim += 16
        return self.create_block_header("VERI", 16) + imageindex_bytes + lockpie_bytes

    #--------------------------------------------------------------------------
    # Generic functions and utilities
    #--------------------------------------------------------------------------
    def update_TIMHeader_flags(self, bit_position_int, value_int):
        tf.progress_indicate(self.inhibit_messages)
        mask = 0
        if value_int == 1:
            mask = 1 << bit_position_int
            self.tim_header_flag_int = (self.tim_header_flag_int | mask)
        else:
            mask = ~(1 << bit_position_int)
            self.tim_header_flag_int = (self.tim_header_flag_int & mask)

    def set_arch_width_and_tim_version(self):
        tf.progress_indicate(self.inhibit_messages)
        #extract the architecture width from the raw header block
        for blocks in self.block_names_list:
            if blocks == "header:":
                arch_value = tf.get_value_of_keyword_from_block(self.block_contents_list[self.block_names_list.index("header:")],"architecture:")
                if not arch_value in ["x32", "X32", "x64", "X64"]:
                    tf.message("Unknown Architecture specified in Header. Must be x32 or x64, but see: " + arch_value, "fatal", False)
                if tf.equals_ignore_case("x32", arch_value):
                    self.architecture_width = 4
                    self.update_TIMHeader_flags(0,0)
                else:
                    self.architecture_width = 8
                    self.update_TIMHeader_flags(0,1)

                version = tf.get_value_of_keyword_from_block(self.block_contents_list[self.block_names_list.index("header:")],"softwareprotocolversion:")
                self.timversion_bytes = tf.universal_convert_string_to_LE_bytes(version, 4)

    def get_instruction_length(self, instruction_line):
        tf.progress_indicate(self.inhibit_messages)
        # instructions length depends on the number of params and the current architecture.
        # the exception is that the movq instruction is always 64 bits for the params.
        opcode = num_params = 0
        line_as_tokens = tf.split_by_whitespace(instruction_line)
        if not line_as_tokens[0] == "functionindex:":
            opcode, num_params = self.get_instruction_info(line_as_tokens[0])
        if opcode != 5:
            instruction_length = 4 + (num_params * self.architecture_width)
        else:
            instruction_length = 4 + (num_params * 8)
        return instruction_length

    def build_instruction(self, instruction_line):
        tf.progress_indicate(self.inhibit_messages)
        """
        - lookup the instruction from the main data table to get # of expected params
            - throw an error if number of params on line don't match
        - put each param in a list for processing - check here for expected number of params against actual
        - for each param:
            -- determine param type - value, variable, indirect-variable or relative
        - construct instruction with info on params
        - do lookup on variable list and construct the proper binary parameters.
        """
        insbytes = bytearray()
        parambytes = bytearray()
        # init a list of param values
        param_values = list()
        # list to lookup offsets for parameter type
        param_type_bits = ((16, 17), (18, 19), (20, 21), (22, 23), (24, 25)) # Rel, Ind
        # break the line into tokens
        token_list = tf.split_by_whitespace(instruction_line)
        #get the number of expected parameters and opcode for instruction
        opcode, num_params = self.get_instruction_info(token_list[0])
        # confirm we have the correct expected tokens in the instruction line
        if not len(token_list) == num_params + 1:
            tf.message("Badly formed instruction at: " + instruction_line +"\nIncorrect number of parameters.", "fatal", False)
        # set the opcode first
        instruction_int = opcode
        instruction_int += num_params << 8 # set the number of instructions
        # if the opcode is for movq, need to force 8 byte params
        force_8 = False
        if opcode == 5:
            force_8 = True
        if num_params == 0: # there are some opcodes without params.
            insbytes = tf.convert_int_to_little_endian(instruction_int, 4)
        else:
            for param in range(0, num_params):
                processed_param, indirect, relative = self.process_instruction_var(token_list[param+1], force_8)
                param_values.append(processed_param)
                instruction_int += relative << param_type_bits[param][0]
                instruction_int += indirect << param_type_bits[param][1]

                insbytes = tf.convert_int_to_little_endian(instruction_int, 4)
                parambytes = bytearray()
                for bytestream in param_values:
                    parambytes += bytestream
        return insbytes + parambytes

    def process_instruction_var(self, var_string, force_8_width):
        tf.progress_indicate(self.inhibit_messages)
        # return processed_value_of_variable_as_bytes, Indirect_bit(0 or 1), Relative_bit(0 or 1)
        indirect_bit = 0
        relative_bit = 0
        if self.architecture_width == 4 and not force_8_width == True:
            processed_var = tf.convert_int_to_little_endian(0, 4)
            returned_width = 4
        else:
            processed_var = tf.convert_int_to_little_endian(0, 8)
            returned_width = 8
        '''
            - if either a hex or decimal number, then treat as just a number. Ind=0, Rel=0
            - if a variable in the variables list, then is relative.          Ind=0, Rel=1
            - If a variable and preceeded by an asterisk (*), then indirect and relative. Ind=1, Rel=1
            - if a hex or decimal number preceeded by an asterisk (*), then indirect. Ind=1, rel=0

            If relative, then the variable must have been defined in a data block and the result is an offset to that variable.
            If indirect, then the variable is a reference to some memory location
            If indirect-relative, this refers to a variable stored within TIM data which contains the address of some external memory.
        '''
        if var_string[0:1] == "*":
            indirect_bit = 1
            var_string = var_string.replace("*", "").strip()
        if var_string in self.data_block_variable_name_list:
            relative_bit = 1
            # get offset of variable in table
            offset = self.data_block_variable_offset_list[self.data_block_variable_name_list.index(var_string)]
            processed_var = tf.convert_int_to_little_endian(offset, returned_width)
        # if not a variable, then it must be a number
        else:
            try:
                processed_var = tf.universal_convert_string_to_LE_bytes(var_string, returned_width)
            except:
                tf.message("Instruction variable: \"" + var_string + "\" not found in datablock, or badly formed numeric value found.", "fatal", self.inhibit_messages)
        return processed_var, indirect_bit, relative_bit

    def get_instruction_info(self, instruction):
        tf.progress_indicate(self.inhibit_messages)
        # return the opcode, number_of_params
        found = False
        index = 0
        for i in range(0, len(self.all_keyword_data)):
            if instruction == self.all_keyword_data[i][0] and self.all_keyword_data[i][1] == "I":
                index = i
                found = True
        if found == True:
            return int(self.all_keyword_data[index][3]), int(self.all_keyword_data[index][4])
        elif instruction in ("functionindex:", ""):
            pass
        else:
            tf.message("Invalid instruction discovered in TIM Text: " + instruction, "fatal", self.inhibit_messages)

    def wrap_base64aes_key(self, keytowrap_path, wrappingkey_path):
        tf.progress_indicate(self.inhibit_messages)
        # convert the keys from base64 to binary
        # return a wrapped key as a binary.
        keytowrap_bin = tf.decode_base64_to_binary(keytowrap_path)
        wrappingkey_bin = tf.decode_base64_to_binary(wrappingkey_path)
        return aes_key_wrap(wrappingkey_bin, keytowrap_bin, backend=default_backend())

program = build_timv4(sys.argv)
