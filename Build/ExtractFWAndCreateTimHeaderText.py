#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch, time, re, uuid, subprocess, binascii, struct, shutil

"""Tool to generate the binary image file for the .hex file(s)"""

__copyright__   = "Copyright 2020, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
class LoadImageHeader(object):
    __slots__ = ("imageIndex", "mediaType", "partition", "imageLength", "sourceAddress", "reserved0", "loadAddress", "reserved1")

class HashImageHeader(object):
    __slots__ = ("signature", "opcode", "bloksize", "imageIndex", "hashAlgorithm", "hashData")

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def CreatTimHeaderTemplate(trusted, oemuniqueid, architecture, dir_path, fwType, drvCapa):
    global segmentNumber

    # ===== catch version from FirmwareVersion.h =====
    softwareprotocolversion = 0
    fwVerFile = os.path.abspath(os.path.dirname(os.getcwd())) + "/FirmwareVersion.h"
    print(fwVerFile)
    with open(fwVerFile, "r") as src:
        for line in src.readlines():
            item = line.split()
            cnt = len(item)
            if fwType == "normal": # for normal build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_ICE_VER_" + drvCapa:
                    softwareprotocolversion = int(item[-1][2:], 16)
            elif fwType == "Aging": # for aging build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_ICE_VER_AG_" + drvCapa:
                    softwareprotocolversion = int(item[-1][2:], 16)
            elif fwType == "Manufacture": # for manufacture build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_ICE_VER_MF_" + drvCapa:
                    softwareprotocolversion = int(item[-1][2:], 16)
            # if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_ICE_VER":
    
    targetFile = open('TimHeader', 'a+')
    targetFile.truncate(0) #clean old TimHeader file

    #add TimImageHeader
    oemuniqueid = ''.join((hex(ord(c))[2:]) for c in oemuniqueid) # change oemuniqueid from str to ASCII
    oemuniqueid = oemuniqueid.upper()
    strData = '\ttrusted: {:d}\n\tarchitecture: {}\n\toemuniqueid: 0x{}\n\tloadaddress: {:d}\n\tsoftwareprotocolversion: {:#010x}'.format(trusted, architecture, oemuniqueid, 0, softwareprotocolversion)
    strData = 'header:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    #iuput LoadImgHeader and HashImgHeader according to segmentNumber
    for num in range(0, segmentNumber+1):

        if num == 0:
            loadImageHeaders[num].sourceAddress = (48 + (segmentNumber+1)*(40 + 20) + 24)
        else:
            loadImageHeaders[num].sourceAddress = loadImageHeaders[num-1].sourceAddress + loadImageHeaders[num - 1].imageLength
        mediasourceaddress = loadImageHeaders[num].sourceAddress
        loadaddress = loadImageHeaders[num].loadAddress
        filepath = '"'+str(dir_path) +'/fwcode'+ str(num)+'"'

        strData = '\timageindex: {:d}\n\tmediaid: {:d}\n\tpartition: {:d}\n\tmediasourceaddress: {:#x}\n\tloadaddress: {:#x}\n\tfilepath: {}'.format(num, 0, 0, mediasourceaddress,  loadaddress, filepath)
        strData = '\nloadimage:\n{\n' + strData +'\n}\n'
        targetFile.write(strData)

        strData = '\timageindex: {:d}\n\thashalgorithm: csum32'.format(num)
        strData = '\nhashimage:\n{\n' + strData + '\n}\n'
        targetFile.write(strData)
        
    #input CoreControlHeader
    strData = '\tcoreid: 0\n\tstartaddress: {:#x}'.format(entryPoint)
    strData = '\ncorecontrol:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)
        
    targetFile.close()
    return


