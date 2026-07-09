#!/usr/bin/python
# **********************************************************
# (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
# Confidential.
# **********************************************************
import os, sys, binascii
import re
import pprint

# Global variable
baseMap = []
nandTblList = []
nandTblInfo = {}
nandTbl = {}
nandInitTbl = {}
addrMap = {}
indent = '    '


# Const define
structName = 'SI_OFS_MAP_t'
structPrefix = 'tSI_PAYLOAD_'
structSuffix = '_t'
structPayloadSizePrefix = 'SI_PAYLOAD_SIZE_'
structAreaPrefix = 'SI_AREA_'
structTagPrefix = 'SI_TAG_'
structVerPrefix = 'SI_VER_'
structCacheSizePrefix = 'SYSINFO_CACHE_SIZE_'
structOffsetPrefix = "SYSINFO_OFFSET_"
structMaskPrefix = 'SI_AREA_MASK_'

enumNandAreaPrefix = 'cSiNandArea'
defNandAreaPrefix = 'SYSINFO_NAND_AREA_'

sysinfoPath = 'Share/SysInfo/'
mapDefFileName = 'Build/SiMap/SIMapDef.dat'
sblFilePath = 'Share/SysInfo/SysInfoInit.c'
mainFilePath = 'Share/SysInfo/SysInfo.c'
commonFilePath = 'Share/SysInfo/SysInfoCommon.h'
typesFilePath = 'Share/SysInfo/SysInfoTypes.h'

nandFilePath = 'Media/Nand/Tsb/'
pageSize    = 4096*4
memlineSize = 64

# Main Fixed Size, should not be modified
# If need modify, you should known what you are doing
mainAreaFixCacheSize = 512 * 1024

nandAreaMaxCount = 32

# Default Definition
numChannel  = 16
numPlane    = 2
numBackup   = 4

# numPlane Refer to '../Media/Nand/Tsb/MS_TSB_BICS4_CTLC_512G'
nandFileName = nandFilePath + os.environ["_NAND_HEADER_"] + '.h'

if not os.path.isfile(nandFileName):
    regex    = re.compile('TSB_BICS\w+\.h')
    fileList = [file for file in os.listdir(nandFilePath) if regex.match(file)]
    print(' Nand File List '.center(60, '='))
    for idx, name in enumerate(fileList):
        print (' {}. {:32}'.format(idx, name))
    print(''.center(60, '='))

    if (sys.version_info < (3, 0)):
        index = raw_input('>[0]') or "0"
    else:
        index = input('>[0]') or "0"

    nandFileName = nandFilePath + fileList[int(index)]
    print ('nandFileName : ' + nandFileName)

if os.path.isfile(nandFileName):
    f = open(nandFileName, 'rt')
    for line in f:
        match = re.match("#define NAND_PLANES\s+(\w+)\s*", line)
        if match:
            numPlane = int(match.group(1), 16)
    f.close()

diePageSize  = int(pageSize * numPlane / numBackup)
bankPageSize = int(numChannel * pageSize * numPlane / numBackup)

print ('numPlane:{}, pageSize:{}k, bankPageSize:{}k'.format(numPlane, int(pageSize/1024), int(bankPageSize/1024)))

# Variable name
# sName -> structure name in mapDef.dat
# vName -> variable name in mapDef.dat
# Size  -> all size of this area in mapDef.dat
#

# Def
def getSizefromMap(sSizetr):
    size = 0
    matchSize = re.match("([0-9.]+)(\w*)", sSizetr.lower())
    if matchSize:
        if matchSize.group(2) == 'm':
            size = int(float(matchSize.group(1))*1024*1024)
        elif matchSize.group(2) == 'k':
            size = int(float(matchSize.group(1))*1024)
        elif matchSize.group(2) == '':
            size = matchSize.group(1)
        else:
            print "Error unit(%s)" % (matchSize.group(2))
            exit()
    return size

def nextAlignMemLineSize(addr):
    if addr % 0x40 > 0:
        addr = (addr/0x40 + 1)*0x40
    return addr

def nextAlignBankPageSize(addr):
    if addr % bankPageSize > 0:
        addr = ((addr/bankPageSize) + 1)*bankPageSize
    return addr

