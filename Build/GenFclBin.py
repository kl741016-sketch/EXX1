#!/usr/bin/env python
from __future__ import print_function
import getopt, sys, os, fnmatch, time, re, uuid, subprocess, binascii, struct, shutil, platform, datetime
import binascii
import json

"""Tool to generate the binary image file for the LDPC file(s)"""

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
# Calculate CRC32
#-----------------------------------------------------------------------------
def SetU32(barray, index, value):
    barray[index + 0] = ((value >> 0)  % 256)
    barray[index + 1] = ((value >> 8)  % 256)
    barray[index + 2] = ((value >> 16) % 256)
    barray[index + 3] = ((value >> 24) % 256)

    return barray

def SetU16(barray, index, value):
    barray[index + 0] = ((value >> 0) % 256)
    barray[index + 1] = ((value >> 8) % 256)

    return barray

def computeCRC32(crc, buffer):
    global crcIdx
    global crc32table
    buffer = struct.unpack("%dB" % len(buffer), buffer)

    for data in buffer:
        crc = (crc >> 8) ^ crc32table[(crc ^ data) & 0xFF];

    return crc

def QuerySourceRevision():
    revision = ""
    if os.path.isdir('./.git'):
        if platform.system() == 'Windows':
            file = open('.git/HEAD', 'r')
            line = file.readline().rstrip('\n')
            match = re.split('ref: refs/heads/', line)
            file.close()

            file = open('.git/refs/heads/'+match[1], 'r')
            revision = file.read(8).upper()
            file.close()

        elif platform.system() == 'Linux':
            revision = (subprocess.check_output( 'git rev-parse HEAD', shell = True ).rstrip())[0:6].decode("utf-8")
    # print ('Source Revision:' + str(revision))
    return str(revision)

def MakeImageHeader(version, subHdrCnt, blksize, crc32):
    header = bytearray([0] * 48)
    month_str = ['Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', 'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec']
    hdrOffset = {'Tag'        :0,
                 'Version'    :4,
                 'Size'       :8,
                 'SubCount'   :10,
                 'BlkSize'    :12,
                 'Revision'   :16,
                 'Date'       :24,
                 'rsvd'       :36,
                 'crc32'      :44}

    Tag      = "FCLH"
    revision = QuerySourceRevision()
    date     = datetime.datetime.now()

    header = SetU32(header, hdrOffset['Version'],  version)
    header = SetU16(header, hdrOffset['Size'],     len(header))
    header = SetU16(header, hdrOffset['SubCount'], subHdrCnt)
    header = SetU32(header, hdrOffset['BlkSize'],  blksize)
    header = SetU32(header, hdrOffset['crc32'], crc32)

    header[hdrOffset['Tag']     : hdrOffset['Version']]  = map(ord, Tag)
    header[hdrOffset['Revision']: hdrOffset['Revision'] + len(revision)] = map(ord, revision)
    header[hdrOffset['Date']    :hdrOffset['Date'] + 3]  = map(ord, month_str[date.month - 1])
    header[hdrOffset['Date'] + 4:hdrOffset['Date'] + 6]  = map(ord, str(date.day).zfill(2))
    header[hdrOffset['Date'] + 7:hdrOffset['Date'] + 11] = map(ord, str(date.year))

    return header

def MakeImageSubHeader(uniqueId, index, offset, length):
    header = bytearray([0] * 16)
    hdrOffset = {'Tag'        :0,
                 'index'      :4,
                 'Size'       :6,
                 'Offset'     :8,
                 'Length'     :12}

    header[hdrOffset['Tag']     : hdrOffset['index']]  = map(ord, uniqueId)
    header[hdrOffset['index']]                         = index

    header = SetU16(header, hdrOffset['Size'], len(header))
    header = SetU32(header, hdrOffset['Offset'], offset)
    header = SetU32(header, hdrOffset['Length'], length)

    return header

