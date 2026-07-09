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
def GetU32(barray, index):

    return barray[index+0] + 256*barray[index+1] + 256*256*barray[index+2] + 256*256*256*barray[index+3]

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
    return sum(data[0 : len(data) - 1])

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
def MakeImageHeader(trusted, uniqueId, loadAddr, vsersion, checksum32):
    global segmentNumber

    header = bytearray([0] * 48)

    header[0] = 0x48
    header[1] = 0x4D
    header[2] = 0x49
    header[3] = 0x54

    header = SetU16(header, 4, 0x1)
    header = SetU16(header, 6, 48)

    header = SetU32(header, 8, trusted)
    header = SetU32(header, 12, 0x0)
    header = SetU32(header, 16, 0x0)
    header = SetU32(header, 20, uniqueId)
    header = SetU32(header, 24, loadAddr)
    header = SetU32(header, 36, vsersion)
    header = SetU32(header, 40, (segmentNumber + 1) * 2 + 2)
    header = SetU32(header, 44, checksum32)

    return header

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
def MakeLoadImageHeader(index):
    global loadImageHeaders

    header = bytearray([0]*40)

    header[0] = 0x49
    header[1] = 0x44
    header[2] = 0x4F
    header[3] = 0x4C
    header = SetU16(header, 4, 0x2)
    header = SetU16(header, 6, 40)

    header = SetU32(header, 8, loadImageHeaders[index].imageIndex)
    header = SetU32(header, 12, 0)
    header = SetU32(header, 16, 0)
    header = SetU32(header, 20, loadImageHeaders[index].imageLength)
    header = SetU32(header, 24, loadImageHeaders[index].sourceAddress)
    header = SetU32(header, 28, 0)
    header = SetU32(header, 32, loadImageHeaders[index].loadAddress)
    header = SetU32(header, 36, 0)
    # print("Idx|{} length|{:X} sAddr|{:X} lAddr|{:X}".format(loadImageHeaders[index].imageIndex, loadImageHeaders[index].imageLength, loadImageHeaders[index].sourceAddress, loadImageHeaders[index].loadAddress))

    return header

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
def MakeHashImageHeader(index):
    global loadImageHeaders

    header = bytearray([0]*20)

    header[0] = 0x49
    header[1] = 0x48
    header[2] = 0x53
    header[3] = 0x48
    header = SetU16(header, 4, 0x3)
    header = SetU16(header, 6, 20)

    header = SetU32(header, 8, index)
    header = SetU32(header, 12, 4)
    header = SetU32(header, 16, hashImageHeaders[index].hashData)

    return header

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def MakeCoreCtrlHeader(core, entry):
    global loadImageHeaders

    header = bytearray([0]*24)

    header[0] = 0x52
    header[1] = 0x54
    header[2] = 0x43
    header[3] = 0x43
    header = SetU16(header, 4, 0xC)
    header = SetU16(header, 6, 24)

    header = SetU32(header, 8, core)
    header = SetU32(header, 12, 0)
    header = SetU32(header, 16, entry)
    header = SetU32(header, 20, 0)

    return header

#-----------------------------------------------------------------------------
#  Convert intel hexa formatted file to binary
#-----------------------------------------------------------------------------
def IntelHexToBinary(inFile):
    global segmentNumber
    global entryPoint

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
                MakeLoadImageData(startAddress, endAddress)
                MakeHashImageData(crc32)
                binCode += binCodeSection
                binCodeSection = bytearray()
                startAddress = -1

            binCode += binCodeSection
        elif recordType == 4:   # Extended Linear Address Record
            address32 = int(line[9:13],16) * 0x10000

            if startAddress != -1:
                crc32 = ~CheckSumU32(binCodeSection, 0, endAddress - startAddress) + 1
                MakeLoadImageData(startAddress, endAddress)
                MakeHashImageData(crc32)
                binCode += binCodeSection
                binCodeSection = bytearray()
                startAddress = -1
                segmentNumber += 1

        elif recordType == 5:   # Start Linear Address Record
            entryPoint = int(line[9:17],16)
        else:
            print("Warning - not supported record type %d" %(recordType))

    return binCode

