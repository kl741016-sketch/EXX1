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

# ======================================================================================
#   Global Variable
# ======================================================================================

DEBUG_LOG			 = False
LOG_ID_COL     = 2
LOG_NAME_COL   = 3
TOTAL_SIZE_COL = 5
FIELD_NAME_COL = 4 
FIELD_SIZE_COL = 5
TOTAL_SHEET		 = 19

RECORD_HEADER_SIZE = 16
PAGE_SIZE          = 16384
PAGE_PARSER_LINE   = 1024		# 16384 / 4

signatureList = [	"00DW", "10DW", 
                  "01DW", "11DW", 
                  "02DW", "12DW", 
                  "03DW", "13DW", 
                  "04DW", "14DW", 
                  "05DW", "15DW", 
                  "06DW", "16DW", 
                  "07DW", "17DW", 
                  "08DW", "18DW", 
                  "09DW", "19DW",  ]

# ======================================================================================
#   Class
# ======================================================================================

class excelInfo:
  sheetStart = 6
  rowStart   = 2

class FieldData:
  def __init__(self, fieldName, fieldSize):
    self.fieldName = fieldName
    self.fieldSize = fieldSize	

class PayloadFormat:
  def __init__(self, logId, logName, totalSize):
    self.logId = logId
    self.logName = logName
    self.totalSize = totalSize	
    self.fieldData = []

class DecodedTracelog:
  def __init__(self, strSocGlobalTimer, cpuId, slotId, logId, idStr, logLen, initCnt):
      self.strSocGlobalTimer = strSocGlobalTimer
      self.cpuId = cpuId
      self.slotId = slotId
      self.logId = logId
      self.idStr = idStr     
      self.logLen = logLen
      self.initCnt = initCnt
      self.logContent = []	

  def __eq__(self, other): 
    if not isinstance(other, DecodedTracelog):
      # don't attempt to compare against unrelated types
      return NotImplemented

    return (self.strSocGlobalTimer == other.strSocGlobalTimer and 
        self.cpuId == other.cpuId and 
        self.slotId == other.slotId and
        self.logId == other.logId and
        self.logLen == other.logLen and
        self.initCnt == self.initCnt)

