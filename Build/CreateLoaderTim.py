#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch, time, re, uuid, subprocess, binascii, struct, shutil
from subprocess import PIPE, Popen

"""Tool to generate the binary image file for the .hex file(s)"""

__copyright__   = "Copyright 2020, Marvell International Ltd. and its affiliates."


#=============================================================================
#
#=============================================================================
def Usage():
    print ("Marvell Create Tim binary tool", file = sys.stderr)
    print ("Usage: CreateLoaderTim.py <PSTS tool path> <LOADER hex binary>", file = sys.stderr)
    return

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):
    if (argc <2):
        Usage()
        return

    # print("Now path:",os.getcwd())
    os.chdir("Build")
    # print("Now path:",os.getcwd())

    projectPath = os.getcwd()
    # projectPath = projectPath.replace("Build", "")
    projectPath = os.path.abspath(os.path.join(projectPath, os.pardir)) + "/"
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

    # os.system("python3 ExtractFWAndCreateTimHeaderText.py " + loaderHexFile)
    os.system("python3 ExtractFWAndCreateTimHeaderText.py " + loaderHexFile + " " + argv[2] + " " + argv[3])
    os.system("python3 " + buildTimPy + " -timv4  -working " + dir_path + " -in_timtext TimHeader  -output_file TimHeader.bin")
    print("python3 MvCopy.py TimHeader.bin fw.bin " + timFileName + ".tim")
    os.system("python3 MvCopy.py TimHeader.bin fw.bin " + timFileName + ".tim")

    os.remove("TimHeader.bin")
    # os.remove("TimHeader")
    os.remove("fw.bin")

    os.remove("inner_blocks.bin")
    os.remove("tempdatatohash.bin")
    os.remove("processed_tim_text_for_reference.txt")

    pathArray = argv[1].split("/")

    # out_dirPath = projectPath + "Bin/"
    # out_dirPath = out_dirPath.replace(' ', '\ ').replace('(', '\(').replace(')', '\)')
    #print(out_dirPath)
    out_dirPath = projectPath + os.environ["_BIN_BASE_"] + "/"
    print(out_dirPath)
    os.system("cp " + timFileName + ".tim " + out_dirPath + timFileName + ".tim")

    os.remove(timFileName + ".tim")

    os.system("rm fwcode*")

#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])