def GetLoaderVersion(loader, fwType, drvCapa):
    fwVerFile = os.getcwd() + "/FirmwareVersion.h"
    # for PS1 4TB_8TB case, align version to PS2 4TB
    if drvCapa == '4TB_8TB':
        drvCapa = '4TB'

    with open(fwVerFile, "r") as src:
        for line in src.readlines():
            item = line.split()
            cnt = len(item)
            if fwType == "FW_NORMAL": # for normal build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_" + loader + "_VER_" + drvCapa:
                    return int(item[-1][2:], 16)
            elif fwType == "FW_AGING": # for aging build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_" + loader + "_VER_AG_" + drvCapa:
                    return int(item[-1][2:], 16)
            elif fwType == "FW_MAF": # for manufacture build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_" + loader + "_VER_MF_" + drvCapa:
                    return int(item[-1][2:], 16)
                    

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell UTIM loader file generation tool", file = sys.stderr)
    print ("Usage: utimtool loader.hex loader.dfw", file = sys.stderr)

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

    utimImageHeader = bytearray()

    # Creat the file
    file = open(argv[0], "wb")

    # <<<<Extract the firmware binary from intel hex file
    fwBin = IntelHexToBinary(argv[1])

    # Workaround for ROM boot failure because of segment more than 1
    # if segmentNumber >= 1 and argv[0] != "Bin/SBL.dfw":
    #     for num in range(1, segmentNumber+1):
    #         loadImageHeaders[0].imageLength += loadImageHeaders[num].imageLength
    #     hashImageHeaders[0].hashData = ~CheckSumU32(fwBin, 0, len(fwBin)) + 1
    #     segmentNumber = 0

    # Calculate source address
    sourceAddress = 48 + (segmentNumber + 1) * (40 + 20) + 24
    for i in range(0, segmentNumber + 1):
        loadImageHeaders[i].sourceAddress = sourceAddress
    #    print(f'loadImageHeader[{i}].sourceAddress = {sourceAddress}')
        sourceAddress += loadImageHeaders[i].imageLength

    # ----Create the block header
    # if argv[0] == "Bin/SBL.dfw":
    if argv[0] == os.environ["_BIN_BASE_"] + "/SBL.dfw":
        LoaderVer = GetLoaderVersion("SBL", argv[2], argv[3])
        imageHeader = MakeImageHeader(0, 0x53424C44, 0, LoaderVer, 0)
    else:
        LoaderVer = GetLoaderVersion("ICE", argv[2], argv[3])
        imageHeader = MakeImageHeader(0, 0x4D52564C, 0, LoaderVer, 0)
    utimImageHeader += imageHeader

    # ----Create load image header
    for i in range(0, segmentNumber + 1):
        loaderHeader = MakeLoadImageHeader(i)
        hashHeader = MakeHashImageHeader(i)
        utimImageHeader += loaderHeader
        utimImageHeader += hashHeader

    # ----Create the core control header
    coreCtrlHeader = MakeCoreCtrlHeader(0, entryPoint)
    utimImageHeader += coreCtrlHeader

    # ++++Update the TIM size in image header
    SetU32(utimImageHeader, 12, len(utimImageHeader))
    SetU32(utimImageHeader, 16, len(utimImageHeader))

    # ++++Calculate CRC32 of the TIM header
    crc32 = ~CheckSumU32(utimImageHeader, 0, len(utimImageHeader)) + 1
    # ++++Update the checksum in image header
    SetU32(utimImageHeader, 44, crc32)

    # Write the data to file
    file.write(utimImageHeader)
    file.write(fwBin)

    # Close file
    file.close()

#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])
