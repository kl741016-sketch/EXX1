#!/usr/bin/env python
import getopt, sys, os, fnmatch

"""Tool to delete file(s)"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent file deletion tool")
    print ("Usage: deltool {files}")
    return

#=============================================================================
#  
#=============================================================================
def py_main(argc, argv):

    if (argc<1):
        Usage()
        exit(1)

    for i in range(0, argc):
        if os.path.isfile(argv[i]):
            os.remove(argv[i])

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

