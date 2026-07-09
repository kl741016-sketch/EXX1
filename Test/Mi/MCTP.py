#!/usr/bin/python
import sys
import os
import os.path
import ctypes
import traceback
from time import sleep
import time
import re
import config
import readline
from mylog import MyLog
#from fcntl import ioctl
#import array
import struct
import atexit
import rlcompleter
import itertools
from crc32c import crc32c
from binascii import hexlify

#0, 8, 32, 50, 90, 96, 154, 242, 248


if __name__ == "__main__":

    tried = 0
    #MCTP case
    #Single packet
    ERROR = [0x0F, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xab]
    SETEID = [0x0a, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x00, 0x80, 0x01, 0x00, 0xab]
    GETEID = [0x08, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x00, 0x80, 0x02]
    GETEUUID = [0x08, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x00, 0x80, 0x03]
    GETVERSION = [0x09, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x00, 0x80, 0x04, 0x00]
    GETMSGTYPE = [0x08, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x00, 0x80, 0x05]
    #MI case

    #NVMe-MI command - Read NVMe-MI Data Structure
    MIcmdHdr = [0x19, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x84, 0x08, 0x00, 0x00]
    OPcode = [0x04, 0x00, 0x00, 0x00] #Config Get
    DWORD0 = [0x00, 0x00, 0x00, 0x00] #SMBus Freq
    DWORD1 = [0]*4
    ReqData = []
    PECcode = [0x22, 0x50, 0xc1, 0xc2]
    MI = [0x19, 0x03, 0x01, 0x00, 0x10, 0xc8, 0x84, 0x08, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x50, 0xc1, 0xc2]




    if str(sys.argv[1]) == "1":

        while 1:

            result = config.smb(config.SA_MI, 0x0f, 'write', SETEID)

            sleep(0.5)
            result = config.smb(config.SA_MI, 0x0f, 'read', [0])


            
            break

    if str(sys.argv[1]) == "2":

        while 1:

            result = config.smb(config.SA_MI, 0x0f, 'write', GETEID)
            sleep(0.2)
            result = config.smb(config.SA_MI, 0x0f, 'read', [0])


            
            break
    
    if str(sys.argv[1]) == "3":

        while 1:

            result = config.smb(config.SA_MI, 0x0f, 'write', GETEUUID)

            sleep(0.2)
            result = config.smb(config.SA_MI, 0x0f, 'read', [0])


            
            break
    
    if str(sys.argv[1]) == "4":

        while 1:

            result = config.smb(config.SA_MI, 0x0f, 'write', GETVERSION)

            sleep(0.2)
            result = config.smb(config.SA_MI, 0x0f, 'read', [0])


            
            break

    if str(sys.argv[1]) == "5":

        while 1:

            result = config.smb(config.SA_MI, 0x0f, 'write', GETMSGTYPE)

            sleep(0.2)
            result = config.smb(config.SA_MI, 0x0f, 'read', [0])


            
            break

    if str(sys.argv[1]) == "6":

        while 1:

            result = config.smb(config.SA_MI, 0x0f, 'write', MIcmdHdr+OPcode+DWORD0+DWORD1+PECcode)

            # sleep(0.2)
            # result = config.smb(config.SA_MI, 0x0f, 'read', [0])


            
            break

    if str(sys.argv[1]) == "7":

        while 1:
            DummyLen = (int)(sys.argv[2])

            print("%d" % DummyLen)
            DUMMY = [0]*(DummyLen-11)
            MIcmdHdr[0] = (DummyLen-2)
            result = config.smb(config.SA_MI, 0x0f, 'write', MIcmdHdr+DUMMY)

            # sleep(0.2)
            # result = config.smb(config.SA_MI, 0x0f, 'read', [0])


            
            break

    print("OK*****")

