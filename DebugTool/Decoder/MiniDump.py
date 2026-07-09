# ====================================================================================
#
# == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
#
#   This computer program contains confidential and proprietary information, and may
#   NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
#   electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
#   into another language without the express written permission from Solid State
#   Storage Technology Corporation, SSSTC.
#
# == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
#
# =====================================================================================

import PeripheralTool
import os
import sys
import openpyxl
from PeripheralTool import color, excelPath, path
from openpyxl import load_workbook, Workbook

#=======================================================================================
#  IPCC SQ and CQ Format [CPU | the number of queue]
#=======================================================================================
# SQ
totalSq = [['HOST',   27], ['Data0',  14], ['Buffer', 14], ['Data1',  14],
           ['Media0', 12], ['Media1', 12], ['Lut',    14], ['Media2', 12],
           ['Admin',  16], ['Extra',  17]                                 ]

# CQ
totalCq = [['HOST',   21], ['Data0',  10], ['Buffer', 14], ['Data1',  10],
		       ['Media0', 12], ['Media1', 12], ['Lut',    16], ['Media2', 12],
		       ['Admin',  18], ['Extra',  26]                                 ]

# ======================================================================================
#   Class
# ======================================================================================
class miniDumpInfo:
  number      = 2
  sign        = "89abcdef"
  outputFile  = ""
  sizeCol     = 3
  memberCol   = 4
  descriCol   = 6

# IPCC Queue => Row, Col, Sheet Name
# Start Row, End Row, Sheet Name
class miniDumpExcel:
  header    = [7,  20, "MiniDumpHeader"    ]
  armR8     = [7,  74, "R8 ARM Registers"  ]
  armM7     = [7,  17, "M7 ARM Registers"  ]
  commonReg = [23, 51, "M7 ARM Registers"  ]
  ipcSq     = [11, 4,  "MiniDumpFormat"    ]
  ipcCq     = [12, 4,  "MiniDumpFormat"    ]
  hwReg     = [7, 47,  "HW Registers"      ]
  poolInfo  = [5, 51,  "Pool Information"  ]
  static    = [5, 9,   "Static Information"]
  
# table: description | member | data | size
class miniDumpTable:
  description = 0
  member      = 1
  data        = 2
  size        = 3

#=======================================================================================
#   Parse Mini Dump Excel 
#=======================================================================================
def ParseExcel(data, sheetName, headRow, endRow, fileName):
  wb    = load_workbook(fileName, read_only=True, data_only=True)
  sheet = wb[sheetName]

  totalBytes = int(sheet.cell(row=endRow, column=miniDumpInfo.sizeCol).value)

  # Raw Data Size < Spec size
  if (len(data) < totalBytes):
    print(color.RED + "Fail" + color.END)
    print(color.RED + "Error: data length < format size!!" + color.END)
    os._exit(0)

  # Create Table
  # table: description | member | data | size
  total = 0
  idx   = 0
  dumpFormat = [[] for y in range(endRow - headRow)]
  while (total < totalBytes):
    string      = ""
    size        = int(sheet.cell(row=headRow, column=miniDumpInfo.sizeCol).value)
    member      = sheet.cell(row=headRow, column=miniDumpInfo.memberCol).value
    description = sheet.cell(row=headRow, column=miniDumpInfo.descriCol).value
    
    for i in range(total, total + size):
      if (sheetName != miniDumpExcel.header[2] and size >= 4 and size != 6):
        if ((i+1) % 4 == 0):
          data[i] = '0x' + data[i]
      string = data[i] + string

    dumpFormat[idx].append(description)
    dumpFormat[idx].append(member)
    dumpFormat[idx].append(string)
    dumpFormat[idx].append(size)
    idx     += 1
    headRow += 1
    total   += size

  return dumpFormat

#======================================================================================
#   Decode Static Information  
#======================================================================================
def DecodeStatic(data, headRow, endRow, sheetName):
  print("Decode Static Information", end='\t\t')
  HWReg = ParseExcel(data, sheetName, headRow, endRow, excelPath.MINIDUMP)

  #Total bytes
  totalBytes = 0
  for i in range(endRow - headRow):
    totalBytes += HWReg[i][3]
  
  #Dump static information
  with open(miniDumpInfo.outputFile, 'a') as fout:
    fout.write("======================================================\n")
    fout.write("Static Information\n")
    fout.write("Total: %d\n" % totalBytes)
    for i in range(endRow - headRow):
      if (i % 2 == 0):
        fout.write(HWReg[i][0] + "\n")
      fout.write(HWReg[i][1] + ": " + HWReg[i][2] + "\n")
  
  fout.close()
  print(color.GREEN + "PASS" + color.END)
  
  return totalBytes

