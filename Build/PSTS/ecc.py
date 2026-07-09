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

class ecc:
    def __init__(self, argv):
        self.version = "0.3"
        self.inhibit_messages = False
        self.working_folder = ""

        self.mPV = [1,2,4,8,16,32,64,128,256,17,34,68,136,272,49,98,196,
                392,257,19,38,76,152,304,113,226,452,409,291,87,174,348,169,
                338,181,362,197,394,261,27,54,108,216,432,369,243,486,477,427,
                327,159,318,109,218,436,377,227,454,413,299,71,142,284,41,82,
                164,328,129,258,21,42,84,168,336,177,354,213,426,325,155,310,
                125,250,500,505,483,471,447,367,207,414,301,75,150,300,73,146,
                292,89,178,356,217,434,373,251,502,509,491,455,415,303,79,158,
                316,105,210,420,345,163,326,157,314,101,202,404,313,99,198,396,
                265,3,6,12,24,48,96,192,384,273,51,102,204,408,289,83,
                166,332,137,274,53,106,212,424,321,147,294,93,186,372,249,498,
                501,507,487,479,431,335,143,286,45,90,180,360,193,386,277,59,
                118,236,472,417,339,183,366,205,410,293,91,182,364,201,402,309,
                123,246,492,457,387,279,63,126,252,504,481,467,439,383,239,478,
                429,331,135,270,13,26,52,104,208,416,337,179,358,221,442,357,
                219,438,381,235,470,445,363,199,398,269,11,22,44,88,176,352,
                209,418,341,187,374,253,506,485,475,423,351,175,350,173,346,165,
                330,133,266,5,10,20,40,80,160,320,145,290,85,170,340,185,
                370,245,490,453,411,295,95,190,380,233,466,437,379,231,462,397,
                267,7,14,28,56,112,224,448,401,307,119,238,476,425,323,151,
                302,77,154,308,121,242,484,473,419,343,191,382,237,474,421,347,
                167,334,141,282,37,74,148,296,65,130,260,25,50,100,200,400,
                305,115,230,460,393,259,23,46,92,184,368,241,482,469,443,359,
                223,446,365,203,406,317,107,214,428,329,131,262,29,58,116,232,
                464,433,371,247,494,461,395,263,31,62,124,248,496,497,499,503,
                511,495,463,399,271,15,30,60,120,240,480,465,435,375,255,510,
                493,459,391,287,47,94,188,376,225,450,405,315,103,206,412,297,
                67,134,268,9,18,36,72,144,288,81,162,324,153,306,117,234,
                468,441,355,215,430,333,139,278,61,122,244,488,449,403,311,127,
                254,508,489,451,407,319,111,222,444,361,195,390,285,43,86,172,
                344,161,322,149,298,69,138,276,57,114,228,456,385,275,55,110,
                220,440,353,211,422,349,171,342,189,378,229,458,389,283,39,78,
                156,312,97,194,388,281,35,70,140,280,33,66,132,264,1]

        self.mVP = [0xFFFF,0,1,130,2,260,131,290,3,420,261,235,132,213,291,390,4,
                9,421,19,262,69,236,343,133,332,214,39,292,365,391,377,5,
                507,10,503,422,325,20,495,263,63,70,462,237,169,344,405,134,
                14,333,139,215,149,40,479,293,473,366,176,392,441,378,199,6,
                329,508,417,11,470,504,60,423,95,326,92,21,306,496,111,264,
                426,64,144,71,269,463,29,238,98,170,187,345,156,406,279,135,
                499,15,126,334,122,140,413,216,114,150,359,41,52,480,455,294,
                24,474,338,367,431,177,299,393,309,442,193,379,81,200,448,7,
                67,330,363,509,258,418,211,12,147,471,439,505,323,61,167,424,
                267,96,154,327,468,93,304,22,429,307,79,497,120,112,50,265,
                466,427,118,65,256,145,321,72,32,270,487,464,254,30,252,239,
                74,99,220,171,34,188,182,346,272,157,244,407,489,280,315,136,
                173,500,459,16,36,127,232,335,190,123,356,141,184,414,89,217,
                241,115,484,151,76,360,436,42,101,53,225,481,222,456,353,295,
                409,25,56,475,491,339,286,368,282,432,228,178,317,300,207,394,
                348,310,45,443,274,194,372,380,159,82,104,201,246,449,399,8,
                18,68,342,331,38,364,376,510,129,259,289,419,234,212,389,13,
                138,148,478,472,175,440,198,506,502,324,494,62,461,168,404,425,
                143,268,28,97,186,155,278,328,416,469,59,94,91,305,110,23,
                337,430,298,308,192,80,447,498,125,121,412,113,358,51,454,266,
                153,467,303,428,78,119,49,66,362,257,210,146,438,322,166,73,
                219,33,181,271,243,488,314,465,117,255,320,31,486,253,251,240,
                483,75,435,100,224,221,352,172,458,35,231,189,355,183,88,347,
                44,273,371,158,103,245,398,408,55,490,285,281,227,316,206,137,
                477,174,197,501,493,460,403,17,341,37,375,128,288,233,388,336,
                297,191,446,124,411,357,453,142,27,185,277,415,58,90,109,218,
                180,242,313,116,319,485,250,152,302,77,48,361,209,437,165,43,
                370,102,397,54,284,226,205,482,434,223,351,457,230,354,87,296,
                445,410,452,26,276,57,108,476,196,492,402,340,374,287,387,369,
                396,283,204,433,350,229,86,179,312,318,249,301,47,208,164,395,
                203,349,85,311,248,46,163,444,451,275,107,195,401,373,386,381,
                382,160,383,83,161,105,384,202,84,247,162,450,106,400,385]

        self.BCM_OTP_PUBKEY_DEGIST_LEN =  8
        self.BCM_HW_CTRL_0_OFFSET =   0
        self.BCM_HW_CTRL_1_OFFSET =   1
        self.BCM_OTP_PUBKEY_M_DEGIST_OFFSET =  6
        self.BCM_OTP_PUBKEY_M_DEGIST_ECC_OFFSET = 14
        self.BCM_OTP_TOKEN_OFFSET = 4
        self.BCM_OTP_TOKEN_ECC_OFFSET  = 5
        self.MAX_OTP_READ_TIMEOUT  =  1000000
        self.BCM_SECURITY_OTP_READ_TIMEOUT  =    0x01
        self.BCM_SECURITY_BLANK_OTP = 0x10
        self.BCM_SECURITY_INVALID_OTP  =   0x11
        self.BCM_SECURITY_ALL_ZERO_OTP  =  0x12
        self.BCM_RSA_BUF_BIT_LEN_1024  =  1024
        self.BCM_RSA_BUF_BIT_LEN_2048  =  2048

        self.gt4 =[1,1,1,0,0,1,1,0,0,0,0,1,0,1,0,1,1,1,0,0,1,1,0,0,0,1,0,0,1,1,0,1,0,0,0,0,1]
        self.gt2 =[1,0,0,1,0,0,1,0,1,0,1,1,1,0,0,1,0,0,1]
        self.MAX_ECC_PARITY_LEN_IN_BITS = 36
        self.MAX_ECC_CDWD_LEN_IN_BYTES = 37
        self.MAX_T = 4

        self.GF_SIZE = 512
        self.ErrorCode = 0

        self.reverseBitsByte(0x23)
        self.parse_command_line(sys.argv)

    def parse_command_line(self, command_line_list):
        in_file = ""
        has_infile = False
        has_outfile = False
        working_folder_set = False

        if len(command_line_list) <= 1:
            print(tf.get_delimited_segment_from_helpfile("help_install"))
            print(tf.get_delimited_segment_from_helpfile("help_error_correction_code"))
            exit(0)
        else:
            for i in range(0, len(command_line_list)):
                if command_line_list[i].lower() == "-help":
                    print(tf.get_delimited_segment_from_helpfile("help_error_correction_code"))
                    exit(0)
                elif command_line_list[i].lower() == "-in_file":
                    in_file = command_line_list[i+1].replace("\"", "")
                    if os.path.getsize(in_file) > 32:
                        tf.message("Input file is larger than 256 bits!", "fatal", False)
                    has_infile = True
                elif command_line_list[i].lower() == "-out_file":
                    out_file = command_line_list[i+1].replace("\"", "")
                    has_outfile = True
                elif command_line_list[i].lower() == "-working":
                    self.working_folder = command_line_list[i+1]
                    tf.create_new_working_folder(self.working_folder)
                    working_folder_set = True
                elif command_line_list[i].lower() == "-quiet":
                    self.inhibit_messages = True
                elif command_line_list[i].lower() == "-about":
                    print(str(self.version))
                    exit(0)
                else:
                    pass

            # check for working folder and create if not specified
            if not working_folder_set:
                users_home = os.path.expanduser("~")
                work_folder = "pst_working"
                self.working_folder = os.path.join(users_home, work_folder)
                if not os.path.exists(self.working_folder):
                    os.makedirs(self.working_folder)
                    tf.message("Working Folder created at: " + self.working_folder, "info", self.inhibit_messages)

            if not has_infile:
                tf.message("No input file has been specified! Use -in_file to specify.", "fatal", False)

            if not has_outfile:
                time_stamp = tf.create_time_stamp()
                outfile_name = "ECC_Encoded_File_" + time_stamp + ".bin"
                rev_outfile_name = "Bit_reversed_ECC_Encoded_File_" + time_stamp + ".bin"
                outfile = os.path.join(self.working_folder, outfile_name)
                rev_out_file = os.path.join(self.working_folder, rev_outfile_name)
            else:
                outfile = os.path.join(self.working_folder, out_file)
                rev_outfile_name = "reversed_" + out_file
                rev_out_file = os.path.join(self.working_folder, rev_outfile_name)

            self.compute_ecc(in_file, outfile, rev_out_file)

    def compute_ecc(self, in_file, outfile, rev_outfile):
        #time_stamp = tf.create_time_stamp()
        #outfile_name = "ECC_Encoded_File_" + time_stamp + ".bin"
        #rev_outfile_name = "Bit_reversed_ECC_Encoded_File_" + time_stamp + ".bin"
        #outfile = os.path.join(self.working_folder, outfile_name)
        #rev_outfile = os.path.join(self.working_folder, rev_outfile_name)
        result = bytearray()
        reversed_result = bytearray()
        in_bytes = tf.input_file_as_bytes(in_file)
        #print("length of in_bytes: " + str(len(in_bytes)))
        result = self.ecc_encode(in_bytes)
        #print("returned: " + str(len(result)))
        #for val in result:
        #    print(hex(val))
        tf.output_bytes_as_file(result, outfile)
        tf.message("Created file: " + outfile, "info", self.inhibit_messages)
        reversed_result = self.reverseBits_byteStream(result)
        tf.output_bytes_as_file(reversed_result, rev_outfile)
        tf.message("Created file: " + rev_outfile, "info", self.inhibit_messages)

    def reverseBits_byteStream(self, in_bytes):
        reversed_bytes = tf.invert_bytestream(in_bytes)
        reversed_bits_in_bytes = bytearray()
        for i in range(0, len(in_bytes)):
            reversed_bits_in_bytes.append(self.reverseBitsByte(reversed_bytes[i]))
        return reversed_bits_in_bytes

    def reverseBitsByte(self, in_byte):
        #print("input is: " + hex(in_byte))
        y = 0
        for position in range(7, -1, -1):
            y += ((in_byte & 1) << position)
            in_byte >>= 1
        #print("output is: "+ hex(y))
        return y

    def mECUMul(self, x, y):
        px = 0
        py = 0
        if x == 0 or y == 0:
            return 0
        else:
            px = self.mVP[x]
            py = self.mVP[y]
            px += py
            px %= (self.GF_SIZE -1)
            x = self.mPV[px]
        return x

    def mECUInv(self, x):
        px = 0
        if x== 0:
            return 0
        else:
            px = self.GF_SIZE -1 - self.mVP[x]
            x = self.mPV[px]
            return x

    def syndromeComputation(self, received_bytes):
        i = 0
        j = 0
        synd_len = 4 # hard-coded
        syndromes_returned = list() # should be length of synd_len which is 4
        current_bit = 0
        cdwd_len = (len(received_bytes) * 8) - 6
        for i in range(0, len(synd_len)):
            syndromes_returned[i] = 0

        for i in range(0, len(cdwd_len)):
            current_bit = (received_bytes[i / 8] >> (i % 8)) & 1
            for j in range(0, synd_len):
                if current_bit == 1:
                    syndromes_returned[j] ^= 1
                if i < (cdwd_len - 1):
                    syndromes_returned[j] = self.mECUMul(syndromes_returned[j], self.mPV[1+j])

        return syndromes_returned

    def BMA(self, syndromes, t):
        L = 0
        r = 0
        i = 0
        j = 0
        lambda_returned = list()
        for i in range(0, (2*t) +1):
            lambda_returned[i] = 0

        B = list()
        lambda_buffer = list()

        for i in range(0, (2*self.MAX_T +1)):
            B[i] = 0
            lambda_buffer[i] = 0

        delta = 0
        Delta = 0

        lambda_returned[0] = 1
        B[0] = 1
        lambda_buffer[0] = 1

        delta = 0

        while r < 2 * t:
            r += 1
            Delta = 0

            for j in range(0, L+1):
                Delta ^= self.mECUMul(lambda_returned[j], syndromes[r-1-j])

        if not Delta == 0 and 2 * L <= (r-1):
            delta = 1
            L=r-L
        else:
            delta = 0

        for i in range(1, (2 * t)+1):
            lambda_buffer[i] = lambda_returned[i]^self.mECUMul(Delta, B[i -1])

        if delta == 0:
            for i in range(2 * t, 1, -1):
                B[i] = B[i-1]
            B[0] = 0
        else:
            Delta_inv = self.mECUInv(Delta)
            for i in range(0, (2*t)+1):
                B[i] = self.mECUMul(Delta_inv, lambda_returned[i])

        for i in range(0, (2*t) +1):
            lambda_returned[i] = lambda_buffer[i]

        return lambda_returned

    def chienSearch(self, lambda_int, received_bytes):
        length = 0
        length = (len(received_bytes) * 8) - 6

        deg = 4
        value = 0
        i = 0
        j = 0
        error_vector = list()

        for i in range(0, 37):
            error_vector[i] = 0

        adder = 0
        if length % 8 == 0:
            adder = 1
        else:
            adder = 0

        cdwd_len_in_byte = length / 8 + adder
        corrections = 0

        while (lambda_int[deg] == 0):
            deg -= 1

        for i in range(0, len):
            value = 0
            for j in range(0, deg+1):
                value ^= self.mECUMul(lambda_int[j], self.mPV[((self.GF_SIZE - 1 - (len - 1 - i)) * j) % (self.GF_SIZE-1)])

            if value == 0:
                error_vector[i / 8] ^= (1 << (i % 8))
                corrections += 1

        recovered_bytes = list()

        for i in range(0, cdwd_len_in_byte):
            recovered_bytes[i] = received_bytes[i]^error_vector[i]

        # set the global error indicator if there are too many corrections

        if not corrections == deg:
            self.ErrorCode = self.BCM_SECURITY_INVALID_OTP
        else:
            self.ErrorCode = 0

        return recovered_bytes

    def ecc_encode(self, inbytes):
        #Hard-coded values
        #degree = 18
        #output parity (retVal) = 3 bytes of which 18 bits of the 24 is the result
        outstream = bytearray()
        retval_int = list()
        i = 0
        j = 0
        inbytes_length = len(inbytes) * 8
        codewordi = 0
        fdbk = 0
        r = list()
        for i in range(0, 36):
            r.append(0)

        outstream = inbytes

        for i in range(0, 3):
            retval_int.append(0)

        for i in range(0, inbytes_length):
            codewordi = (inbytes[int(i / 8)] >> (i % 8)) & 1
            fdbk = ((r[17] + codewordi) % 2)

            for j in range(17, 0, -1):
                r[j] = ((fdbk * self.gt2[17 - j + 1] + r[j - 1]) % 2)

            r[0] = fdbk

        for i in range(0, 18):
            retval_int[int(i / 8)] = retval_int[int(i / 8)] | (r[17 - i] << (i % 8))

        retval_bytes = bytearray(retval_int)

        outstream += retval_bytes
        retVal = outstream

        return retVal

    def ecc_decode(self, received_bytes):
        syndromes = list() # of integers
        lambda_int = list() # of integers
        i = 0

        returned_length = len(received_bytes) - 3
        actualreturnedbytes = bytearray() # length of returned_length

        syndromes = self.syndromeComputation(received_bytes)
        lambda_int = self.BMA(syndromes, 2)
        recovered_bytes = self.chienSearch(lambda_int, received_bytes )

        if not self.ErrorCode == 0:
            tf.message("Errors were detected during the decode operation.", "info", self.inhibit_messages)

        # remove the ecc bytes which are 3 at the end
        for i in range(0, returned_length):
            actualreturnedbytes[i] = recovered_bytes[i]

        return actualreturnedbytes

program = ecc(sys.argv)