def nextAlignPageSize(addr):
    if addr % pageSize > 0:
        addr = ((addr/pageSize) + 1)*pageSize
    return addr

def nextAlign4PageSize(addr):
    if addr % (4*pageSize) > 0:
        addr = (addr/(4*pageSize) + 1)*(4*pageSize)
    return addr

def printComment1(strKey):
    return '/*\n * ' + strKey + '\n */\n'

def sectionFillUpdefined(filePath, sectionName, replaceStr):
    replaceEn  = False
    buffer     = ''
    content    = ''
    with open(filePath, 'r') as f:
        for line in f:
            section = re.match('\/\*\s+GenSIMap section start:\s+(\w+)\s+', line)
            if section:
                if sectionName == section.group(1):
                    replaceEn = True
                    content = content + line
            section = re.match('\/\*\s+GenSIMap section end:\s+(\w+)\s+', line)
            if section:
                if sectionName == section.group(1):
                    # Fill not defined
                    inList   = re.findall('#define\s+(\w+)\s+\w+\s+', replaceStr)
                    BuffList = re.findall('#define\s+(\w+)\s+\w+\s+', buffer)
                    ValueList= re.findall('#define\s+\w+\s+(\w+)\s+', buffer)
                    intersecList = list(set(inList) & set(BuffList))
                    for item in replaceStr.split('\n'):
                        match = re.match('#define(\s+)(\w+)(\s+)\w+', item)
                        if match:
                            if match.group(2) in intersecList:
                                replaceStr = re.sub("{}\s+(\w+)".format(match.group(2)), "{}{}{}".format(match.group(2), match.group(3), ValueList[BuffList.index(match.group(2))]), replaceStr)
                    replaceEn = False
                    content = content + replaceStr

            if replaceEn == False:
                content = content + line
            else:
                buffer = buffer + line
    with open(filePath, 'w') as f:
        f.write(content)

def sectionReplace(filePath, sectionName, replaceStr):
    replaceEn  = False
    content = ''
    with open(filePath, 'r') as f:
        for line in f:
            section = re.match('\/\*\s+GenSIMap section start:\s+(\w+)\s+', line)
            if section:
                if sectionName == section.group(1):
                    replaceEn = True
                    content = content + line
            section = re.match('\/\*\s+GenSIMap section end:\s+(\w+)\s+', line)
            if section:
                if sectionName == section.group(1):
                    replaceEn = False
                    content = content + replaceStr

            if replaceEn == False:
                content = content + line
    with open(filePath, 'w') as f:
        f.write(content)
###################################
#######         Main         ######
###################################
# Dispatch mapDef.dat to baseMap
if os.path.isfile(mapDefFileName):
    f = open(mapDefFileName, 'rt')
    for line in f:
        match = re.match("(\w+)\s+(\w+)\s+(\w+)\s+(\w+)\s+(\w+)\s+(\w+)\s+(\w+)\s+(\w+)\s+", line)
        if match:
            dictTmp = {}
            dictTmp['sName'] = match.group(1).upper() # structure name
            dictTmp['vName'] = match.group(2)         # variable name
            dictTmp['subName'] = match.group(3)
            dictTmp['nandTbl'] = match.group(4).upper()
            if dictTmp['nandTbl'] == 'MAIN':
                dictTmp['Size'] = getSizefromMap(match.group(5))
            else:
                dictTmp['Size'] = nextAlignPageSize(getSizefromMap(match.group(5)))
            dictTmp['Read'] = match.group(6).upper()
            dictTmp['Write'] = match.group(7).upper()
            dictTmp['Tag'] = match.group(8)[:4]
            baseMap.append(dictTmp)
    f.close()

# print (baseMap)


# Get Nand area list
for item in baseMap:
    if not item['nandTbl'] in nandTblList:
        nandTblList.append(item['nandTbl'])

# zero nandTblInfo
for item in nandTblList:
    nandTblInfo[item] = {'size':0, 'aSize':0, 'areaMask':0}

# Get total size of area
AreaMaskAll = 0
for idx, item in enumerate(baseMap):
    nandTblInfo[item['nandTbl']]['size'] += item['Size']
    if item['sName'] == 'HEADER':
        continue
    nandTblInfo[item['nandTbl']]['areaMask'] |= 1<<(idx-1)
    AreaMaskAll |= 1<<(idx-1)

