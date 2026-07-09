#!/usr/bin/env python
import getopt, sys, os, fnmatch, shutil

"""Tool to remove a directory"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent directory deletion tool")
    print ("Usage: rmdirtool <directory>")
    return

#=============================================================================
#  
#=============================================================================
def py_main(argc, argv):

    if (argc != 1):
        Usage()
        exit(1)

    shutil.rmtree(argv[0], True)

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