# ======================================================================================
#   Parse TraceLog Raw Data
# ======================================================================================
def parserTraceLogRawData(gFormatTbl, hexData, fout):	
  output_log = []
  cpuId      = hexData[1] - 0x30
  slotId     = hexData[0] - 0x30

  # ------------ Manipulate Payload Header ------------
  strSignature      = ''.join(chr(item) for item in hexData[:4])
  strSerialNum      = ''.join(["{:>02x}".format(item) for item in reversed(hexData[4:8])])
  strNumRecord      = ''.join(["{:>02x}".format(item) for item in reversed(hexData[8:10])])
  strDropFullWindow = ''.join(["{:>02x}".format(item) for item in reversed(hexData[10:12])])
  strDropRecord     = ''.join(["{:>02x}".format(item) for item in reversed(hexData[12:14])])							

  if strSignature not in signatureList:		
    return 

  numRecord = (hexData[9] << 8) | hexData[8]

  if numRecord == 0:
    return	

  if 0:
    fout.write('Tracelog Header, CPU %d, Slot %d, signature:0x%s, serialNum:0x%s, numRecord:0x%s, dropFullWindow:0x%s, dropRecord:0x%s\n' 
        % (cpuId, slotId, strSignature, strSerialNum, strNumRecord, strDropFullWindow, strDropRecord))

  if 0:
    print('Tracelog Header, CPU %d, Slot %d, signature:0x%s, serialNum:0x%s, numRecord:0x%s, dropFullWindow:0x%s, dropRecord:0x%s' 
        % (cpuId, slotId, strSignature, strSerialNum, strNumRecord, strDropFullWindow, strDropRecord))					

  # ------------ Manipulate Payload ------------
  currIdx      = 16							
  rcdHeaderSz  = 16					
  numRecordIdx = 0		

  while (numRecordIdx < numRecord) and (currIdx < len(hexData)):

    numRecordIdx = numRecordIdx + 1
    rcdHeader    = hexData[currIdx : (currIdx + rcdHeaderSz)]

    strSocGlobalTimer = ''.join(["{:>02x}".format(item) for item in reversed(rcdHeader[:8])])
    strLogId          = '0x' + ''.join(["{:>02x}".format(item) for item in reversed(rcdHeader[8:10])])
    strLogLen         = '0x' + ''.join(["{:>02x}".format(item) for item in reversed(rcdHeader[10:12])])
    initCnt           = '0x' + ''.join(["{:>02x}".format(item) for item in reversed(rcdHeader[12:16])])  						
              
    DecodedLog = DecodedTracelog(strSocGlobalTimer, cpuId, slotId, strLogId, 0, strLogLen, initCnt)

    rcdLen        = (rcdHeader[11] << 8) | rcdHeader[10]
    recordPayload = hexData[(currIdx + RECORD_HEADER_SIZE) : (currIdx + rcdLen)]
    notFound      = True

    for plf in gFormatTbl:
      if plf.logId == strLogId:
        notFound = False
        if plf.totalSize == (rcdLen - RECORD_HEADER_SIZE):
          pyIdx = 0
          for x in plf.fieldData:
            DecodedLog.idStr = plf.logName
            if plf.logName == "Admin Mode" and x.fieldName == "filename":
              string   = ''.join(["{:>02x}".format(item) for item in (recordPayload[pyIdx : (pyIdx + x.fieldSize)])])
              string   = string.strip( '0' )
              if ((len(string) % 2) != 0):
                string = string + "0"
              try:
                failFile = bytearray.fromhex(string).decode()
              except:
                failFile = "Decode Error"
              DecodedLog.logContent.append(x.fieldName + ":" + failFile)
            else:
                DecodedLog.logContent.append(x.fieldName + ':0x' + ''.join(["{:>02x}".format(item) for item in reversed(recordPayload[pyIdx : (pyIdx + x.fieldSize)])]))
            pyIdx = pyIdx + x.fieldSize									

          break
        else:
          fout.write("Decode Error!!! recordLength:%d, should be %d, please update Excel tracelog format\n" % (rcdLen-16, plf.totalSize))
          fout.write("Raw: " + ''.join(["{:>02x} ".format(item) for item in (hexData[currIdx:currIdx+rcdLen])]) + "\n")					
          break
   
    if notFound:					
      fout.write("Decode Error!!! LogID:%s Not Found !!!\n" % (strLogId))							
      fout.write("Raw:\n" + ''.join(["{:>02X} ".format(item) for item in (hexData[currIdx:currIdx+rcdLen])]))

    output_log.append(DecodedLog)
    currIdx = currIdx + rcdLen		

  return output_log

# ======================================================================================
#   Generate Decoded Result
# ======================================================================================
def GenerateResult(hexRawData, formatTbl):
  outputLog  = []
  resultPath = path.result + "/Tracelog_Decoded.txt"
  print(color.BOLD + "Generate Decoded Result..." + color.END)
  
  with open(resultPath, 'w') as fout:
    currOffset = 0
    
    while currOffset < len(hexRawData):   # 10 CPU * 2 slot * 3 page window
      hexData    = hexRawData[currOffset : (currOffset + PAGE_SIZE)]
      currOffset = currOffset + PAGE_SIZE
      output_log = parserTraceLogRawData(formatTbl, hexData, fout)
      if output_log is not None:
        outputLog.extend(output_log)
      
      PeripheralTool.PrintProgressBar(currOffset, len(hexRawData))
  
    # Print Output File
    outputLog    = sorted(outputLog, key=lambda DecodedTracelog: (DecodedTracelog.initCnt, DecodedTracelog.strSocGlobalTimer))
    last_x       = DecodedTracelog(0, 0, 0, 0, 0, 0, 0)
    last_initCnt = ""
    for x in outputLog:
      if last_x == x:						
        continue
      if x.initCnt != last_initCnt:
        fout.write("====================================================================== Init Cnt: %s ======================================================================\n" % x.initCnt)
        last_initCnt = x.initCnt
      timestamp = PeripheralTool.ConvertMicroSec(int(x.strSocGlobalTimer, 16))
      fout.write("initCnt: %s time: %s\n" % (x.initCnt, timestamp))						
      fout.write("CPU %d, Slot %d, LogId:%s(%s), Len:%s, %s\n" % (x.cpuId, x.slotId, x.logId, x.idStr, x.logLen, x.logContent))
      fout.write("----------------------------------------------------------------------------------------------------------------------------------------------------------------\n")
      last_x = x
  
  fout.close()
  print("See output file: " + color.UNDERLINE + resultPath + color.END)
  
  return

