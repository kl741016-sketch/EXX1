#!/usr/bin/env python
import getopt, sys, os, fnmatch

"""Tool to 'touch' a file"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent file touch tool")
    print ("Usage: touchtool {files}")
    return

#=============================================================================
#  
def touch(fname, mode=0o666, dir_fd=None, **kwargs):
    if (sys.version_info >= (3, 3)):
        flags = os.O_CREAT | os.O_APPEND
        with os.fdopen(os.open(fname, flags=flags, mode=mode, dir_fd=dir_fd)) as f:
            os.utime(f.fileno() if os.utime in os.supports_fd else fname,
                dir_fd=None if os.supports_fd else dir_fd, **kwargs)
    else:
        with open(fname, 'a'):
            os.utime(fname, None)

#=============================================================================
def py_main(argc, argv):

    if (argc<1):
        Usage()
        exit(1)

    for i in range(0, argc):
        touch(argv[i])

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])        