#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def GetU32(barray, index):

    return barray[index + 0] + 256 * barray[index + 1] + 256 * 256 * barray[index + 2] + 256 * 256 * 256 * barray[index + 3]

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def SetU32(barray, index, value):
    barray[index + 0] = ((value >> 0)  % 256)
    barray[index + 1] = ((value >> 8)  % 256)
    barray[index + 2] = ((value >> 16) % 256)
    barray[index + 3] = ((value >> 24) % 256)

    return barray

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def SetU16(barray, index, value):
    barray[index + 0] = ((value >> 0) % 256)
    barray[index + 1] = ((value >> 8) % 256)

    return barray

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def CheckSumU8(data):
    return sum(data[0:len(data)-1])

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def CheckSumU16(data):
    return 0

#-----------------------------------------------------------------------------
#  return 32bit checksum
#-----------------------------------------------------------------------------
def CheckSumU32(data, startIndex, end1Index):
    sum32=0

    for index in range(startIndex, end1Index, 4):
        sum32 = sum32 + GetU32(data, index)

    return sum32 & 0xFFFFFFFF

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def MakeLoadImageData(startAddress, lastAddress):
    global loadImageHeaders
    global segmentNumber

    loadImageHeaders.append(LoadImageHeader())

    loadImageHeaders[segmentNumber].imageIndex = segmentNumber
    loadImageHeaders[segmentNumber].loadAddress = startAddress
    loadImageHeaders[segmentNumber].imageLength = lastAddress - startAddress

    return 0

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def MakeHashImageData(hashData):
    global hashImageHeaders
    global segmentNumber

    hashImageHeaders.append(HashImageHeader())

    hashImageHeaders[segmentNumber].imageIndex = segmentNumber
    hashImageHeaders[segmentNumber].hashData = hashData

    return 0

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
# def ModifyTimHeader(keyword, value, segNum):
#     fileTimReadHeaderTxt = open("TimHeaderTemp", "r")
#     fileTimWriteHeaderTxt = open("TimHeader", "w")
#     if (isinstance(value, int)):
#        value = hex(value)

#     if keyword == 'loadaddress':
#         keywordNum = -2
#         for line in fileTimReadHeaderTxt:   
#             if keyword in line:
#                 keywordNum += 1
#                 if(keywordNum == segNum):
#                     if str(-1) in line:
#                             print(keyword + str(segNum) +","+str(value))
#                             line = "666" + keyword+": "+ str(value) + "\n"
#             fileTimWriteHeaderTxt.write(line)
#     elif keyword == 'mediasourceaddress' or keyword == 'filepath':
#         keywordNum = -1
#         for line in fileTimReadHeaderTxt:   
#             if keyword in line:
#                 keywordNum += 1
#                 if(keywordNum == segNum):
#                     if str(-1) in line:
#                             print("333" + keyword + str(segNum) +","+str(value))
#                             line = keyword+": "+ str(value) + "\n"
#             fileTimWriteHeaderTxt.write(line)
#     else:
#         for line in fileTimReadHeaderTxt:
#             if keyword in line:
#                 if str(-1) in line:
#                     print(keyword +","+str(value))
#                     line = "  99999  " + keyword + ": "+ str(value) + "\n"
#             fileTimWriteHeaderTxt.write(line)

#     # for line in fileTimReadHeaderTxt:
#     #     if keyword in line:
#     #         if str(-1) in line:
#     #             print(keyword +","+str(value))
#     #             line = "    "+keyword+": "+ str(value) + "\n"
#     #     fileTimWriteHeaderTxt.write(line)
#     fileTimReadHeaderTxt.close()
#     fileTimWriteHeaderTxt.close()
#     shutil.copyfile("TimHeader", "TimHeaderTemp")
#     return