# align to Bank page size
mainFreeSize = 0
totalSize    = 0
totalaSize   = 0
for item in nandTblList:
    if item == 'MAIN':
        # Main must fix size
        if nandTblInfo[item]['size'] > mainAreaFixCacheSize:
            print("Main : {:d}k > fixsize :{:d}k error".format(nandTblInfo[item]['size']/1024, mainAreaFixCacheSize/1024))
            exit(1);
        if mainAreaFixCacheSize != nextAlignBankPageSize(mainAreaFixCacheSize):
            exit(1);
        mainFreeSize = mainAreaFixCacheSize - nandTblInfo[item]['size']
        nandTblInfo[item]['size']  = mainAreaFixCacheSize
        nandTblInfo[item]['aSize'] = mainAreaFixCacheSize
    else:
        nandTblInfo[item]['aSize'] = nextAlignBankPageSize(nandTblInfo[item]['size'])
    totalSize  += nandTblInfo[item]['size']
    totalaSize += nandTblInfo[item]['aSize']
    # print ('item:{:12} size:0x{:08X}({:6d})k aSize:0x{:08X}({:6d})k'.format(item, nandTblInfo[item]['size'], nandTblInfo[item]['size']/1024, nandTblInfo[item]['aSize'], nandTblInfo[item]['aSize']/1024))

# print total sysinfo size
print ('SYSINFO_FIX_CACHE_SIZE : 0x{:08X}'.format(nandTblInfo['MAIN']['size']))
print ('SYSINFO_ALL_CACHE_SIZE : 0x{:08X}'.format(totalSize))
print ('SYSINFO_ALL_ALOGN_CACHE_SIZE : 0x{:08X}'.format(totalaSize))


###################################
#         Section Replace         #
###################################

# gSysInfoMgrNANDTable
plistIdx = 1
strData = 'static tSI_NAND_TBL_TAG gSysInfoMgrNANDTable[] =\n{'
for item in baseMap:
    if item['sName'] == 'HEADER':
        continue
    strData = strData + '\n{}{{'.format(indent)
    if item['sName'] == 'PLIST':
        strData = strData + '{:}{:<12}, {:}{:<12}, {:}{:<12}, {:}{:<12}, {:<8}, {:<8}'.format(structPayloadSizePrefix, item['sName'] + str(plistIdx), structAreaPrefix, item['sName'] + str(plistIdx), structTagPrefix, item['sName'] + str(plistIdx), structVerPrefix, item['sName'] + str(plistIdx), item['Read'], item['Write'])
        plistIdx = plistIdx + 1
    else:
        strData = strData + '{:}{:<12}, {:}{:<12}, {:}{:<12}, {:}{:<12}, {:<8}, {:<8}'.format(structPayloadSizePrefix, item['sName'], structAreaPrefix, item['sName'], structTagPrefix, item['sName'], structVerPrefix, item['sName'], item['Read'], item['Write'])
    strData = strData + '},'
strData = strData + '\n};\n'
sectionReplace(sblFilePath, 'gSysInfoMgrNANDTable', strData)
sectionReplace(mainFilePath, 'gSysInfoMgrNANDTable', strData)

# gSysInfoNandTable
offset    = 0
# strData = 'static tSI_NAND_TBL gSysInfoNandTable[{}];\n'.format(enumNandAreaPrefix + 'Count')
strData = 'static tSI_NAND_TBL gSysInfoNandTable[{}];\n'.format('SYSINFO_NAND_AREA_MAX_NUM')
strData = strData + 'static const tSI_NAND_TBL gSysInfoNandInitTable[{}] =\n{{'.format('SYSINFO_NAND_AREA_MAX_NUM')
for item in nandTblList:
    if item == "MAIN":
        strData = strData + '\n{}/*{{{:8}, {:8}, {:8}}}*/'.format(indent, 'dwPageDummy', 'dwPageCnt', 'dwOffset')
    dummyPage = (nandTblInfo[item]['aSize'] - nandTblInfo[item]['size']) / pageSize
    strData = strData + '\n{}{{0x{:08X}, 0x{:08X}, 0x{:08X}}},'.format(indent, dummyPage, nandTblInfo[item]['aSize'] / pageSize, offset)
    strData = strData + '{}// {{{:4d}, {:4d}, {:6}k}}'.format(indent, dummyPage, nandTblInfo[item]['aSize'] / pageSize, offset / 1024)
    offset  = offset + nandTblInfo[item]['size']
