#!/usr/bin/env python
import getopt, sys, os, fnmatch

"""Tool to determine if a file exists"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent file exists tool")
    print ("Usage: existstool <file>")
    return

#=============================================================================
#  
#=============================================================================
def py_main(argc, argv):

    if (argc != 1):
        Usage()
        exit(1)

    sys.exit(0 if os.path.exists(argv[0]) else 1)

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