#-----------------------------------------------------------------------------
#  Convert intel hexa formatted file to binary
#-----------------------------------------------------------------------------
def IntelHexToBinary(inFile):
    global segmentNumber
    global entryPoint
    global segLoadAddress

    file = open(inFile, "r")
    text = file.readlines()
    file.close()

    binCode = bytearray()
    binCodeSection = bytearray()

    address32 = 0
    startAddress = -1
    endAddress = -1

    for line in text:
        line = line.rstrip()
        if line[0] != ':':
            print ("Invalid Start code ':' %s" %(line))

        byteCount  = int(line[1:3],16)
        address16  = int(line[3:7],16)
        recordType = int(line[7:9],16)
        checksum   = int(line[-2:],16)

        if recordType == 0:     # Data record
            currAddress = address32 + address16

            if startAddress == -1:
               startAddress = address32 + address16

            for index in range(byteCount):
                strIndex = (index * 2) + 9
                byteData = int(line[strIndex : (strIndex + 2)], 16)
                currAddress = currAddress + 1
                binCodeSection.append(byteData)

            endAddress = currAddress
        elif recordType == 1:   # End Of File record
            if startAddress != -1:
                crc32 = ~CheckSumU32(binCodeSection, 0, endAddress - startAddress) + 1
                # ModifyTimHeader("loadaddress", startAddress)
                MakeLoadImageData(startAddress, endAddress)
                MakeHashImageData(crc32)
                binCode += binCodeSection

                # record every segment bin code for TIM creating
                fwcode = open('fwcode'+ str(segmentNumber), 'wb')
                fwcode.write(binCodeSection)
                fwcode.close()

                binCodeSection = bytearray()
                startAddress = -1

            binCode += binCodeSection
        elif recordType == 4:   # Extended Linear Address Record
            address32 = int(line[9:13],16) * 0x10000

            if startAddress != -1:
                crc32 = ~CheckSumU32(binCodeSection, 0, endAddress - startAddress) + 1
                # ModifyTimHeader("loadaddress", startAddress)
                MakeLoadImageData(startAddress, endAddress)
                MakeHashImageData(crc32)
                binCode += binCodeSection

                # record every segment bin code for TIM creating
                fwcode = open('fwcode'+ str(segmentNumber), 'wb')
                fwcode.write(binCodeSection)

                binCodeSection = bytearray()
                startAddress = -1
                segmentNumber += 1

        elif recordType == 5:   # Start Linear Address Record
            entryPoint = int(line[9:17],16)
            # ModifyTimHeader("startaddress", entryPoint)
        else:
            print("Warning - not supported record type %d" %(recordType))

    return binCode

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Extreact Fw binary and create time header txt tool", file = sys.stderr)
    print ("Usage: ExtractFWAndCreateTimHeaderText.py loader.hex", file = sys.stderr)

    return

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):
    global segmentNumber
    global loadImageHeaders
    global hashImageHeaders
    global entryPoint

    segmentNumber = 0
    loadImageHeaders = []
    hashImageHeaders = []
    dir_path = os.path.dirname(os.path.realpath(__file__))
    # fwInPath = os.path.join(dir_path, "fw.bin")
    # utimImageHeader = bytearray()
    # shutil.copyfile("TimHeaderTemplate", "TimHeaderTemp")

    # Creat the file
    fileFw = open("fw.bin", "wb")

    # <<<<Extract the firmware binary from intel hex file
    fwBin = IntelHexToBinary(argv[0])

    CreatTimHeaderTemplate(0, 'MRVL', 'x32', dir_path, argv[1], argv[2])
    # shutil.copyfile("TimHeaderTemplate", "TimHeader")

    # Workaround for ROM boot failure because of segment more than 1
    # if segmentNumber >= 1 and argv[0].split("/")[-1] != "SBL.hex":
    #     for num in range(1, segmentNumber+1):
    #         loadImageHeaders[0].imageLength += loadImageHeaders[num].imageLength
    #     hashImageHeaders[0].hashData = ~CheckSumU32(fwBin, 0, len(fwBin)) + 1
    #     segmentNumber = 0

    # Calculate source address
    # sourceAddress = 48 + (segmentNumber + 1) * (40 + 20) + 24
    # ModifyTimHeader("mediasourceaddress", sourceAddress)
    # ModifyTimHeader("filepath", '"'+fwInPath+'"', 0)
    # ModifyTimHeader("startaddress", entryPoint, 0)

    fileFw.write(fwBin)
    fileFw.close()
    # os.remove("TimHeaderTemp")

#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])
