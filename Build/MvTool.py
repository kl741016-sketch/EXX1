#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch, time, re, uuid, subprocess, binascii, struct, shutil
import binascii

"""Tool to generate the binary image file for the .axf file(s)"""

__copyright__   = "Copyright 2016, Marvell International Ltd. and its affiliates."

crc32table = [ \
    0x00000000, 0xF26B8303, 0xE13B70F7, 0x1350F3F4, \
    0xC79A971F, 0x35F1141C, 0x26A1E7E8, 0xD4CA64EB, \
    0x8AD958CF, 0x78B2DBCC, 0x6BE22838, 0x9989AB3B, \
    0x4D43CFD0, 0xBF284CD3, 0xAC78BF27, 0x5E133C24, \
    0x105EC76F, 0xE235446C, 0xF165B798, 0x030E349B, \
    0xD7C45070, 0x25AFD373, 0x36FF2087, 0xC494A384, \
    0x9A879FA0, 0x68EC1CA3, 0x7BBCEF57, 0x89D76C54, \
    0x5D1D08BF, 0xAF768BBC, 0xBC267848, 0x4E4DFB4B, \
    0x20BD8EDE, 0xD2D60DDD, 0xC186FE29, 0x33ED7D2A, \
    0xE72719C1, 0x154C9AC2, 0x061C6936, 0xF477EA35, \
    0xAA64D611, 0x580F5512, 0x4B5FA6E6, 0xB93425E5, \
    0x6DFE410E, 0x9F95C20D, 0x8CC531F9, 0x7EAEB2FA, \
    0x30E349B1, 0xC288CAB2, 0xD1D83946, 0x23B3BA45, \
    0xF779DEAE, 0x05125DAD, 0x1642AE59, 0xE4292D5A, \
    0xBA3A117E, 0x4851927D, 0x5B016189, 0xA96AE28A, \
    0x7DA08661, 0x8FCB0562, 0x9C9BF696, 0x6EF07595, \
    0x417B1DBC, 0xB3109EBF, 0xA0406D4B, 0x522BEE48, \
    0x86E18AA3, 0x748A09A0, 0x67DAFA54, 0x95B17957, \
    0xCBA24573, 0x39C9C670, 0x2A993584, 0xD8F2B687, \
    0x0C38D26C, 0xFE53516F, 0xED03A29B, 0x1F682198, \
    0x5125DAD3, 0xA34E59D0, 0xB01EAA24, 0x42752927, \
    0x96BF4DCC, 0x64D4CECF, 0x77843D3B, 0x85EFBE38, \
    0xDBFC821C, 0x2997011F, 0x3AC7F2EB, 0xC8AC71E8, \
    0x1C661503, 0xEE0D9600, 0xFD5D65F4, 0x0F36E6F7, \
    0x61C69362, 0x93AD1061, 0x80FDE395, 0x72966096, \
    0xA65C047D, 0x5437877E, 0x4767748A, 0xB50CF789, \
    0xEB1FCBAD, 0x197448AE, 0x0A24BB5A, 0xF84F3859, \
    0x2C855CB2, 0xDEEEDFB1, 0xCDBE2C45, 0x3FD5AF46, \
    0x7198540D, 0x83F3D70E, 0x90A324FA, 0x62C8A7F9, \
    0xB602C312, 0x44694011, 0x5739B3E5, 0xA55230E6, \
    0xFB410CC2, 0x092A8FC1, 0x1A7A7C35, 0xE811FF36, \
    0x3CDB9BDD, 0xCEB018DE, 0xDDE0EB2A, 0x2F8B6829, \
    0x82F63B78, 0x709DB87B, 0x63CD4B8F, 0x91A6C88C, \
    0x456CAC67, 0xB7072F64, 0xA457DC90, 0x563C5F93, \
    0x082F63B7, 0xFA44E0B4, 0xE9141340, 0x1B7F9043, \
    0xCFB5F4A8, 0x3DDE77AB, 0x2E8E845F, 0xDCE5075C, \
    0x92A8FC17, 0x60C37F14, 0x73938CE0, 0x81F80FE3, \
    0x55326B08, 0xA759E80B, 0xB4091BFF, 0x466298FC, \
    0x1871A4D8, 0xEA1A27DB, 0xF94AD42F, 0x0B21572C, \
    0xDFEB33C7, 0x2D80B0C4, 0x3ED04330, 0xCCBBC033, \
    0xA24BB5A6, 0x502036A5, 0x4370C551, 0xB11B4652, \
    0x65D122B9, 0x97BAA1BA, 0x84EA524E, 0x7681D14D, \
    0x2892ED69, 0xDAF96E6A, 0xC9A99D9E, 0x3BC21E9D, \
    0xEF087A76, 0x1D63F975, 0x0E330A81, 0xFC588982, \
    0xB21572C9, 0x407EF1CA, 0x532E023E, 0xA145813D, \
    0x758FE5D6, 0x87E466D5, 0x94B49521, 0x66DF1622, \
    0x38CC2A06, 0xCAA7A905, 0xD9F75AF1, 0x2B9CD9F2, \
    0xFF56BD19, 0x0D3D3E1A, 0x1E6DCDEE, 0xEC064EED, \
    0xC38D26C4, 0x31E6A5C7, 0x22B65633, 0xD0DDD530, \
    0x0417B1DB, 0xF67C32D8, 0xE52CC12C, 0x1747422F, \
    0x49547E0B, 0xBB3FFD08, 0xA86F0EFC, 0x5A048DFF, \
    0x8ECEE914, 0x7CA56A17, 0x6FF599E3, 0x9D9E1AE0, \
    0xD3D3E1AB, 0x21B862A8, 0x32E8915C, 0xC083125F, \
    0x144976B4, 0xE622F5B7, 0xF5720643, 0x07198540, \
    0x590AB964, 0xAB613A67, 0xB831C993, 0x4A5A4A90, \
    0x9E902E7B, 0x6CFBAD78, 0x7FAB5E8C, 0x8DC0DD8F, \
    0xE330A81A, 0x115B2B19, 0x020BD8ED, 0xF0605BEE, \
    0x24AA3F05, 0xD6C1BC06, 0xC5914FF2, 0x37FACCF1, \
    0x69E9F0D5, 0x9B8273D6, 0x88D28022, 0x7AB90321, \
    0xAE7367CA, 0x5C18E4C9, 0x4F48173D, 0xBD23943E, \
    0xF36E6F75, 0x0105EC76, 0x12551F82, 0xE03E9C81, \
    0x34F4F86A, 0xC69F7B69, 0xD5CF889D, 0x27A40B9E, \
    0x79B737BA, 0x8BDCB4B9, 0x988C474D, 0x6AE7C44E, \
    0xBE2DA0A5, 0x4C4623A6, 0x5F16D052, 0xAD7D5351]

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
class segmentHeader(object):
    __slots__ = ("segmentNum", "flags", "chksum", "crc", "binCode", "sourceOffset", "destinationAddr", "segmentSize", "readOnlySize")