strData = strData + '\n};\n'
sectionReplace(sblFilePath, 'gSysInfoNandTable', strData)
sectionReplace(mainFilePath, 'gSysInfoNandTable', strData)

# nandSync
# strData = 'const tSI_NAND_SYNC nandSync[{}] =\n{{\n'.format(enumNandAreaPrefix + 'Count')
strData = 'tSI_NAND_SYNC nandSync[{}] =\n{{\n'.format('SYSINFO_NAND_AREA_MAX_NUM')
for item in nandTblList:
    if item == 'MAIN':
        strData = strData + '{}/*{{{:32}, {}}}*/\n'.format(indent, 'nandTblMask', 'nandArea')
    strData = strData + '{}{{{:32}, {:32}}},\n'.format(indent, structMaskPrefix + item, defNandAreaPrefix + item)
strData = strData + '};\n'
sectionReplace(sblFilePath, 'nandSync', strData)
sectionReplace(mainFilePath, 'nandSync', strData)

# SysinfoNandArea
strData = 'enum\n{\n'
for idx, item in enumerate(nandTblList):
    itemName = enumNandAreaPrefix + item[0] + item[1:].lower() + 'Idx'
    if item == 'MAIN':
        strData = strData + '{}{:<24}{:>16}\n'.format(indent, itemName + " = 0,", indent + "// " + str(idx))
        continue
    strData = strData + '{}{:<24}{:>16}\n'.format(indent, itemName + ",", indent + "// " + str(idx))
strData = strData + '{}{:<12},\n'.format(indent, enumNandAreaPrefix + 'Count')
strData = strData + '};\n\n'

for idx, item in enumerate(nandTblList):
    itemName = enumNandAreaPrefix + item[0] + item[1:].lower() + 'Idx'
    strData = strData + '#define {:<32}{}0x{:08X}{}// BIT({})\n'.format(defNandAreaPrefix + item, indent, (1<<idx), indent, itemName)
strData = strData + '#define {:<32}{}0x{:08X}\n'.format(defNandAreaPrefix + 'MASK_ALL', indent, (1<<len(nandTblList))-1)
strData = strData + '#define {:<32}{}({:d})\n'.format(defNandAreaPrefix + 'MAX_NUM', indent, nandAreaMaxCount)
sectionReplace(commonFilePath, 'SysinfoNandArea', strData)

# OperationArea
NumBit   = 0
MainCnt  = 0
plistIdx = 1
annotationKey = nandTblList[:2]
strData  = ''
for item in baseMap:
    if item['sName'] == 'HEADER':
        continue
    if item['nandTbl'] in annotationKey:
        annotation = annotationKey.pop(annotationKey.index(item['nandTbl']))
        if annotation != 'MAIN':
            annotation = 'BODY'
        strData = strData + '/*' + ' {} '.format(annotation).center(48, '=') + '*/\n'

    if item['sName'] == 'PLIST':
        strData = strData + '#define {:<20}{}B_{}\n'.format(structAreaPrefix + item['sName'] + str(plistIdx), indent*4, NumBit)
        NumBit   = NumBit + 1
        plistIdx = plistIdx + 1
        continue
    strData = strData + '#define {:<20}{}B_{}\n'.format(structAreaPrefix + item['sName'], indent*4, NumBit)
    NumBit = NumBit + 1
strData = strData + '#define {:<20}{}B_{}\n'.format(structAreaPrefix + 'NOR', indent*4, 30)
strData = strData + '#define {:<20}{}B_{}\n\n'.format(structAreaPrefix + 'INIT', indent*4, 31)

# Mask Area
maskArea = 0
strData = strData + '/*' + ' {} '.format('Mask Area').center(48, '=') + '*/\n'
for item in nandTblList:
    if item != 'MAIN':
        maskArea |= nandTblInfo[item]['areaMask']
    strData = strData + '#define {:<32}{}0x{:08X}\n'.format(structMaskPrefix + item, indent, nandTblInfo[item]['areaMask'])