#=======================================================================================
#   Decode Pool Information
#=======================================================================================
def DecodePoolInfo(data, headRow, endRow, sheetName):
  print("Decode Pool Information", end='\t\t\t')
  PoolInfo = ParseExcel(data, sheetName, headRow, endRow, excelPath.MINIDUMP)

  #Total bytes
  totalBytes = 0
  for i in range(endRow - headRow):
    totalBytes += PoolInfo[i][3]
  
  #Dump Pool Information
  with open(miniDumpInfo.outputFile, 'a') as fout:
    fout.write("======================================================\n")
    fout.write("Pool Information\n")
    fout.write("Total: %d\n" % totalBytes)
    for i in range(endRow - headRow):
      #Req Cnt
      if (PoolInfo[i][1] != 'reserved'):
        if (PoolInfo[i][3] < 28):
          if (PoolInfo[i][3] == 6):
            item = list(PoolInfo[i][2])
            fout.write(PoolInfo[i][1] + ": 0x" + item[5] + item[4] + " 0x" + item[3] + item[2] + " 0x" + item[1] + item[0] + "\n")
          else:
            fout.write(PoolInfo[i][1] + ": 0x" + PoolInfo[i][2] + "\n")
        else:
          if (PoolInfo[i][0] != " - "):
            fout.write(PoolInfo[i][1] + "\n")
            item = PoolInfo[i][2].split('0x')
            item.pop(0)
            item.reverse()
            cnt = 0
            for j in range(0, PoolInfo[i][3] >> 2):
              fout.write("Pool[" + str(j) + "]: " + str(int(item[j], 16)) + "\n")
              if((int(item[j], 16) > 0) and (j != 0)):
                num = int(item[j], 16)
                cpuName = PoolInfo[i][0].split()
                msg = PoolInfo[i+1][2].split('0x')
                msg.pop(0)
                msg.reverse()
                # Decode_Msg(msg, cnt, num, cpuName[0], fout)
              cnt += int(item[j], 16)
            if ((i + 2) != (endRow - headRow)):
              fout.write("---------------------------------------------\n")
  fout.close()
  print(color.GREEN + "PASS" + color.END)
  
  return totalBytes

#=======================================================================================
#   Decode HW Registers
#=======================================================================================
def DecodeHWReg(data, headRow, endRow, sheetName):
  print("Decode HW Registers", end='\t\t\t')
  HWReg = ParseExcel(data, sheetName, headRow, endRow, excelPath.MINIDUMP)
  
  # Total Bytes
  totalBytes = 0
  for i in range(endRow - headRow):
    totalBytes += HWReg[i][3]

  # Decode HW Registers
  with open(miniDumpInfo.outputFile, 'a') as fout:
    fout.write("======================================================\n")
    fout.write("HW Registers\n")
    fout.write("Total: %d\n" % totalBytes)
    for i in range(endRow - headRow):
      if (HWReg[i][1] != 'reserved'):
        if (HWReg[i][3] <= 4):
          if (i != 0 and HWReg[i-1][3] > 4):
            fout.write("\n" + HWReg[i][1] + " (%s): " % HWReg[i][0] + HWReg[i][2] + "\n")
          else:
            fout.write(HWReg[i][1] + " (%s): " % HWReg[i][0] + HWReg[i][2] + "\n")
        else:
          item = HWReg[i][2].split('0x')
          item.pop(0)
          item.reverse()
          fout.write("\n" + HWReg[i][1] + " (%s): " % HWReg[i][0] + "\n")
          for j in range(HWReg[i][3] >> 2):
            if ((j+1) % 4 == 0 and j != 0):
              fout.write("0x" + item[j] + "\n")
            else:
              if ((j + 1) == (HWReg[i][3] >> 2)):
                fout.write("0x" + item[j] + "\n")
              else:
                fout.write("0x" + item[j] + " ")
  fout.close()
  print(color.GREEN + "PASS" + color.END)
  
  return totalBytes