def MakeLdpcHeader(uniqueId, size, encSize, decSize):
    header = bytearray([0] * 16 * 4)
    hdrOffset = {'SCHN'       :0,
                 'PLEN'       :16,
                 'ENCD'       :32,
                 'DECD'       :48}

    ### "SCHN" + length(4B) + value(8B)
    header[hdrOffset['SCHN']     : hdrOffset['SCHN'] + 4]  = map(ord, "SCHN")
    idsize = len(uniqueId)
    header = SetU32(header, 4, idsize)
    for ii in range(idsize):
        header[ii+8] = ord(uniqueId[ii])

    ### "PLEN" + length(4B) + value(8B)
    header[hdrOffset['PLEN']     : hdrOffset['PLEN'] + 4]  = map(ord, "PLEN")
    header = SetU32(header, 20, 4)
    header = SetU32(header, 24, size)

    ### "ENCD" + size(4B) + Addr(4B) + End(4B)
    header[hdrOffset['ENCD']     : hdrOffset['ENCD'] + 4]  = map(ord, "ENCD")
    addr   = len(header)
    header = SetU32(header, 36, encSize)
    header = SetU32(header, 40, addr)
    header = SetU32(header, 44, addr + encSize)

    ### "DECD" + size(4B) + Addr(4B) + End(4B)
    header[hdrOffset['DECD']     : hdrOffset['DECD'] + 4]  = map(ord, "DECD")
    addr   = addr + encSize
    header = SetU32(header, 52, decSize)
    header = SetU32(header, 56, addr)
    header = SetU32(header, 60, addr + decSize)
    # print(binascii.hexlify(header))

    return header

#-----------------------------------------------------------------------------
#
#-----------------------------------------------------------------------------
def Usage():
    print ("Usage: Crc32 {input_files} output_file")
    return