#-----------------------------------------------------------------------------
#  Offset  Description
#-----------------------------------------------------------------------------
#  0       dentifier.    5Ah
#  1       CPU select  0: Download target is CPU0
#                      1: Download target is CPU1
#                      2: Download target is CPU2
#                      3: Download target is CPU3
#  2       Firmware Image Type 0: obsolete firmware image type
#                              1: Loader image
#                              2: Main firmware image
#  3       Reserved.
#  7:4     Block Size Source Block size in bytes to be downloaded.
#          Byte 4 is the LSB; byte 7 is the MSB.
#
#  11:8    Packet Size The source block can be broken into smaller packets, each of
#          which has one checksum byte at the end. The packet size number
#          does not include the checksum byte. If the block size is not a
#          multiple of (PacketSize+1), the last portion of the block (after all
#          packets are transferred) does not have checksum.
#  15:12   Source Address The Source Address is the Flash address of the source block. Byte
#          12 is the LSB; byte 15 is the MSB. The address should be within
#          the Flash address space. The whole block must fit in the Flash
#          space from this address.
#  19:16   Destination Address The Destination Address is the download destination address of
#          the code. Byte 16 is the LSB; byte 19 is the MSB. The Destination
#          Address can be a CPU0/CPU1 ATCM or an SPM address.
#  23:20   Execution Address After the block is downloaded and no error is detected, the ROM
#          passes control to this address. Byte 20 is the LSB; byte 23 is the MSB.
#          The Execution Address can be a CPU0/CPU1 ATCM or an SPM address.
#  27:24   Reserved.
#  29:28   Reserved.
#  30      Platform ID
#  31      Header Checksum Header Checksum (code size+31):32 Code to be downloaded
#-----------------------------------------------------------------------------
def MakeDownHeader(cpuId, imageType, containsFwInfoData, srcSize, srcAddress, destAddress=0, execAddress=0, platformID=0):
    platformId_int = int(platformID)
    #print ("Make UART header, cpuId=%d srcSze=%d platformID=%d" %(cpuId, srcSize, platformId_int))

    header = bytearray([0]*32)    # signature
    header[0] = 0x5A
    header[1] = cpuId
    header[2] = imageType
    header[3] = containsFwInfoData
    header = SetU32(header, 4, srcSize)
    header = SetU32(header, 8, srcSize - 1)
    header = SetU32(header,12, srcAddress)
    header = SetU32(header,16, destAddress)
    header = SetU32(header,20, execAddress)
    header[30] = platformId_int
    header[31] = sum(header[0:31]) % 256

    return header

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def MakeSegmentHeader(index):
    global segments

    header = bytearray([0]*20)

    header[0] = segments[index].segmentNum
    header[1] = segments[index].flags
    header[2] = segments[index].chksum % 256
    header[3] = segments[index].crc
    header = SetU32(header,  4, segments[index].sourceOffset)
    header = SetU32(header,  8, segments[index].destinationAddr)
    header = SetU32(header, 12, segments[index].segmentSize)
    header = SetU32(header, 16, segments[index].readOnlySize)

    return header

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
    sum32 = 0

    for index in range(startIndex, end1Index, 4):
        sum32 = sum32 + GetU32(data, index)

    return sum32 & 0xFFFFFFFF

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def FileSize(file):
    return os.path.getsize(file)

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def MakeSegmentData(startAddress, lastAddress, checksum, binCode, sharedArchitecture, listSegmentReadOnlySize, socRev):
    global segments
    global segmentNumber
    global sourceOffset
    global cpuNumber

    print("MakeSegmentData: (s:%08X l:%08X c:%2X)" %(startAddress, lastAddress, checksum))

    codeSize = (lastAddress - startAddress)

    segments.append(segmentHeader())
    segments[segmentNumber].segmentNum = segmentNumber
    segments[segmentNumber].flags = 1   # 1: CRC Verification  0: Checksum Verification
    segments[segmentNumber].chksum = checksum
    segments[segmentNumber].crc = GetCrc(binCode, codeSize)
    segments[segmentNumber].sourceOffset = sourceOffset
    segments[segmentNumber].destinationAddr = startAddress
    segments[segmentNumber].binCode = binCode
    # For native TCM addressing of cluster 0
    if (((startAddress >= 0x00000000) and (startAddress <= 0x00040000)) or ((startAddress >= 0x00800000) and (startAddress <= 0x00840000))) and (sharedArchitecture == False):
        if cpuNumber == 0:        # for Cluster-0 Core-0
            segments[segmentNumber].destinationAddr = startAddress
        elif cpuNumber == 1:      # for Cluster-0 Core-1
            segments[segmentNumber].destinationAddr = startAddress + 0x0A000000
        elif cpuNumber == 2:      # for Cluster-0 Core-2
            segments[segmentNumber].destinationAddr = startAddress + 0x0C000000
        elif cpuNumber == 3:      # for Cluster-0 Core-3
            segments[segmentNumber].destinationAddr = startAddress + 0x0E000000

    # For native TCM addressing of cluster 1
    if (((startAddress >= 0x00000000) and (startAddress <= 0x00040000)) or ((startAddress >= 0x00800000) and (startAddress <= 0x00820000))) and (sharedArchitecture == False):
        if cpuNumber == 4:        # for Cluster-1 Core-0
            segments[segmentNumber].destinationAddr = startAddress + 0x09000000
        elif cpuNumber == 5:      # for Cluster-1 Core-1
            segments[segmentNumber].destinationAddr = startAddress + 0x0B000000
        elif cpuNumber == 6:      # for Cluster-1 Core-2
            segments[segmentNumber].destinationAddr = startAddress + 0x0D000000
        elif cpuNumber == 7:      # for Cluster-1 Core-3
            segments[segmentNumber].destinationAddr = startAddress + 0x0F000000

    # For native ITCM addressing of M7
    if ((startAddress >= 0x00000000) and (startAddress <= 0x00008000)) and (sharedArchitecture == False):
        if cpuNumber == 8:      # for M7 Core-0 ITCM
            segments[segmentNumber].destinationAddr = startAddress + 0x13020000
        elif cpuNumber == 9:      # for M7 Core-1 ITCM
            segments[segmentNumber].destinationAddr = startAddress + 0x13040000

    # For native DTCM addressing of M7
    if ((startAddress >= 0x20000000) and (startAddress <= 0x20004000)) and (sharedArchitecture == False):
        if cpuNumber == 8:        # for M7 Core-0 DTCM
            segments[segmentNumber].destinationAddr = startAddress -0x20000000 + 0x13030000
        elif cpuNumber == 9:      # for M7 Core-1 DTCM
            segments[segmentNumber].destinationAddr = startAddress -0x20000000 + 0x13050000

    # For native IDS addressing of M7
    if (socRev == 'A1'):
        if ((startAddress >= 0xDB000000) and (startAddress < 0xDB400000)) and (sharedArchitecture == False):
            if cpuNumber == 8:        # for M7 Core-0 IDS
                segments[segmentNumber].destinationAddr = startAddress - 0xDB000000 + 0x1B000000
            elif cpuNumber == 9:      # for M7 Core-1 IDS
                segments[segmentNumber].destinationAddr = startAddress - 0xDB000000 + 0x1B000000
    else:
        # print("SOC REV|{} IDS 4.5MB".format(socRev))
        if ((startAddress >= 0xDB000000) and (startAddress < 0xDB480000)) and (sharedArchitecture == False):
            if cpuNumber == 8:        # for M7 Core-0 IDS
                segments[segmentNumber].destinationAddr = startAddress - 0xDB000000 + 0x1B000000
            elif cpuNumber == 9:      # for M7 Core-1 IDS
                segments[segmentNumber].destinationAddr = startAddress - 0xDB000000 + 0x1B000000


    # For native DDR addressing of M7
    if ((startAddress >= 0x60000000) and (startAddress < 0xA0000000)) and (sharedArchitecture == False):
        if cpuNumber == 8:        # for M7 Core-0 DDR
            segments[segmentNumber].destinationAddr = startAddress - 0x40000000
        elif cpuNumber == 9:      # for M7 Core-1 DDR
            segments[segmentNumber].destinationAddr = startAddress - 0x40000000

    segments[segmentNumber].segmentSize = codeSize
    segments[segmentNumber].readOnlySize = listSegmentReadOnlySize[segmentNumber][1]

    print("(d:%08X s:%2X c:%2X size:%X)" %(segments[segmentNumber].destinationAddr, segmentNumber, cpuNumber, codeSize))

    segmentNumber += 1
    sourceOffset += codeSize

    return 0