#=======================================================================================
#   Decode IPCC Manager
#=======================================================================================
def DecodeIpcMgr(data, rowLine, columnLine, sheetName, ipcQueue, name):
  print("Decode Ipcc %s Mgr" % name, end='\t\t\t')
  wb    = load_workbook(excelPath.MINIDUMP, read_only=True, data_only=True)
  sheet = wb[sheetName]

  # Total bytes
  totalBytes = int(sheet.cell(row=rowLine, column=columnLine).value)
  
  if (len(data) < totalBytes):
    print(color.RED + "Fail" + color.END)
    print(color.RED + "Error: data length < format size!!" + color.END)
    os._exit(0)

	# Decode Ipc Sq
  with open(miniDumpInfo.outputFile, 'a') as fout:
    headIdx = 0
    idx = 0
    nextLine = 0
    for i in range(len(ipcQueue)):
      fout.write("-----------------------------------\n")
      fout.write("<<<< " + ipcQueue[i][0] + " >>>>")
      for j in range(ipcQueue[i][1]):
        fout.write("\n" + name + "[%d]" % j + "\n")
        item = ""
        for k in range(headIdx, headIdx + 72):
          item = data[k] + item
          idx  += 1
          if (idx == 4):
            fout.write("0x" + item + " ")
            item = ""
            idx  = 0 
            nextLine += 1
          if (nextLine == 3):
            fout.write("\n")
            nextLine = 0
            
        headIdx += 72
  
  fout.close()
  print(color.GREEN + "PASS" + color.END)
  
  return totalBytes

#=======================================================================================
#   Decode ARM Registers
#=======================================================================================
def DecodeArmReg(data, num, headRow, endRow, sheetName):
  if (num != 'M7 Common'):
    print("Decode CPU%s ARM Registers" % num, end='\t\t')
  else:
    print("Decode%s ARM Registers" % num, end='\t\t')
    
  Arm = ParseExcel(data, sheetName, headRow, endRow, excelPath.MINIDUMP)
  
  # Total Bytes
  totalBytes = 0
  for i in range(endRow - headRow):
    totalBytes += Arm[i][3]
  
  # Decode Arm Registers
  with open(miniDumpInfo.outputFile, 'a') as fout:
    fout.write("======================================================\n")
    fout.write("CPU%s ARM Registers\n" % num)
    fout.write("Total: %d\n" % totalBytes)
    for i in range(endRow - headRow):
      if (Arm[i][3] <= 4):
        if (i != 0 and Arm[i-1][3] > 4):
          fout.write("\n" + Arm[i][1] + " (%s): " % Arm[i][0] + Arm[i][2] + "\n")
        else:
          fout.write(Arm[i][1] + " (%s): " % Arm[i][0] + Arm[i][2] + "\n")
      else:
        item = Arm[i][2].split('0x')
        item.pop(0)
        item.reverse()
        fout.write("\n" + Arm[i][1] + " (%s): " % Arm[i][0] + "\n")
        for j in range(Arm[i][3] >> 2):
          if ((j+1) % 4 == 0 and j != 0):
            fout.write("0x" + item[j] + "\n")
          else:
            if ((j + 1) == (Arm[i][3] >> 2)):
              fout.write("0x" + item[j] + "\n")
            else:
              fout.write("0x" + item[j] + " ")
  fout.close()
  print(color.GREEN + "PASS" + color.END)

  return totalBytes

