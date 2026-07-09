#!/usr/bin/env python
import getopt, sys, os, fnmatch

"""Tool to find the full path of an executable"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#  
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Platform independent 'which' tool")
    print ("Usage: whichtool [-q] <file>")
    return

#=============================================================================
#  
#=============================================================================
#
def which(program):
    import os
    def is_exe(fpath):
        return (os.path.isfile(fpath) and os.access(fpath, os.X_OK)) or (os.path.isfile(fpath + '.exe') and os.access(fpath + '.exe', os.X_OK))

    fpath, fname = os.path.split(program)
    if fpath:
        if is_exe(program):
            return program
    else:
        for path in os.environ["PATH"].split(os.pathsep):
            path = path.strip('"')
            exe_file = os.path.join(path, program)
            if is_exe(exe_file):
                return exe_file

    return None
    
def py_main(argc, argv):

    try:
        opts, args = getopt.getopt(argv[1:], "q", ["quiet"])
    except (getopt.GetoptError, err):
        print (str(err))
        Usage()
        sys.exit(1)

    for o, a in opts:
        if o == "-q":
            f = open(os.devnull, 'w')
            sys.stdout = f
        else:
            Usage()
            sys.exit(1)

    if len(args) != 1:
        print(args)
        Usage()
        sys.exit(1)

    w = which(args[0])
    if (w == None):
        sys.exit(1)
    else:
        print(w)
        sys.exit(0)

#=============================================================================
#  
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv)        