#-----------------------------------------------------------------------------
# calculate CRC which is same as CalculateCrc() in Mathematics.c
#-----------------------------------------------------------------------------
def GetCrc(data, codeSize):

    crc = 0
    add = 1     # to prevent all zero data to return a checksum of zero

    for i in range(0, codeSize):
        if data[i] != 0:
            add = 0

        crc = mCrc8(crc, data[i])

    return (crc + add)

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def mCrc8(inCrc, inData):

    data = inCrc^inData

    for i in range(0, 8):
        if ((data & 0x80) != 0):
            data = (data << 1) & 0xFF
            data ^= 0x07
        else:
            data = (data << 1) & 0xFF

    return data

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def AlignFileSize(inFile, outFile, align=512, padData=0):

    file = open(inFile, "rb")
    data = bytearray(file.read())
    file.close()

    file = open(outFile, "wb")
    file.write(data)

    padSize = (align - len(data)%align)%align

    file.write(chr(padData)*padSize)

    file.close()

    return 0

#-----------------------------------------------------------------------------
#  Extract raw binary data from intel hexa formatted file
#-----------------------------------------------------------------------------
#  Offset  Description
#-----------------------------------------------------------------------------
#  0       dentifier.    6Bh
#  1       version of FW_INFO_DATA.
#  2:3     FW_INFO_DATA size.
#  4:7     time stamp.
#  8:15    firmware revision.
#          major version[0:2] | minor version[3:4] | platfor[5] | version quallifier[6] | (release sub version[7])
#  16:23   SVN revision.
#  24:27   number of parameters.
#  28:(28 + 8*(number of parameters))
#          parameters.
# [last]   checksum of FW_NFO_DATA
#-----------------------------------------------------------------------------
def ExtractFwInfoBinaryFromIntelHex(inFile, timeStamp, listFwInfoDataAddress):
    file = open(inFile, "r")
    text = file.readlines()
    file.close()

    binCode = bytearray()
    lineNumber = 0
    listFwInfoDataAddressCalculated = 0;

    for line in text:
        if line[0] != ':':
            print ("Invalid Start code ':' %s" %(line))
            sys.exit(1)

        byteCount  = int(line[1:3],16)
        recordType = int(line[7:9],16)

        if recordType == 0:     # Data record
            for index in range(byteCount):
                strIndex = (index * 2) + 9
                byteData = int(line[strIndex : (strIndex + 2)],16)
                binCode.append(byteData)
        elif recordType == 4:   # Extended Linear Address Record
            if listFwInfoDataAddressCalculated == 0:
                listFwInfoDataAddress[0] = int(line[9:13], 16) + int(text[lineNumber + 1][3:7], 16)
                listFwInfoDataAddressCalculated = 1;

        lineNumber += 1

    # assign time stamp
    lenBinCode = len(binCode)
    binCode[0] = (timeStamp >> 0) % 256
    binCode[1] = (timeStamp >> 8) % 256
    binCode[2] = (timeStamp >> 16) % 256
    binCode[3] = (timeStamp >> 24) % 256
    # assign checksum
    binCode[-1] = sum(binCode[0:(lenBinCode - 1)]) % 256

    return binCode