strData = strData + '#define {:<32}{}0x{:>08X}\n'.format(structMaskPrefix + 'BODY', indent, maskArea)
strData = strData + '#define {:<32}{}0x{:>08X}\n'.format(structMaskPrefix + 'ALL', indent, ((1<<len(baseMap)-1)-1))
for item in baseMap:
    if item['sName'] == 'HEADER':
        continue
    if item['nandTbl'] == "MAIN":
        MainCnt = MainCnt + 1
strData = strData + '#define {:<32}{}({:>d})\n'.format('SYSINFO_SUBHEADER_MAIN_AREA_CNT', indent, MainCnt)
sectionReplace(commonFilePath, 'OperationArea', strData)

# Header Tag
plistIdx = 1
strData = ''
for item in baseMap:
    if item['sName'] == 'HEADER':
        strData = strData + '#define {:<20}{}0x{}{}// \'{}\'\n'.format(structTagPrefix + "SYSINFO", indent*4, ''.join(hex(ord(c))[2:] for c in item['Tag'][::-1]), indent, item['Tag'])
        continue
    if item['sName'] == 'PLIST':
        strData = strData + '#define {:<20}{}0x{}{}// \'{}\'\n'.format(structTagPrefix + item['sName'] + str(plistIdx), indent*4, ''.join(hex(ord(c))[2:] for c in item['Tag'][::-1]), indent, item['Tag'])
        plistIdx = plistIdx + 1
        continue
    strData = strData + '#define {:<20}{}0x{}{}// \'{}\'\n'.format(structTagPrefix + item['sName'], indent*4, ''.join(hex(ord(c))[2:] for c in item['Tag'][::-1]), indent, item['Tag'])
sectionReplace(commonFilePath, 'HeaderTag', strData)

# AreaVersion
plistIdx = 1
strData = ''
for item in baseMap:
    if item['sName'] == 'HEADER':
        strData = strData + '#define {:<20}{}0x{:08X}{}// {}\n'.format(structVerPrefix + "SYSINFO", indent*4, 0x00010000, indent, 'Version 1.0')
        continue
    if item['sName'] == 'PLIST':
        strData = strData + '#define {:<20}{}0x{:08X}{}// {}\n'.format(structVerPrefix + item['sName'] + str(plistIdx), indent*4, 0x00010000, indent, 'Version 1.0')
        plistIdx = plistIdx + 1
        continue
    strData = strData + '#define {:<20}{}0x{:08X}{}// {}\n'.format(structVerPrefix + item['sName'], indent*4, 0x00010000, indent, 'Version 1.0')
sectionFillUpdefined(commonFilePath, 'HeaderVersion', strData)

# PayloadSize
plistIdx = 1
annotationKey = nandTblList[:2]
strData  = ''
for item in baseMap:
    if item['nandTbl'] in annotationKey:
        annotation = annotationKey.pop(annotationKey.index(item['nandTbl']))
        if annotation != 'MAIN':
            annotation = 'BODY'
        strData = strData + '/*' + ' {} '.format(annotation).center(64, '=') + '*/\n'
    if item['sName'] == 'PLIST':
        strData = strData + '#define {:<28}{}0x{:08X}{}// {}k\n'.format(structPayloadSizePrefix + item['sName'] + str(plistIdx), indent*2, item['Size'], indent, item['Size']/1024)
        plistIdx = plistIdx + 1
        continue
    strData = strData + '#define {:<28}{}0x{:08X}{}// {}k\n'.format(structPayloadSizePrefix + item['sName'], indent*2, item['Size'], indent, item['Size']/1024)
sectionReplace(typesFilePath, 'PayloadSize', strData)

# CacheSize
strData   = ''
for item in nandTblList:
    strData = strData + '#define {:<28}{}0x{:08X}{}// {}k\n'.format(structCacheSizePrefix + item, indent*2, nandTblInfo[item]['size'], indent, nandTblInfo[item]['size']/1024)