# ======================================================================================
#   Parse Raw Bin
# ======================================================================================
def ParseRawBin(fileName):
  print(color.BOLD + "Parse Raw Bin..." + color.END)
  hexRawData = []
  with open(fileName, "r") as file:
    
    lineIdx           = 0
    pageDecodeLineCnt = 0
    headerCheck       = True
    lines             = file.readlines()
    
    while lineIdx < len(lines):
      line    = lines[lineIdx].split('"')
      strItem = line[0].split()
      strItem.pop(0)
      hexItem = [int(x, 16) for x in strItem]

      if headerCheck:
        strSignature      = ''.join(chr(item) for item in hexItem[:4])
        pageDecodeLineCnt = 0
        
        if strSignature not in signatureList:						
          headerCheck = True
          lineIdx     = lineIdx + PAGE_PARSER_LINE
          PeripheralTool.PrintProgressBar(lineIdx, len(lines))						
          continue
        else:
          headerCheck = False
          
      lineIdx = lineIdx + 1
      pageDecodeLineCnt = pageDecodeLineCnt + 1
      hexRawData.extend(hexItem)	            

      if pageDecodeLineCnt >= PAGE_PARSER_LINE:
        headerCheck = True
      
      PeripheralTool.PrintProgressBar(lineIdx, len(lines))

  file.close()   
  
  return hexRawData
    
# ======================================================================================
#   Parse Excel
# ======================================================================================
def ParserExcel():
  formatTbl = []
  wb = load_workbook(excelPath.TRACELOG, read_only=True, data_only=True)
  print(color.BOLD + "Parse TraceLog Excel..." + color.END)
  
  step = 0
  for sheet_name in wb.sheetnames[excelInfo.sheetStart:]:
    sheet = wb[sheet_name]

    # Get Sheet Fail
    if sheet == False:
      print(color.RED + "Parse Fail:" + sheet_name + color.END)
      continue
    
    # Parse Excel Format
    row = excelInfo.rowStart
    while row < sheet.max_row + 1:
      if (sheet.cell(row, LOG_ID_COL).value == "END"):
        break
      
      if (sheet.cell(row, LOG_ID_COL).value != None):
        logId     = sheet.cell(row, LOG_ID_COL).value
        logName   = sheet.cell(row, LOG_NAME_COL).value
        totalSize = sheet.cell(row, TOTAL_SIZE_COL).value
        plf       = PayloadFormat(logId[:6].lower(), logName, totalSize)
        
        tmp_totalSize = totalSize
        row = row + 1
        while tmp_totalSize > 0:
          fieldName = sheet.cell(row, FIELD_NAME_COL).value
          fieldSize = sheet.cell(row, FIELD_SIZE_COL).value
          FD = FieldData(fieldName, fieldSize)
          plf.fieldData.append(FD)
          tmp_totalSize = tmp_totalSize - fieldSize
          row = row + 1
          if DEBUG_LOG:
            print("   %s, %d" % (FD.fieldName, FD.fieldSize))
          
          formatTbl.append(plf)
      row = row + 1

    step += 1
    PeripheralTool.PrintProgressBar(step, TOTAL_SHEET)
    
  if DEBUG_LOG:
    for plf in formatTbl:
      print("    LogId:%s, LogName:%s, TotalSize:%d" % (plf.logId, plf.logName, plf.totalSize))
      for fd in plf.fieldData:
        print("        %s, %d" % (fd.fieldName, fd.fieldSize))

  return formatTbl

# ======================================================================================
#   Decode TraceLog 
# ======================================================================================
def Decode(fileName):
  file = path.origin + '/' + fileName + '/TraceLog_RawBin.txt'
  
  if os.path.isfile(file):
    print("====================================")
    print(color.YELLOW + "Start Decode Tracelog ..." + color.END)
    
    # Parse Excel
    formatTbl = ParserExcel()

    # Decode Raw Bin
    hexRawData = ParseRawBin(file)
    
    # Generate Result
    GenerateResult(hexRawData, formatTbl)
  
  return