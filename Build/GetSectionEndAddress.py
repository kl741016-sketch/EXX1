#!/usr/bin/env python
import getopt, sys, os, fnmatch, re

"""Tool to get section start address from previous core's built .lst file"""

__copyright__   = "Copyright 2017, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent get section end address tool")
    print ("Usage: GetSectionEndAddress.py <source file> <section name>")
    return

#=============================================================================
#  
#=============================================================================
def py_main(argc, argv):

    if (argc!=2):
        Usage()
        exit(1)

    startAddress = 0
    sectionSize = 0
    findSection = False
    file = open(argv[0], "r")
    text = file.readlines()
    file.close()

    for line in text:
        if findSection == True and "Load Region" in line:
            print("0x%08X"%(startAddress + sectionSize))
            return
        if "Load Region "+argv[1] in line:
            stringStartAndSize = re.match(r".*Base: 0x(\w+), Size: 0x(\w+), Max.*", line)
            startAddress = int(stringStartAndSize.group(1), 16)
            findSection = True
        if findSection == True and "Execution Region" in line:
            stringStartAndSize = re.match(r".*Base: 0x(\w+), Size: 0x(\w+), Max.*", line)
            executionSize = int(stringStartAndSize.group(2), 16)
            sectionSize += executionSize

    print("0x%08X"%(startAddress + sectionSize))

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

