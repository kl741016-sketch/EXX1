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

#=============================================================================
#   Global Variable
#=============================================================================

WLL_PARESR_LINE   = 256           
WLL_START_ROW     = 3
WLL_END_ROW       = 74
WLL_CONTENT_COL   = 4
WLL_SIZE_COL      = 5  
WLL_POS_ROW       = 5
WLL_FWVERSION_ROW = 7

#=============================================================================
#   Class
#=============================================================================

class wllInfo:
  outputFile = ""
  signature  = "aabbccdd"

#=============================================================================
#   Parse Raw Data
#=============================================================================
def ParseRawData(data, sheetName):
  
  #Read WLL format excel
  wb_raw    = load_workbook(excelPath.WORKLOADLOG, read_only=True, data_only=True)
  sheet_raw = wb_raw["WorkLoadData Format"]

  #Write WLL decode excel
  wb_decode    = load_workbook(wllInfo.outputFile, data_only=True)
  sheet_decode = wb_decode[sheetName]
  sheet_decode['A1'].value = 'Content'
  sheet_decode['B1'].value = 'Size'

  #Copy Format spec to Output Excel
  for rowIdx in range(WLL_START_ROW, WLL_END_ROW):
    sheet_decode.cell((rowIdx - 1), 1).value = sheet_raw.cell(row=rowIdx, column=WLL_CONTENT_COL).value
    sheet_decode.cell((rowIdx - 1), 2).value = sheet_raw.cell(row=rowIdx, column=WLL_SIZE_COL).value

  wb_decode.save(wllInfo.outputFile)
  print(color.BOLD + "Parse Raw Data..." + color.END)
  
  #Process Raw Data
  totalWll   = len(data) // 4096
  dataCol    = 3
  startIdx   = 0
  for numTimes in range(totalWll):
    for rowIdx in range(WLL_START_ROW, WLL_END_ROW):
      decodeData = [] 
      size = int(sheet_raw.cell(row=rowIdx, column=WLL_SIZE_COL).value)
      rsvd = sheet_raw.cell(row=rowIdx, column=WLL_CONTENT_COL).value
      
      if (size > 4) and (rowIdx > WLL_FWVERSION_ROW):
        if (rsvd == "Reserved"):
          tempData   = ''.join(["{:>02x}".format(item) for item in reversed(data[startIdx:startIdx + size])])
          startIdx  += size
          decodeData.append(tempData)
        else:
          if (size == 8):
            tempData   = ''.join(["{:>02x}".format(item) for item in reversed(data[startIdx:startIdx + 4])])
            tempData1  = ''.join(["{:>02x}".format(item) for item in reversed(data[startIdx + 4:startIdx + 8])])
            startIdx  += size
            decodeData.append(tempData1)
            decodeData.append(tempData)
          else:
            for groupIdx in range(size // 4):
              tempData   = ''.join(["{:>02x}".format(item) for item in reversed(data[startIdx:startIdx + 4])])
              startIdx  += 4
              decodeData.append(tempData)  
      else:
        if (rowIdx == WLL_POS_ROW) or (rowIdx == (WLL_POS_ROW + 1)):
          tempData    = ''.join(["{:>02x}".format(item) for item in reversed(data[startIdx:startIdx + (size // 2)])])
          tempData1   = ''.join(["{:>02x}".format(item) for item in reversed(data[startIdx + (size // 2):startIdx + size])])
          decodeData.append(tempData1)
          
        elif (rowIdx == WLL_FWVERSION_ROW):
          tempData = ''.join(["{:>02x}".format(item) for item in data[startIdx:startIdx + size]])
          tempData = tempData.strip( '0' )
          if ((len(tempData) % 2) != 0):
            tempData = tempData + "0"
          try:
            tempData = bytearray.fromhex(tempData).decode()
          except:
            tempData = "Decode Error"
        else:
          tempData = ''.join(["{:>02x}".format(item) for item in reversed(data[startIdx:startIdx + size])])
        
        startIdx += size
        decodeData.append(tempData)

      sheet_decode.cell((rowIdx - 1), dataCol).value = str(decodeData)

    dataCol +=1
    if (totalWll == 1):
      PeripheralTool.PrintProgressBar(1, 1)
    else:
      PeripheralTool.PrintProgressBar(numTimes, totalWll - 1)
  
  wb_decode.save(wllInfo.outputFile)

#=============================================================================
#   Process WorkLoadLog Raw Bin
#=============================================================================
def ProcessRawBin(fileName):
  hexRawData = []
  if os.path.isfile(fileName):
    
    # Parse WLL Bin File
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
          strSign        = ''.join(["{:>02x}".format(item) for item in reversed(hexItem[:4])])
          pageDecodeLineCnt = 0

          if strSign == wllInfo.signature:						
            headerCheck = False
          else:
            break
        
        lineIdx           = lineIdx + 1
        pageDecodeLineCnt = pageDecodeLineCnt + 1
        hexRawData.extend(hexItem)	            

        if pageDecodeLineCnt >= WLL_PARESR_LINE:
          headerCheck = True
        
    file.close() 

  return hexRawData

#=============================================================================
#   Decode WorkLoadLog
#=============================================================================
def CreateExcel():
  print("====================================")
  print(color.BOLD + "Create WLL Excel..." + color.END)

  #Create New Excel
  wb = Workbook()

  #Get First Sheet
  sheet = wb.worksheets[0]

  sheet.title = "WLL in Dram"

  #Create second sheet
  wb.create_sheet("WLL in Nand")

  wb.save("WorkLoadLog_Decode.xlsx")

  os.system('mv WorkLoadLog_Decode.xlsx ' + path.result)

#=============================================================================
#   Decode WorkLoadLog
#=============================================================================
def Decode(fileName):
  darmFile = path.origin + '/' + fileName + '/WllDram_RawBin.txt'
  nandFile = path.origin + '/' + fileName + '/WllNand_RawBin.txt'
  
  # Check Raw Bin
  if os.path.isfile(darmFile) or os.path.isfile(nandFile):
    wllInfo.outputFile = path.result + '/WorkLoadLog_Decode.xlsx'
    
    if os.path.isfile(wllInfo.outputFile):
      os.remove(wllInfo.outputFile)
    
    # Create Excel
    CreateExcel()
    
    # Process Raw Bin (WLL in DRAM)
    rawData = ProcessRawBin(darmFile)
    
    if (len(rawData) > 0):
      print("--------------------------------------")
      print(color.YELLOW + "Start Decode WLL (Latest 16 hours) ..." + color.END)
      ParseRawData(rawData, "WLL in Dram")
    
    # Process Raw Bin (WLL in NAND)
    rawData = ProcessRawBin(nandFile)
    
    if (len(rawData) > 0):
      print("--------------------------------------")
      print(color.YELLOW + "Start Decode WLL (All in NAND) ..." + color.END)
      ParseRawData(rawData, "WLL in Nand")
    
    print("See output file: " + color.UNDERLINE +  wllInfo.outputFile + color.END)

  return