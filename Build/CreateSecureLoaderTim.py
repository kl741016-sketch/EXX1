#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch, time, re, uuid, subprocess, binascii, struct, shutil
from subprocess import PIPE, Popen
import secrets

"""Tool to generate the binary image file for the .hex file(s)"""

__copyright__   = "Copyright 2020, Marvell International Ltd. and its affiliates."


#=============================================================================
#
#=============================================================================
def Usage():
    print ("Marvell Create Secure Tim binary tool", file = sys.stderr)
    print ("Usage: CreateSecureLoaderTim.py <PSTS tool path> <LOADER hex binary>", file = sys.stderr)
    return

#=============================================================================
#   Make the input file to satisfy 16 bytes alignment.
#=============================================================================
def padding(inputFile, outputFile):
    inputFileLength = os.path.getsize(inputFile)
    paddingLength = inputFileLength % 16

    if paddingLength != 0:
        pad = b'\x00'* (16 - paddingLength)

        with open('padding.bin', "wb") as thefile:
            thefile.write(pad)

        print("python3 MvCopy.py " + inputFile + " padding.bin " + outputFile)
        os.system("python3 MvCopy.py " + inputFile + " padding.bin " + outputFile)
        os.remove("padding.bin")
        os.remove(inputFile)
    else:
        os.rename(inputFile, outputFile)
#=============================================================================
#   Encrypt the input file with AES-GCM-256.
#=============================================================================
def encrypt(pyPath, inputFile, outputFile, key, keyID, isKek, dirPath):
    with open('randomIV.bin', "wb") as thefile:
        thefile.write(secrets.token_bytes(12))

    if isKek:
        print("python3 " + pyPath + " -in_file " + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key " + key + " -key_id " + keyID + " is_l0kek -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + dirPath)
        os.system("python3 " + pyPath + " -in_file " + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key " + key + " -key_id " + keyID + " is_l0kek -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + dirPath)
    else:
        print("python3 " + pyPath + " -in_file " + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key " + key + " -key_id " + keyID + " -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + dirPath)
        os.system("python3 " + pyPath + " -in_file " + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key " + key + " -key_id " + keyID +" -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + dirPath)
    os.remove("randomIV.bin")

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):
    if (argc <2):
        Usage()
        return

    os.chdir("Build")

    projectPath = os.getcwd()
    projectPath = projectPath.replace("Build", "")
    print("P Path:", projectPath)

    loaderHexFile = projectPath + argv[1]
    loaderHexFile = loaderHexFile.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')
    print("Now DIR path:", loaderHexFile)

    buildTimPy = os.path.join(argv[0], "build_timv4.py")
    buildTimPy = buildTimPy.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')

    # Fix os.path can't handle ' ', '(', ')' bug
    dir_path = os.getcwd()
    dir_path = dir_path.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')
    timFilePath = os.path.basename(argv[1])
    timFilePath = timFilePath.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')
    timFileName = os.path.splitext(timFilePath)[0]
    timFileName = timFileName.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')

    if argv[2] == 'AES':
        os.system("python3 ExtractFWAndCreateSecureTimHeaderText.py " + loaderHexFile + " AES")
    else:
        os.system("python3 ExtractFWAndCreateSecureTimHeaderText.py " + loaderHexFile + " RSA3")

    # build tim0 and tim1 binary
    os.system("python3 " + buildTimPy + " -timv4  -working " + dir_path + " -in_timtext Tim0Header  -output_file Tim0.bin")
    os.system("python3 " + buildTimPy + " -timv4  -working " + dir_path + " -in_timtext Tim1Header  -output_file Tim1.bin")

    if argv[2] == 'RSA3':
        # signed tim0 + tim1 + image
        print("python3 MvCopy.py Tim0.bin Tim1.bin tempsign.bin " + timFileName + ".tim")
        os.system("python3 MvCopy.py Tim0.bin Tim1.bin tempsign.bin " + timFileName + ".tim")
        os.remove("Tim0.bin")
        os.remove("Tim1.bin")
        os.remove("tempsign.bin")
    elif argv[2] == 'AES':
        # Make TIM0, TIM1, and Iceloader to satisfy 16 bytes alignment.
        padding("Tim0.bin", "Tim0Header.bin")
        padding("Tim1.bin", "Tim1Header.bin")
        padding("tempsign.bin", "signature.bin")

        # encrypt TIM0, TIM1, and signed Iceloader with AES-GCM-256
        encryptTimPy = os.path.join(argv[0], "encrypt.py")
        encryptTimPy = encryptTimPy.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')
        
        # create AAD
        AAD = b'\x4B\x49\x43\x46\x58\x31\x76\x30'
        with open('AAD.bin', 'wb') as file:
            file.write(AAD)

        encrypt(encryptTimPy, "Tim0Header.bin", "encrypted_tim0Header.bin", "OTP3_AES_Key_256.base64", "0x83000000", True, dir_path)
        encrypt(encryptTimPy, "Tim1Header.bin", "encrypted_tim1Header.bin", "TIM0_AES_Key_256.base64", "0x83000002", False, dir_path)
        encrypt(encryptTimPy, "signature.bin", "encrypted_signature.bin", "TIM1_AES_Key_256.base64", "0x83000003", False, dir_path)

        # combine encrypted and signed TIM0 + TIM1 + Iceloader
        print("python3 MvCopy.py encrypted_tim0Header.bin encrypted_tim1Header.bin encrypted_signature.bin " + timFileName + ".tim")
        os.system("python3 MvCopy.py encrypted_tim0Header.bin encrypted_tim1Header.bin encrypted_signature.bin " + timFileName + ".tim")
        os.remove("Tim0Header.bin")
        os.remove("Tim1Header.bin")
        os.remove("signature.bin")
        os.remove("encrypted_signature.bin")
        # os.remove("temp_file_to_encrypt.bin")
        os.remove("encrypted_tim0Header.bin")
        os.remove("encrypted_tim1Header.bin")
        os.remove("AAD.bin")

    os.remove("Tim0Header")
    os.remove("Tim1Header")
    os.remove("fw.bin")
    os.remove("tempsignature.bin")
    os.remove("tempfiletosign.bin")
    os.remove("inner_blocks.bin")
    os.remove("tempdatatohash.bin")
    os.remove("processed_tim_text_for_reference.txt")
    os.remove("temp_hash.bin")

    pathArray = argv[1].split("/")

    out_dirPath = projectPath + os.environ["_BIN_BASE_"] + "/"
    out_dirPath = out_dirPath.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')

    os.system("cp " + timFileName + ".tim " + out_dirPath + timFileName + ".tim")

    os.remove(timFileName + ".tim")

    os.system("rm fwcode*")

#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])