strData = strData + '#define {:<28}{}0x{:08X}{}// {}k\n'.format('SYSINFO_CACHE_SIZE', indent*2, totalSize, indent, totalSize/1024)
strData = strData + '#define {:<28}{}0x{:08X}{}// {}k\n'.format('SI_FREE_SIZE', indent*2, mainFreeSize, indent, mainFreeSize/1024)
sectionReplace(typesFilePath, 'CacheSize', strData)

# PayloadStructure
annotationKey = nandTblList[:]
strData = 'typedef union {\n'
strData = strData + '{}uint8_t all[{}];\n'.format(indent, 'SYSINFO_CACHE_SIZE')
strData = strData + '{}struct {{\n'.format(indent)
for idx, item in enumerate(baseMap):
    if item['nandTbl'] in annotationKey:
        annotation = annotationKey.pop(annotationKey.index(item['nandTbl']))
        if annotation == nandTblList[1]:
            strData = strData + '{}{:<24}{}{:<24}{}//{}{}k\n'.format(indent*2, 'uint8_t', indent, 'Reserved[SI_FREE_SIZE];', indent, indent, mainFreeSize/1024)
        strData = strData + indent*2 + '/*' + ' {} '.format(annotation).center(64, '=') + '*/\n'

    strData = strData + '{}{:<24}{}{:<24}{}//{}{}k\n'.format(indent*2, structPrefix + item['sName'], indent, item['vName'] + ';', indent, indent, item['Size']/1024)
strData = strData + '{}}} d;\n'.format(indent)
strData = strData + '}} {};\n'.format('tSI_PAYLOAD')
sectionReplace(typesFilePath, 'PayloadStructure', strData)

# BufferPayload
annotationKey = nandTblList[:]
areaMask = AreaMaskAll
strData = 'typedef union {\n'
strData = strData + '{}uint8_t all[{}];\n'.format(indent, 'SYSINFO_CACHE_SIZE_MAIN')
strData = strData + '{}struct {{\n'.format(indent)
for idx, item in enumerate(baseMap):
    if item['nandTbl'] in annotationKey:
        annotation = annotationKey.pop(annotationKey.index(item['nandTbl']))
        if annotation == nandTblList[1]:
            strData = strData + '{}{:<24}{}{:<24}{}//{}{}k\n'.format(indent*2, 'uint8_t', indent, 'Reserved[SI_FREE_SIZE];', indent, indent, mainFreeSize/1024)
            break
        strData = strData + indent*2 + '/*' + ' {} '.format(annotation).center(64, '=') + '*/\n'
    if item['nandTbl'] == nandTblList[1]:
        break
    else:
        strData = strData + '{}{:<24}{}{:<24}{}//{}{}k\n'.format(indent*2, structPrefix + item['sName'], indent, item['vName'] + ';', indent, indent, item['Size']/1024)
strData = strData + '{}}} d;\n'.format(indent)
strData = strData + '}} {};\n'.format('tSI_BUFFER_PAYLOAD')
sectionReplace(typesFilePath, 'BufferPayload', strData)

# AreaCount
idx     = 0
strData = '#define {:<28}{}({:d})\n'.format('SYSINFO_SUBHEADER_CNT', indent*2, len(baseMap)-1)
strData = strData + 'enum {\n'
for idx, item in enumerate(baseMap):
    if item['sName'] == 'HEADER':
        continue
    if item['sName'] == 'MISC':
        strData = strData + '{}{:24}{}\n'.format(indent, 'cSiArea' + item['vName'] + " = 0,", "// " + str(idx-1))
    else:
        strData = strData + '{}{:24}{}\n'.format(indent, 'cSiArea' + item['vName'] + ",", "// " + str(idx-1))
strData = strData + '{}{},\n'.format(indent, 'cSiNumberOfArea')
strData = strData + '};\n'
strData = strData + 'COMPILE_ASSERT(cSiNumberOfArea == SYSINFO_SUBHEADER_CNT, "SYSINFO Area count ERROR");\n'
sectionReplace(commonFilePath, 'AreaCount', strData)


# BackUpDefinition
strData = '#define {:<28}{}({:d})\n'.format('SYSINFO_NAND_COUNT_ACCUM', indent*2, numBackup)
sectionReplace(commonFilePath, 'BackUpDefinition', strData)
