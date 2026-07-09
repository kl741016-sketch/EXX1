#!/usr/bin/env python
import getopt, sys, os, fnmatch

"""Tool to search for a substring in a string"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent substring tool")
    print ("Usage: substringtool <string> <starting character> <number of characters>")
    return

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):

    if (argc!=3):
        Usage()
        exit(1)

    position = int(argv[1])
    length   = int(argv[2])

    print(argv[0][position:position + length])
#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])