#-----------------------------------------------------------------------------
#  get ceiling number by mod
#-----------------------------------------------------------------------------
def GetCeilingNumberByMod(inNumber, mod):
    outNumber = inNumber
    if (inNumber % mod) != 0:
        outNumber = (int(inNumber / mod) + 1) * mod

    return int(outNumber)

#-----------------------------------------------------------------------------
# Update the checksum for segments
#-----------------------------------------------------------------------------
def UpdateSegmentCheckSum(segment):
    segment.chksum = CalculateCheckSum(segment.binCode)

    segment.crc = GetCrc(segment.binCode, segment.segmentSize)

#-----------------------------------------------------------------------------
# Update the checksum for the loader
#-----------------------------------------------------------------------------
def CalculateCheckSum(binCode):

    sumData = sum(binCode)
    return sumData % 256

#-----------------------------------------------------------------------------
# Add a timestamp to the Firmware Info Data in the binary-data
#-----------------------------------------------------------------------------
def SetFirmwareInformationTimestamp(binCode, timeStamp, offset):
    #timeStamp = int(time.time())

    binCode[offset + 12: offset + 16] = struct.pack("<I", timeStamp)

    size = struct.unpack("<H", binCode[offset + 10 : offset + 12])[0]
    checksum = CalculateCheckSum(binCode[offset:offset + size - 1])

    binCode[offset + size - 1] = checksum

def AddTimestampToFirmwareInformationSegment(inFwInfoData, timeStamp, offset):

    SetFirmwareInformationTimestamp(inFwInfoData, timeStamp, offset)

#-----------------------------------------------------------------------------
# Add Mac Address to the Firmware Info Data in the binary-data
#-----------------------------------------------------------------------------
def SetFirmwareInformationMacAddress(binCode, offset, file):
    mac=uuid.UUID(int = uuid.getnode()).hex[-12:]

    print ("mac address is ':' %s" %(mac))
    file.write(mac)
    binCode[offset + 36: offset + 42] = binascii.a2b_hex(mac[0:12].encode("GBK"))

    print ("mac address is ':' %s" %(binCode[offset + 32: offset + 44]))
    size = struct.unpack("<H", binCode[offset + 10 : offset + 12])[0]
    print ("size is ':' %d" %(size))
    print ("offset is ':' %d" %(offset))
    checksum = CalculateCheckSum(binCode[offset:offset + size - 1])
    print ("checksum is ':' %d" %(checksum))

    binCode[offset + size - 1] = checksum

def AddMacAddressToFirmwareInformationSegment(inFwInfoData, offset, file):

    SetFirmwareInformationMacAddress(inFwInfoData, offset, file)

#-----------------------------------------------------------------------------
# Add Git revision to the Firmware Info Data in the binary-data
#-----------------------------------------------------------------------------
def SetFirmwareInformationGitRevision(binCode, offset, file):
    gitdir = "./"
    commit_id = subprocess.check_output(['git', '-C', gitdir, 'rev-parse', 'HEAD']).decode()[0:7]   #Only 7 chars!
    file.write(commit_id)
    print ("git revision is ':' %s" %(commit_id))
    commit_id_ext = commit_id + '0'
    print ("git revision is ':' %s" %(commit_id_ext))
    binCode[offset + 30: offset + 34] = binascii.a2b_hex(commit_id_ext[0:8].encode("GBK"))

    size = struct.unpack("<H", binCode[offset + 10 : offset + 12])[0]
    checksum = CalculateCheckSum(binCode[offset:offset + size - 1])

    binCode[offset + size - 1] = checksum