#=============================================================================
#
#=============================================================================
def py_main(argc, argv):
    try:
        opts, args = getopt.getopt(argv[1:], "ht:i:d:g:s:a:p:o:qv:", \
                     ["help", "target=", "index=", "dir=","gen=", "source=", "align=", "pad=", "out=", "quiet", "versionFile=",])

    except (getopt.GetoptError, err):
        print (str(err), file = sys.stderr)
        Usage()
        sys.exit(1)

    target     = ""
    index      = ""
    dir        = ""
    src        = ""
    align      = ""
    padData    = ""
    gen        = ""
    file_out   = ""
    outDir     = ""
    configFile = "config.json"
    configCtx  = {}
    for o, a in opts:
        if o == "-h":
            Usage()
            sys.exit(1)
        elif o == "-t":
            target = a
        elif o == "-i":
            index = eval(a)
        elif o == "-d":
            dir = a
        elif o == "-g":
            gen = a
        elif o == "-s":
            src = a
        elif o == "-a":
            align = eval(a)
        elif o == "-p":
            padData = eval(a)
        elif o == "-o":
            outDir = a
        elif o == "-q":
            f = open(os.devnull, 'w')
            sys.stdout = f
        else:
            Usage()
            sys.exit(1)

    # print ("target: {}, idx: {}, dir: {}, gen: {}, src: {}, outDir: {}, align: {}, pad: {}".format(target, index, dir, gen, src, outDir, align, padData))
    # print ("args:", args)

    configName = target + str(index)
    ## target : LDPC
    if target == "LDPC":
        srcFile  = dir + "/" + src + ".h"

        LdpcPattern  = ["", "", "", ""]
        LdpcIndex    = {"String" : 0,
                        "Size"   : 1,
                        "Encode" : 2,
                        "Decode" : 3}
        LdpcParmName = ["", "", "", ""]
        LdpcRegExp   = ['\s*\#define\s+(\w+SCHEDULER_STRING\w*)\s+\(*"(\w+)"\)*\s*',
                        '\s*\#define\s+(\w+PARITY_SIZE\w*)\s+\(*(\w+)\)*\s*',
                        '\s*\#define\s+(\w+_ENC_\w+)\s+{',
                        '\s*\#define\s+(\w+_DEC_\w+)\s+{'
                       ]
        pattern      = ["", "", "", ""]

        with open(srcFile, "r") as f:
            recordEn = False
            recordIdx = 0xFF
            configCtx[configName] = {}
            configCtx[configName]["srcFile"] = src
            for line in f:
                for ii in range(4):
                    section = re.match(LdpcRegExp[ii], line, re.I)
                    if section:
                        if ii == LdpcIndex["String"] or ii == LdpcIndex["Size"]:
                            recordEn  = False
                            LdpcParmName[ii] = section.group(1)
                            LdpcPattern[ii]  = section.group(2)
                        else:
                            LdpcParmName[ii] = section.group(1)
                            recordEn  = True
                            recordIdx = ii

                if recordEn == True and recordIdx != 0xFF:
                    LdpcPattern[recordIdx] += line.strip()
                    section = re.match('\**}\**', line, re.I)
                    if section:
                        recordEn  = False
                        recordIdx = 0xFF

        ## Transfer to context list
        for ii in range(4):
            if ii == LdpcIndex["String"] or ii == LdpcIndex["Size"]:
                pattern[ii] = LdpcPattern[ii]
            else:
                pattern[ii] = re.findall(r"0x(\w+)", LdpcPattern[ii], re.I)

        ## Pack into binary file
        BinFile   = bytearray()
        for ii in [LdpcIndex["Encode"], LdpcIndex["Decode"]]:
            for data in pattern[ii]:
                BinFile += struct.pack('<I', int(data, 16))

        # crc32 = computeCRC32(0, BinFile)
        section = re.match('0x(\d+)', pattern[1], re.I)
        if section:
            ParitySize = section.group(1)
        else:
            ParitySize = int(pattern[1])

        configCtx[configName]["EncSize"] = len(pattern[LdpcIndex["Encode"]]) * 4
        configCtx[configName]["DecSize"] = len(pattern[LdpcIndex["Decode"]]) * 4

        BinHeader = MakeLdpcHeader(pattern[0], ParitySize, configCtx[configName]["EncSize"], configCtx[configName]["DecSize"])

        configCtx[configName]["EncAddr"] = len(BinHeader)
        configCtx[configName]["DecAddr"] = len(BinHeader) + configCtx[configName]["EncSize"]
        # print(configCtx)

        if(os.path.isdir(outDir) == False):
            os.system('mkdir ' + outDir)
        file_out   = outDir + src + "_Bin"
        file = open(file_out, "wb")
        file.write(BinHeader)
        file.write(BinFile)
        file.close()

        configCtx[configName]["BinFile"] = file_out

        config_out = outDir + configFile
        if os.path.isfile(config_out):
            configFP = open(config_out, 'r')
            tmp      = json.load(configFP)
            tmp.update(configCtx)
            configFP.close()
        else:
            tmp      = configCtx

        configFP = open(config_out, 'w')
        json.dump(tmp, configFP, indent = 4)
        configFP.close()

    elif target == "FclBin":
        ### Read config file
        config_out = outDir + configFile
        if os.path.isfile(config_out):
            with open(config_out, "r+") as configFP:
                configCtx = json.load(configFP)

        binCode = bytearray()
        BinCfg = []
        ### Pack into Binary
        ImageHeader = MakeImageHeader(0, 0, 0, 0)
        ImageSubHdr = MakeImageSubHeader("LDPC", 0, 0, 0)
        BinList   = list(configCtx.keys())
        BinSubHdr = bytearray()
        addr      = len(ImageHeader) + (len(ImageSubHdr) * len(BinList))
        for ii, key in enumerate(BinList):
            file_in  = configCtx[key]["BinFile"]
            with open(file_in, 'rb') as file:
                data  = file.read()
                BinSubHdr += MakeImageSubHeader(key[0:4], int(key[4:]), addr, len(data))
                addr = addr + len(data)
                binCode += data
            # print("{}:{}".format(key, configCtx[key]))
                # print("config:\n", configCtx)

        ImageSize = len(BinSubHdr) + len(binCode)
        crc32 = 0xFFFFFFFF
        crc32 = computeCRC32(crc32, BinSubHdr)
        crc32 = computeCRC32(crc32, binCode)
        crc32 = crc32 ^ 0xFFFFFFFF;
        ImageHeader = MakeImageHeader(0, len(BinList), ImageSize, crc32)
        file_out = outDir + target
        with open(file_out, 'wb') as file:
            file.write(ImageHeader)
            file.write(BinSubHdr)
            file.write(binCode)

        # print("End Build LDPC")
    else:
        print("unknown target {}".format(target))
        exit()


#=============================================================================
#
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv)-1, sys.argv)
