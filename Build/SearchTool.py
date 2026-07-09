#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch

"""Tool to search in files"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent file search tool")
    print ("Usage: searchtool <string> [string] [string] [...] <file>")
    return

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):

    if (argc < 2):
        Usage()
        exit(1)

    for line in open(argv[argc-1]):
        for i in range(0,argc-1):
            if argv[i] in line:
                print(line, end="")

#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])