def AddGitRevisionToFirmwareInformationSegment(inFwInfoData, offset, file):

    SetFirmwareInformationGitRevision(inFwInfoData, offset, file)

#-----------------------------------------------------------------------------
#  Convert intel hexa formatted file to
#-----------------------------------------------------------------------------
def ConvertIntelHexToBinary(inFile, imageType, throwAwayAddress, fwInfoDataAddress, sharedArchitecture, listSegmentReadOnlySize, socRev):
    file = open(inFile, "r")
    text = file.readlines()
    file.close()

    binCode = bytearray()
    binCodeSection = bytearray()

    address32 = 0
    lastAddress = -1
    startAddress = -1
    sum = 0
    global segmentNumber

    for line in text:
        line = line.rstrip()
        if line[0] != ':':
            print ("Invalid Start code ':' %s" %(line))

        byteCount  = int(line[1:3],16)
        address16  = int(line[3:7],16)
        recordType = int(line[7:9],16)
        checksum   = int(line[-2:],16)

        if recordType == 0:     # Data record
            currAddress = address16 + address32

            if startAddress == -1:
                startAddress = currAddress

            if (lastAddress != -1) and (currAddress != lastAddress):    # new code block, noncontinuous
                # FW_INFO_DATA also should be removed
                if (startAddress != throwAwayAddress) and (startAddress != fwInfoDataAddress):
                    MakeSegmentData(startAddress, lastAddress, sum, binCodeSection, sharedArchitecture, listSegmentReadOnlySize, socRev)
                    binCode += binCodeSection
                else:
                    print("NOT MakeSegmentData: (s:%08X l:%08X)" %(startAddress, lastAddress))

                startAddress = currAddress
                sum = 0
                binCodeSection = bytearray()

            for index in range(byteCount):
                strIndex = (index * 2) + 9
                byteData = int(line[strIndex : (strIndex + 2)],16)
                currAddress = currAddress + 1
                sum += byteData
                binCodeSection.append(byteData)

            lastAddress = currAddress

        elif recordType == 1:   # End Of File record
            # FW_INFO_DATA also should be removed
            if (startAddress != throwAwayAddress) and (startAddress != fwInfoDataAddress):  # NOT loader
                MakeSegmentData(startAddress, lastAddress, sum, binCodeSection, sharedArchitecture, listSegmentReadOnlySize, socRev)
                binCode += binCodeSection
            else:
                print("NOT MakeSegmentData: (s:%08X l:%08X)" %(startAddress, lastAddress))
            break
        elif recordType == 4:   # Extended Linear Address Record
            address32 = int(line[9:13],16) * 0x10000
        elif recordType == 5:   # Start Linear Address Record
            address32 = int(line[9:17],16)
        else:
            print("Warning - not supported record type %d" %(recordType))

    return binCode

#-----------------------------------------------------------------------------
#  get readonly size for each segment
#-----------------------------------------------------------------------------
def GetSegmentReadOnlySize(inFile, listSegmentReadOnlySize, throwAwayAddress, fwInfoDataAddress):
    #get .lst file name
    inFile = inFile.replace('.hex', '.lst')
    file = open(inFile, "r")
    text = file.readlines()
    file.close()

    calculateReadOnlySize = False
    numberFirstNonReadOnlyAddress = 0
    listAddressSize = []

    for line in text:
        # segment begin: "Load Region ROM_LOAD (Base: 0x00000000, Size: 0x000116dc, Max: 0x00018000, ABSOLUTE)"
        if "Load Region" in line:
            stringBaseAddress = re.match(r".*Base: 0x(\w+), Size: (\w+), Max.*", line)
            if "__AT_" not in line:
                if calculateReadOnlySize == True:
                    # if 2 segments are continued
                    if int(stringBaseAddress.group(1), 16) == GetCeilingNumberByMod(numberFirstNonReadOnlyAddress, 4):
                        continue
                    else:
                        listAddressSize.append([numberBaseAddress, numberFirstNonReadOnlyAddress - numberBaseAddress])
                        calculateReadOnlySize = False
                numberBaseAddress = int(stringBaseAddress.group(1), 16)
                numberFirstNonReadOnlyAddress = numberBaseAddress
                #ignore throwAwayAddress, fwInfoDataAddress and no-size segments
                if numberBaseAddress == throwAwayAddress or numberBaseAddress == fwInfoDataAddress or int(stringBaseAddress.group(2), 16) == 0:
                    calculateReadOnlySize = False
                else:
                    calculateReadOnlySize = True
            elif "__AT_" in line and int(stringBaseAddress.group(2), 16)!=0:
                if calculateReadOnlySize == True:
                    # if 2 segments are continued
                    if int(stringBaseAddress.group(1), 16) == GetCeilingNumberByMod(numberFirstNonReadOnlyAddress, 4):
                        continue
                    else:
                        listAddressSize.append([numberBaseAddress, numberFirstNonReadOnlyAddress - numberBaseAddress])
                        calculateReadOnlySize = False
                numberBaseAddress = int(stringBaseAddress.group(1), 16)
                #print ("%X" %(numberBaseAddress))
                numberFirstNonReadOnlyAddress = numberBaseAddress
                #ignore throwAwayAddress, fwInfoDataAddress and no-size segments
                if numberBaseAddress == throwAwayAddress or numberBaseAddress == fwInfoDataAddress or int(stringBaseAddress.group(2), 16) == 0:
                    calculateReadOnlySize = False
                else:
                    calculateReadOnlySize = True
        else:
            # valid line "0x00000000   0x0000003c   Code   RO         1054    code_vector0        Cpu0Boot.o"
            listLine = line.split()
            if calculateReadOnlySize == True and len(listLine) > 3:
                # first non-RO address
                if "RW" == listLine[3] or "ZI" == listLine[3]:
                    numberFirstNonReadOnlyAddress = int(listLine[0], 16)
                    listAddressSize.append([numberBaseAddress, numberFirstNonReadOnlyAddress - numberBaseAddress])
                    calculateReadOnlySize = False
                elif "RO" == listLine[3] and "0x" in listLine[0]:
                    numberFirstNonReadOnlyAddress = int(listLine[0], 16) + int(listLine[1], 16)
            #end of all segments
            elif "===============================" in line and calculateReadOnlySize == True:
                listAddressSize.append([numberBaseAddress, numberFirstNonReadOnlyAddress - numberBaseAddress])
                calculateReadOnlySize = False

    #sorted by base address
    listAddressSize = sorted(listAddressSize)
    listSegmentReadOnlySize.extend(listAddressSize)

    return

