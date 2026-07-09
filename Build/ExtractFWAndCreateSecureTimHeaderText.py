#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch, time, re, uuid, subprocess, binascii, struct, shutil
from hashlib import sha256

"""Tool to generate the binary image file for the .hex file(s)"""

__copyright__   = "Copyright 2020, Marvell International Ltd. and its affiliates."

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------

class LoadCompoundImageHeader(object):
    __slots__ = ("imageIndex", "mediaType", "partition", "imageLength", "sourceAddress", "reserved0", "loadAddress", "offsetToKey", "reserved1")

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def CreateSecureBootTim0Header(trusted, oemuniqueid, architecture, dir_path):
    global segmentNumber

    targetFile = open('Tim0Header', 'a+')
    targetFile.truncate(0) #clean old TimHeader file

    # add Tim0ImageHeader
    oemuniqueid = ''.join((hex(ord(c))[2:]) for c in oemuniqueid) # change oemuniqueid from str to ASCII
    oemuniqueid = oemuniqueid.upper()
    strData = '\ttrusted: {}\n\tarchitecture: {}\n\toemuniqueid: 0x{}\n\tloadaddress: {:d}\n\tsoftwareprotocolversion: {:#010x}'.format(trusted, architecture, oemuniqueid, 0, 0x00000100)
    strData = 'header:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input rsakeytoken
    OTP_privateKeyPath = '"' + os.path.join(dir_path, "rsa3072_three.pem") + '"'
    strData = '\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\thashalgorithm: {}\n\tkeysubtypeid: {}\n\tkeypath: {}'.format(0x03000000, 8, 0x5a5a5a5a5a5a5a5a, 'sha256', 'pkcs2p2', OTP_privateKeyPath)
    strData = 'rsakeytoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input manifesttoken
    privateKeyPath = '"' + os.path.join(dir_path, "rsa3072_three.pem") + '"'
    strData = '\tmanifestid: {:#010x}\n\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\tkeypath: {}'.format(0x00000003, 0x00000003, 8, 0x5a5a5a5a5a5a5a5a, privateKeyPath)
    strData = 'manifesttoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input loadlinkedtim
    strData = 'loadlinkedtim:\n'
    targetFile.write(strData)

    # input timdigitalsignaturenotoken
    strData = '\tkeyid: {:#010x}\n\thashalgorithm: {}'.format(0x03000000, 'sha256')
    strData = 'timdigitalsignaturenotoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    targetFile.close()
    return

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def CreateSecureBootTim1Header(trusted, oemuniqueid, architecture, dir_path):
    global segmentNumber
    
    targetFile = open('Tim1Header', 'a+')
    targetFile.truncate(0) #clean old TimHeader file

    # add Tim1ImageHeader
    oemuniqueid = ''.join((hex(ord(c))[2:]) for c in oemuniqueid) # change oemuniqueid from str to ASCII
    oemuniqueid = oemuniqueid.upper()
    strData = '\ttrusted: {}\n\tarchitecture: {}\n\toemuniqueid: 0x{}\n\tloadaddress: {:d}\n\tsoftwareprotocolversion: {:#010x}'.format(trusted, architecture, oemuniqueid, 0, 0x00000100)
    strData = 'header:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input rsakeytoken
    privateKeyPath = '"' + os.path.join(dir_path, "rsa3072_three.pem") + '"'
    strData = '\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\thashalgorithm: {}\n\tkeysubtypeid: {}\n\tkeypath: {}'.format(0x00000003, 8, 0x5a5a5a5a5a5a5a5a, 'sha256', 'pkcs2p2', privateKeyPath)
    strData = 'rsakeytoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # iuput LoadCompoundImageHeader and VerifyCompoundImageHeader (single loadcompoundimage)
    mediasourceaddress = (1328 + 48 + 804 + (48 + 12) + 24 + 404)   # TIM0 0x530 = 1328 bytes + RSAToken 804 bytes + (segmentNumber+1) * (loadcompoundimage 48 bytes + verifycompoundimage 12 bytes) + Digital Signature 404 bytes
    loadaddress = loadCompoundImageHeaders[0].loadAddress
    rawfilepath = '"'+str(dir_path) +'/fw.bin'+'"'
    
    os.system("python3 PSTS/sign.py -in_file fw.bin -in_key rsa3072_three.pem -format timv4_nt -ds_alg pkcs2p2 -token_length 8 -token 0x5a5a5a5a5a5a5a5a -hash sha256 -tim_version 0x00000100 -key_id 0x00000003 -working " + dir_path + " -out_file tempsign.bin")  # Sign Iceloader
    loadedfilepath = '"'+str(dir_path) +'/tempsign.bin'+'"'

    strData = '\timageindex: {:d}\n\tmediaid: {:d}\n\tpartition: {:d}\n\tmediasourceaddress: {:#x}\n\tloadaddress: {:#x}\n\trawfilepath: {}\n\tloadedfilepath: {}'.format(0, 0, 0, mediasourceaddress,  loadaddress, rawfilepath, loadedfilepath)
    strData = 'loadcompoundimage:\n{\n' + strData +'\n}\n'
    targetFile.write(strData)

    strData = '\timageindex: {:d}'.format(0)
    strData = 'verifycompoundimage:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input CoreControlHeader
    strData = '\tcoreid: {:d}\n\tstartaddress: {:#x}'.format(0, entryPoint)
    strData = 'corecontrol:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)
    
    # input timdigitalsignaturenotoken
    strData = '\tkeyid: {:#010x}\n\thashalgorithm: {}'.format(0x00000003, 'sha256')
    strData = 'timdigitalsignaturenotoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    targetFile.close()
    return

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def CreateEncryptedBootTim0Header(trusted, oemuniqueid, architecture, dir_path):
    global segmentNumber
    
    targetFile = open('Tim0Header', 'a+')
    targetFile.truncate(0) #clean old TimHeader file

    # add Tim0ImageHeader
    oemuniqueid = ''.join((hex(ord(c))[2:]) for c in oemuniqueid) # change oemuniqueid from str to ASCII
    oemuniqueid = oemuniqueid.upper()
    strData = '\ttrusted: {}\n\tarchitecture: {}\n\toemuniqueid: 0x{}\n\tloadaddress: {:d}\n\tsoftwareprotocolversion: {:#010x}'.format(trusted, architecture, oemuniqueid, 0, 0x00000100)
    strData = 'header:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input aeskeytoken
    aesKey0Path = '"' + os.path.join(dir_path, "TIM0_AES_Key_256.base64") + '"'
    wrapperKeyPath = '"' + os.path.join(dir_path, "OTP3_AES_Key_256.base64") + '"'
    strData = '\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\tkeysubtypeid: {}\n\thashalgorithm: {}\n\tkeypath: {}\n\twrapperkey: {}'.format(0x83000002, 8, 0x5a5a5a5a5a5a5a5a, 'aes_gcm', 'sha256', aesKey0Path, wrapperKeyPath)
    strData = 'aeskeytoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input unwrapkey
    strData = '\twrapperid: {:#010x}\n\tkeyid: {:#010x}'.format(0x83000000, 0x83000002)
    strData = 'unwrapkey:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input rsakeytoken
    privateKeyPath = '"' + os.path.join(dir_path, "rsa3072_three.pem") + '"'
    strData = '\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\thashalgorithm: {}\n\tkeysubtypeid: {}\n\tkeypath: {}'.format(0x03000000, 8, 0x5a5a5a5a5a5a5a5a, 'sha256', 'pkcs2p2', privateKeyPath)
    strData = 'rsakeytoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input manifesttoken
    strData = '\tmanifestid: {:#010x}\n\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\tkeypath: {}'.format(0x00000003, 0x00000001, 8, 0x5a5a5a5a5a5a5a5a, privateKeyPath)
    strData += '\n\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\tkeypath: {}'.format(0x00000002, 8, 0x5a5a5a5a5a5a5a5a, aesKey0Path)
    
    aesKey1Path = '"' + os.path.join(dir_path, "TIM1_AES_Key_256.base64") + '"'
    
    strData += '\n\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\tkeypath: {}'.format(0x00000003, 8, 0x5a5a5a5a5a5a5a5a, aesKey1Path)
    strData = 'manifesttoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input loadlinkedtim
    strData = 'loadlinkedtim:\n'
    targetFile.write(strData)

    # input timdigitalsignaturenotoken
    strData = '\tkeyid: {:#010x}\n\thashalgorithm: {}'.format(0x03000000, 'sha256')
    strData = 'timdigitalsignaturenotoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    targetFile.close()
    return

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def CreateEncryptedBootTim1Header(trusted, oemuniqueid, architecture, dir_path):
    global segmentNumber
    
    targetFile = open('Tim1Header', 'a+')
    targetFile.truncate(0) #clean old TimHeader file

    # add Tim1ImageHeader
    oemuniqueid = ''.join((hex(ord(c))[2:]) for c in oemuniqueid) # change oemuniqueid from str to ASCII
    oemuniqueid = oemuniqueid.upper()
    strData = '\ttrusted: {}\n\tarchitecture: {}\n\toemuniqueid: 0x{}\n\tloadaddress: {:d}\n\tsoftwareprotocolversion: {:#010x}'.format(trusted, architecture, oemuniqueid, 0, 0x00000100)
    strData = 'header:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input aeskeytoken
    aesKeyPath = '"' + os.path.join(dir_path, "TIM1_AES_Key_256.base64") + '"'
    wrapperKeyPath = '"' + os.path.join(dir_path, "TIM0_AES_Key_256.base64") + '"'
    strData = '\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\tkeysubtypeid: {}\n\thashalgorithm: {}\n\tkeypath: {}\n\twrapperkey: {}'.format(0x83000003, 8, 0x5a5a5a5a5a5a5a5a, 'aes_gcm', 'sha256', aesKeyPath, wrapperKeyPath)
    strData = 'aeskeytoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input unwrapkey
    strData = '\twrapperid: {:#010x}\n\tkeyid: {:#010x}'.format(0x83000002, 0x83000003)
    strData = 'unwrapkey:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)    

    # input rsakeytoken
    privateKeyPath = '"' + os.path.join(dir_path, "rsa3072_three.pem") + '"'
    strData = '\tkeyid: {:#010x}\n\ttokensize: {:d}\n\ttoken: 0x{:x}\n\thashalgorithm: {}\n\tkeysubtypeid: {}\n\tkeypath: {}'.format(0x00000003, 8, 0x5a5a5a5a5a5a5a5a, 'sha256', 'pkcs2p2', privateKeyPath)
    strData = 'rsakeytoken:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # iuput LoadCompoundImageHeader (single loadcompoundimage)
    #mediasourceaddress = 72 + 1520 + 16 + 72 + 1456 + 16
    mediasourceaddress = 68 + 1520 + 16 + 68 + 1456 + 16
    loadaddress = loadCompoundImageHeaders[0].loadAddress
    rawfilepath = '"'+str(dir_path) +'/fw.bin'+'"'
        
    os.system("python3 PSTS/sign.py -in_file fw.bin -in_key rsa3072_three.pem -format timv4_nt -ds_alg pkcs2p2 -token_length 8 -token 0x5a5a5a5a5a5a5a5a -hash sha256 -tim_version 0x00000100 -key_id 0x00000003 -working " + dir_path + " -out_file tempsign.bin")
    loadedfilepath = '"'+str(dir_path) +'/tempsign.bin'+'"'

    strData = '\timageindex: {:d}\n\tmediaid: {:d}\n\tpartition: {:d}\n\tmediasourceaddress: {:#x}\n\tloadaddress: {:#x}\n\trawfilepath: {}\n\tloadedfilepath: {}'.format(0, 0, 0, mediasourceaddress,  loadaddress, rawfilepath, loadedfilepath)
    strData = 'loadcompoundimage:\n{\n' + strData +'\n}\n'
    targetFile.write(strData)

    # input decryptimage
    strData = '\timageindex: {:d}\n\tkeyid: {:#010x}'.format(0, 0x83000003)
    strData = 'decryptimage:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)

    # input verifycompoundimage
    strData = '\timageindex: {:d}'.format(0)
    strData = 'verifycompoundimage:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)
    
    # input CoreControlHeader
    strData = '\tcoreid: {:d}\n\tstartaddress: {:#x}'.format(0, entryPoint)
    strData = 'corecontrol:\n{\n' + strData + '\n}\n'
    targetFile.write(strData)
    
    # input timdigitalsignaturenotoken
    strData = '\tkeyid: {:#010x}\n\thashalgorithm: {}'.format(0x00000001, 'sha256')
    strData = 'timdigitalsignaturenotoken:\n{\n' + strData + '\n}\n'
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
def MakeLoadCompoundImageData(startAddress, lastAddress):
    global loadCompoundImageHeaders
    global segmentNumber

    loadCompoundImageHeaders.append(LoadCompoundImageHeader())

    loadCompoundImageHeaders[segmentNumber].imageIndex = segmentNumber
    loadCompoundImageHeaders[segmentNumber].loadAddress = startAddress
    loadCompoundImageHeaders[segmentNumber].imageLength = lastAddress - startAddress

    return 0
    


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
                MakeLoadCompoundImageData(startAddress, endAddress)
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
                MakeLoadCompoundImageData(startAddress, endAddress)
                binCode += binCodeSection

                # record every segment bin code for TIM creating
                fwcode = open('fwcode'+ str(segmentNumber), 'wb')
                fwcode.write(binCodeSection)

                binCodeSection = bytearray()
                startAddress = -1
                segmentNumber += 1

        elif recordType == 5:   # Start Linear Address Record
            entryPoint = int(line[9:17],16)
        else:
            print("Warning - not supported record type %d" %(recordType))

    return binCode

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def Usage():
    print ("Marvell Extract Fw binary and create Secure tim header txt tool", file = sys.stderr)
    print ("Usage: ExtractFWAndCreateSecureTimHeaderText.py loader.hex", file = sys.stderr)

    return

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):
    global segmentNumber
    global entryPoint
    global loadCompoundImageHeaders
    
    segmentNumber = 0
    loadCompoundImageHeaders = []

    dir_path = os.path.dirname(os.path.realpath(__file__))

    # Create the file
    fileFw = open("fw.bin", "wb")

    # <<<<Extract the firmware binary from intel hex file
    fwBin = IntelHexToBinary(argv[0])
    fileFw.write(fwBin)

    if argv[1] == 'RSA3':
        # secure boot
        CreateSecureBootTim0Header('secure', 'MRVL', 'x32', dir_path)
        CreateSecureBootTim1Header('secure', 'MRVL', 'x32', dir_path)
    elif argv[1] == 'AES':
        # secure + encrypted boot
        CreateEncryptedBootTim0Header('root_secure_encrypted', 'MRVL', 'x32', dir_path)
        CreateEncryptedBootTim1Header('secure_encrypted', 'MRVL', 'x32', dir_path)

    fileFw.close()
    # os.remove("TimHeaderTemp")

#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv[1:])
