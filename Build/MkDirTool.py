#!/usr/bin/env python
import getopt, sys, os, fnmatch
import errno

"""Tool to make a new directory"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent directory creation tool")
    print ("Usage: mkdirtool <directory>")
    return

#=============================================================================
#  
#=============================================================================
def py_main(argc, argv):

    if (argc != 1):
        Usage()
        exit(1)

    try:
        os.makedirs(argv[0])
    except OSError as exc:
        if exc.errno == errno.EEXIST and os.path.isdir(argv[0]):
            pass
        else:
            raise

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