#-----------------------------------------------------------------------------
# Calculate CRC32
#-----------------------------------------------------------------------------
def computeCRC32(crc, buffer):
    global crcIdx
    global crc32table
    buffer = struct.unpack("%dB" % len(buffer), buffer)

    for data in buffer:
        crc = (crc >> 8) ^ crc32table[(crc ^ data) & 0xFF];

    return crc

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def MakeDownFile(inFile1, inFile2, inFile3, inFile4, inFile5, inFile6, inFile7, inFile8, inFile9, inFile10, inFileFwInfoData, platformId, outFile, soc, socRev, sharedArchitecture, cpuId = 0, imageType = 0, srcAddress = 0x20, execAddress = 0, throwAwayAddress = -1, align = 512, padData = 0):
    global segments
    global segmentNumber
    global sourceOffset
    global cpuNumber

    # initialize
    segments = []
    segmentNumber = 0
    sourceOffset = 0
    cpuNumber = 0
    listFwInfoDataAddress = [0xFFFFFFFF]
    timeStamp = int(time.time())
    containsFwInfoData = 0
    listSegmentReadOnlySize = [] #list of readonly size for each segment

    #
    # source file read and convert binary format
    #

    # inFileFwInfoData: FW_INFO_DATA, put right after BHR
    if os.path.isfile(inFileFwInfoData) == False:
        validFwInfoData = 0
        print ("FW_INFO_DATA not exists!", file = sys.stderr)
        sys.exit(1)
    elif fnmatch.fnmatch(inFileFwInfoData, '*FW_INFO_DATA'):
        inFwInfoData = ExtractFwInfoBinaryFromIntelHex(inFileFwInfoData, timeStamp, listFwInfoDataAddress)
        validFwInfoData = 1
        containsFwInfoData = 1
    elif inFileFwInfoData == "null":
        validFwInfoData = 0
        print ("Invaild file name!", file = sys.stderr)
        sys.exit(1)
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File1
    if os.path.isfile(inFile1) == False:
        validFw1 = 0
    elif fnmatch.fnmatch(inFile1, '*.hex'):
        GetSegmentReadOnlySize(inFile1, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 0
        inFw1 = ConvertIntelHexToBinary(inFile1, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw1 = 1
    elif (inFile1 == "null"):
        validFw1 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File2
    if os.path.isfile(inFile2) == False:
        validFw2 = 0
    elif fnmatch.fnmatch(inFile2, '*.hex'):
        GetSegmentReadOnlySize(inFile2, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 1
        inFw2 = ConvertIntelHexToBinary(inFile2, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw2 = 1
    elif inFile2 == "null":
        validFw2 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File3
    if os.path.isfile(inFile3) == False:
        validFw3 = 0
    elif fnmatch.fnmatch(inFile3, '*.hex'):
        GetSegmentReadOnlySize(inFile3, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 2
        inFw3 = ConvertIntelHexToBinary(inFile3, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw3 = 1
    elif inFile3 == "null":
        validFw3 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File4
    if os.path.isfile(inFile4) == False:
        validFw4 = 0
    elif fnmatch.fnmatch(inFile4, '*.hex'):
        GetSegmentReadOnlySize(inFile4, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 3
        inFw4 = ConvertIntelHexToBinary(inFile4, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw4 = 1
    elif inFile4 == "null":
        validFw4 = 0
    else:
        print ("File 4 Invaild file type!")
        sys.exit(1)

    # File5
    if os.path.isfile(inFile5) == False:
        validFw5 = 0
    elif fnmatch.fnmatch(inFile5, '*.hex'):
        GetSegmentReadOnlySize(inFile5, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 4
        inFw5 = ConvertIntelHexToBinary(inFile5, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw5 = 1
    elif inFile5 == "null":
        validFw5 = 0
    else:
        print ("File 5 Invaild file type!")
        sys.exit(1)

    # File6
    if os.path.isfile(inFile6) == False:
        validFw6 = 0
    elif fnmatch.fnmatch(inFile6, '*.hex'):
        GetSegmentReadOnlySize(inFile6, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 5
        inFw6 = ConvertIntelHexToBinary(inFile6, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw6 = 1
    elif (inFile6 == "null"):
        validFw6 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File7
    if os.path.isfile(inFile7) == False:
        validFw7 = 0
    elif fnmatch.fnmatch(inFile7, '*.hex'):
        GetSegmentReadOnlySize(inFile7, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 6
        inFw7 = ConvertIntelHexToBinary(inFile7, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw7 = 1
    elif (inFile7 == "null"):
        validFw7 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File8
    if os.path.isfile(inFile8) == False:
        validFw8 = 0
    elif fnmatch.fnmatch(inFile8, '*.hex'):
        GetSegmentReadOnlySize(inFile8, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 7
        inFw8 = ConvertIntelHexToBinary(inFile8, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw8 = 1
    elif (inFile8 == "null"):
        validFw8 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File9
    if os.path.isfile(inFile9) == False:
        validFw9 = 0
    elif fnmatch.fnmatch(inFile9, '*.hex'):
        GetSegmentReadOnlySize(inFile9, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 8
        inFw9 = ConvertIntelHexToBinary(inFile9, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw9 = 1
    elif (inFile9 == "null"):
        validFw9 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    # File10
    if os.path.isfile(inFile10) == False:
        validFw10 = 0
    elif fnmatch.fnmatch(inFile10, '*.hex'):
        GetSegmentReadOnlySize(inFile10, listSegmentReadOnlySize, throwAwayAddress, listFwInfoDataAddress[0])
        cpuNumber = 9
        inFw10 = ConvertIntelHexToBinary(inFile10, imageType, throwAwayAddress, listFwInfoDataAddress[0], sharedArchitecture, listSegmentReadOnlySize, socRev)
        validFw10 = 1
    elif (inFile10 == "null"):
        validFw10 = 0
    else:
        print ("Invaild file type!")
        sys.exit(1)

    if validFw1 == 1:
        inFwSize1 = len(inFw1)
    else:
        inFwSize1 = 0

    if validFw2 == 1:
        inFwSize2 = len(inFw2)
    else:
        inFwSize2 = 0

    if validFw3 == 1:
        inFwSize3 = len(inFw3)
    else:
        inFwSize3 = 0

    if validFw4 == 1:
        inFwSize4 = len(inFw4)
    else:
        inFwSize4 = 0

    if validFw5 == 1:
        inFwSize5 = len(inFw5)
    else:
        inFwSize5 = 0

    if validFw6 == 1:
        inFwSize6 = len(inFw6)
    else:
        inFwSize6 = 0

    if validFw7 == 1:
        inFwSize7 = len(inFw7)
    else:
        inFwSize7 = 0

    if validFw8 == 1:
        inFwSize8 = len(inFw8)
    else:
        inFwSize8 = 0

    if validFw9 == 1:
        inFwSize9 = len(inFw9)
    else:
        inFwSize9 = 0

    if validFw10 == 1:
        inFwSize10 = len(inFw10)
    else:
        inFwSize10 = 0

    if validFwInfoData == 1:
        inFwInfoDataSize = len(inFwInfoData)
    else:
        inFwInfoDataSize = 0

    if imageType == 1:  # loader
        inSize = inFwSize1 + 1  # "1" is checksum
        inSegSize = 0           # no segment header
    else:
        inSeg = []
        for i in range(0, segmentNumber):
            inSeg.append(MakeSegmentHeader(i))
        inSegSize = 20 * segmentNumber  # 20 is segment header size
        inSize = inFwSize1 + inFwSize2 + inFwSize3 + inFwSize4 + inFwSize5 + inFwSize6 + inFwSize7 + inFwSize8 + inFwSize9 + inFwSize10 + inSegSize       # no checksum

    outSize = inSize + 32                                                        # 32 is BHR size

    if validFwInfoData == 1:
        outSize += inFwInfoDataSize                                              # FW_INFO_DATA size
        srcAddress += inFwInfoDataSize

    header = MakeDownHeader(cpuId, imageType, containsFwInfoData, inSize, srcAddress, segments[0].destinationAddr, execAddress, platformId)

    if imageType != 1:
        outSize += 4    # add crc32 value
    crc32 = 0xFFFFFFFF

    # Make pad data for end of binary file.
    padSize = ((align - (outSize % align)) % align )
    pad = bytearray()
    for i in range(0, padSize):
        pad.append(padData)

    # Write to file
    file = open(outFile, "wb")
    file.write(header)

    crc32 = computeCRC32(crc32, header)
    if validFwInfoData == 1:
        file.write(inFwInfoData) # put FW_INFO_DATA right after BHR
        crc32 = computeCRC32(crc32, inFwInfoData)
    if validFw1 == 1:
        file.write(inFw1)
        crc32 = computeCRC32(crc32, inFw1)
    if validFw2 == 1:
        file.write(inFw2)
        crc32 = computeCRC32(crc32, inFw2)
    if validFw3 == 1:
        file.write(inFw3)
        crc32 = computeCRC32(crc32, inFw3)
    if validFw4 == 1:
        file.write(inFw4)
        crc32 = computeCRC32(crc32, inFw4)
    if validFw5 == 1:
        file.write(inFw5)
        crc32 = computeCRC32(crc32, inFw5)
    if validFw6 == 1:
        file.write(inFw6)
        crc32 = computeCRC32(crc32, inFw6)
    if validFw7 == 1:
        file.write(inFw7)
        crc32 = computeCRC32(crc32, inFw7)
    if validFw8 == 1:
        file.write(inFw8)
        crc32 = computeCRC32(crc32, inFw8)
    if validFw9 == 1:
        file.write(inFw9)
        crc32 = computeCRC32(crc32, inFw9)
    if validFw10 == 1:
        file.write(inFw10)
        crc32 = computeCRC32(crc32, inFw10)
    if imageType == 1:  # loader
        checkSum = bytearray()
        sumData = sum(inFw1)
        checkSum.append(sumData % 256)
        file.write(checkSum)
    else:
        for i in range(0, segmentNumber):
            file.write(inSeg[i])
            crc32 = computeCRC32(crc32, inSeg[i])
    crc32 = crc32 ^ 0xFFFFFFFF;
    print("Final crc32 = %08X" % (crc32))
    file.write(struct.pack("I", crc32))
    file.write(pad)
    file.close()

    outSize = FileSize(outFile)

    print ("--------------------------------------------------------------------------")
    print ("Make UART/SFlash Downloadable file")
    print ("Input(for CPU0 CORE0)   File1 = %s, size=%d" %(inFile1, inFwSize1))
    print ("Input(for CPU0 CORE1)   File2 = %s, size=%d" %(inFile2, inFwSize2))
    print ("Input(for CPU0 CORE2)   File3 = %s, size=%d" %(inFile3, inFwSize3))
    print ("Input(for CPU0 CORE3)   File4 = %s, size=%d" %(inFile4, inFwSize4))
    print ("Input(for CPU1 CORE0)   File5 = %s, size=%d" %(inFile5, inFwSize5))
    print ("Input(for CPU1 CORE1)   File6 = %s, size=%d" %(inFile6, inFwSize6))
    print ("Input(for CPU1 CORE2)   File7 = %s, size=%d" %(inFile7, inFwSize7))
    print ("Input(for CPU1 CORE3)   File8 = %s, size=%d" %(inFile8, inFwSize8))
    print ("Input(for CPU2 CORE0)   File9 = %s, size=%d" %(inFile9, inFwSize9))
    print ("Input(for CPU2 CORE1)   File10 = %s, size=%d" %(inFile10, inFwSize10))
    print ("Output File  = %s, size=%d" %(outFile, outSize))
    print ("CPU=%d imageType=%d srcSize=%d srcAddr=%08Xh execAddr=%08Xh throwAwayAddr=%08Xh align=%d" %(cpuId, imageType, inSize, srcAddress, execAddress, throwAwayAddress, align))
    print ("(header(32)+src1(%d)+src2(%d)+src3(%d)+seg(%d)+pad(%d))" %(inFwSize1, inFwSize2, inFwSize3, inSegSize, padSize))

    return 0

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell download file generation tool", file = sys.stderr)
    print ("Usage: mvtool [options] input_file1_for_cpu0 input_file2_for_cpu1 input_file3_for_cpu2 input_file4_for_shared input_file_for_fw_info_data platformID output_file", file = sys.stderr)
    print ("Options", file = sys.stderr)
    print ("-h                    help", file = sys.stderr)
    print ("-c cpuId              downlad target cpu id (0=cpu0, 1=cpu1, 2=cpu2)", file = sys.stderr)
    print ("-i imageType          image type (default=2 : Main firmware image) ", file = sys.stderr)
    print ("-s address            source address (default=0x20)", file = sys.stderr)
    print ("-d address            destination address to be downloaded(default=0)", file = sys.stderr)
    print ("-e address            execution address (default=0)", file = sys.stderr)
    print ("-a size               align size of output file(default=512)", file = sys.stderr)
    print ("-p data               padding data pattern (default=00h)", file = sys.stderr)
    print ("-t throwaway address  throw away the region at this address", file = sys.stderr)
    print ("-q quiet              disable all output", file = sys.stderr)
    print ("-S                    shared architecture", file = sys.stderr)
    print ("", file = sys.stderr)
    return

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):
    try:
        opts, args = getopt.getopt(argv[1:], "hc:i:s:e:a:p:t:Sqv:", \
                     ["help", "cpu=", "imageType=","source=", "execute=", "align=", "pad=", "throwaway=", "sharedArchitecture", "quiet", "versionFile=",])

    except (getopt.GetoptError, err):
        print (str(err), file = sys.stderr)
        Usage()
        sys.exit(1)

    cpuId = 0
    imageType = 2
    srcAddress = 0x20
    execAddress = 0
    align = 512
    padData = 0x00
    throwAwayAddress = -1
    sharedArchitecture = False

    for o, a in opts:
        if o == "-h":
            Usage()
            sys.exit(1)
        elif o == "-c":
            cpuId = eval(a)
        elif o == "-i":
            imageType = eval(a)
        elif o == "-s":
            srcAddress = eval(a)
        elif o == "-e":
            execAddress = eval(a)
        elif o == "-a":
            align = eval(a)
        elif o == "-p":
            padData = eval(a)
        elif o == "-t":
            throwAwayAddress = eval(a)
        elif o == "-S":
            sharedArchitecture = True
        elif o == "-q":
            f = open(os.devnull, 'w')
            sys.stdout = f
        else:
            Usage()
            sys.exit(1)

    if len(args) != 15:
        Usage()
        sys.exit(1)

    MakeDownFile(args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8], args[9], args[10], args[11], args[12], args[13], args[14], sharedArchitecture, cpuId, imageType, srcAddress, execAddress, throwAwayAddress, align, padData)

    print ("segments %d" %segmentNumber)
    for i in range(0, segmentNumber):
        print ("Num=%d,flag=%d,checksum=%2X,crc=%2X,offset=%08X,dest=%08X,size=%08X" %(segments[i].segmentNum, segments[i].flags, (segments[i].chksum & 0xFF), (segments[i].crc & 0xFF), segments[i].sourceOffset, segments[i].destinationAddr, segments[i].segmentSize)),

#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv)
