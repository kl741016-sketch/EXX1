#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch, re

"""Tool to find FW information in a file"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent FW information extraction tool")
    print ("Usage: ExtractFwRev <fileIn>")
    return

#=============================================================================
#  
#=============================================================================
def py_main(argc, argv):

    if (argc != 1):
        Usage()
        exit(1)

    for line in open(argv[0]):
        if 'cFirmwareVersion[]' in line:
            result = re.sub(r'.*\{\ \"(.*)\"\ \}.*',r'\1',line).replace('" "','')
            print(result, end="")
            exit(0)

    exit(1)

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