#=======================================================================================
#   Decode Mini dump Header 
#=======================================================================================
def DecodeHeader(data, headRow, endRow, sheetName):
  print("Decode Mini dump header", end='\t\t\t')
  header = ParseExcel(data, sheetName, headRow, endRow, excelPath.MINIDUMP)
  
  # Total Bytes
  totalBytes = 0
  for i in range(endRow - headRow):
    totalBytes += header[i][3]

  # Mini Dump Header
  with open(miniDumpInfo.outputFile, 'a') as fout:
    fout.write("Mini Dumpe Header\n")
    fout.write("Total: %d Bytes\n" % totalBytes)
    
    for i in range(endRow - headRow):
      if (header[i][1] == 'reason' or header[i][1] == 'fwRevision' or header[i][1] == 'file name'):
        rawChar = list(header[i][2])
        raw = ""
        string = ""
        lstdata = []
        
        for j in range(len(rawChar)):
          raw += rawChar[j]
          if ((j + 1) % 2 == 0):
            lstdata.append(raw)
            raw = ""
        lstdata.reverse()
        
        for j in range(len(lstdata)):
          if (lstdata[j] == '00'):
            break
          string += lstdata[j]
        fout.write(header[i][1] + ": " + bytearray.fromhex(string).decode() + "\n") #ASCII

      elif (header[i][1] == 'PoS (Power on Seconds)' or header[i][1] == 'line'):
        fout.write(header[i][1] + ": " + str(int(header[i][2], 16)) + "\n")

      else:
        fout.write(header[i][1] + ": " + header[i][2] + "\n")

  fout.close()
  
  print(color.GREEN + "PASS" + color.END)
  return totalBytes
  
# ======================================================================================
#   Decode Mini Dump Raw Data 
# ======================================================================================
def DecodeRawData(data):
  
  # Header
  offset = DecodeHeader(data, miniDumpExcel.header[0], miniDumpExcel.header[1], miniDumpExcel.header[2])
  
  # Arm Registers
  for cpuId in range(10):
    # M7 CPUs
    if cpuId > 7:
      total = DecodeArmReg(data[offset:], cpuId, miniDumpExcel.armM7[0], miniDumpExcel.armM7[1], miniDumpExcel.armM7[2])
    # R8 CPUs
    else:
      total = DecodeArmReg(data[offset:], cpuId, miniDumpExcel.armR8[0], miniDumpExcel.armR8[1], miniDumpExcel.armR8[2])
    offset += total
    
  # M7 Arm Common Registers
  total   = DecodeArmReg(data[offset:], 'M7 Common', miniDumpExcel.commonReg[0], miniDumpExcel.commonReg[1], miniDumpExcel.commonReg[2])
  offset += total
  
  # Ipc Sq
  total   = DecodeIpcMgr(data[offset:], miniDumpExcel.ipcSq[0], miniDumpExcel.ipcSq[1], miniDumpExcel.ipcSq[2], totalSq, 'SQ')
  offset += total
  
  # Ipc Cq
  total   = DecodeIpcMgr(data[offset:], miniDumpExcel.ipcCq[0], miniDumpExcel.ipcCq[1], miniDumpExcel.ipcCq[2], totalCq, 'CQ')
  offset += total
  
  # HW Register
  total   = DecodeHWReg(data[offset:], miniDumpExcel.hwReg[0], miniDumpExcel.hwReg[1], miniDumpExcel.hwReg[2])
  offset += total
  
  # Pool Information
  total   = DecodePoolInfo(data[offset:], miniDumpExcel.poolInfo[0], miniDumpExcel.poolInfo[1], miniDumpExcel.poolInfo[2])
  offset += total
  
  # Static Information
  total   = DecodeStatic(data[offset:], miniDumpExcel.static[0], miniDumpExcel.static[1], miniDumpExcel.static[2])
  offset += total
  
  return
# ======================================================================================
#   Decode Mini Dump 
# ======================================================================================
def Decode(fileName):
  
  for id in range(miniDumpInfo.number):
    file = path.origin + '/' + fileName + '/MiniDump_RawBin' + str(id) + '.txt'
    
    # Check Raw Data File
    if os.path.isfile(file):
      rawData = []
      
      # Process Raw Data
      with open(file, "r") as tempFile:
        for lineIdx, line in enumerate(tempFile.readlines()):
            lineData = line.split('"')
            item     = lineData[0].split()
            item.pop(0)
            rawData.extend(item)

      tempFile.close()

      # Check Signature
      sign = rawData[3] + rawData[2] + rawData[1] + rawData[0]
      if (sign == miniDumpInfo.sign):
        miniDumpInfo.outputFile = path.result + "/MiniDump" + str(id) + ".txt"
        
        if os.path.isfile(miniDumpInfo.outputFile):
          os.remove(miniDumpInfo.outputFile)
        
        print(color.BOLD + "====================================" + color.END)
        print(color.YELLOW + "Decoding Mini Dump" + str(id) + "..." + color.END)
        DecodeRawData(rawData)
        print("See output file: " + color.UNDERLINE + miniDumpInfo.outputFile + color.END) 
        