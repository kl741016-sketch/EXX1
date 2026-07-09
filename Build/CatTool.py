#!/usr/bin/env python
import getopt, sys, os, fnmatch, shutil

"""Tool to read file(s)"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent file cat tool")
    print ("Usage: cattool {files}")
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
            with open(argv[i], 'r') as f:
                shutil.copyfileobj(f, sys.stdout)

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

