from openpyxl import load_workbook, Workbook
from io import open
import struct
import os
import sys

DEBUG_EXCEL_PARSER_FAIL = False

TRACELOG_EXCEL_FILENAME = "FX1_SRS_TraceLog.xlsx"
TRACELOG_INPUT_FILENAME = "Tracelog_RawBin.txt"
TRACELOG_OUTPUT_FILENAME = "Tracelog_Decoded.txt" 

LOG_ID_COL   = 2
LOG_NAME_COL = 3
TOTAL_SIZE_COL = 5
FIELD_NAME_COL = 4 
FIELD_SIZE_COL = 5

RECORD_HEADER_SIZE = 16
PAGE_SIZE = 16384
PAGE_PARSER_LINE = 1024		# 16384 / 4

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
	def __init__(self, strSocGlobalTimer, cpuId, slotId, logId, logLen):
	    self.strSocGlobalTimer = strSocGlobalTimer
	    self.cpuId = cpuId
	    self.slotId = slotId
	    self.logId = logId
	    self.logLen = logLen
	    self.logContent = []	

	def __eq__(self, other): 
		if not isinstance(other, DecodedTracelog):
			# don't attempt to compare against unrelated types
			return NotImplemented

		return (self.strSocGlobalTimer == other.strSocGlobalTimer and 
			   self.cpuId == other.cpuId and 
			   self.slotId == other.slotId and
		       self.logId == other.logId and
		       self.logLen == other.logLen)

def parserExcel():
	print("Start Parser Excel ...")
	formatTbl = []
	wb = load_workbook(TRACELOG_EXCEL_FILENAME, read_only=True, data_only=True)		

	for sheet_name in wb.sheetnames[6:]:
		sheet = wb[sheet_name]

		if DEBUG_EXCEL_PARSER_FAIL:
			print(sheet.title)						

		row = 2
		while row < sheet.max_row + 1:										
			if sheet.cell(row, LOG_ID_COL).value != None:
				logId = sheet.cell(row, LOG_ID_COL).value
				logName = sheet.cell(row, LOG_NAME_COL).value
				totalSize = sheet.cell(row, TOTAL_SIZE_COL).value
				plf = PayloadFormat(logId[:6].lower(), logName, totalSize)

				if DEBUG_EXCEL_PARSER_FAIL:
					print(row)

				tmp_totalSize = totalSize						
				row = row + 1				
				while tmp_totalSize > 0:					
					fieldName = sheet.cell(row, FIELD_NAME_COL).value
					fieldSize = sheet.cell(row, FIELD_SIZE_COL).value
					FD = FieldData(fieldName, fieldSize)
					plf.fieldData.append(FD)
					tmp_totalSize = tmp_totalSize - fieldSize					
					row = row + 1
					#print("   %s, %d" % (FD.fieldName, FD.fieldSize))											
				
				formatTbl.append(plf)

			row = row + 1

	if 0:							
		for plf in formatTbl:
			print("    LogId:%s, LogName:%s, TotalSize:%d" % (plf.logId, plf.logName, plf.totalSize))
			for fd in plf.fieldData:
				print("        %s, %d" % (fd.fieldName, fd.fieldSize))

	print("Done")		
	return formatTbl

def parserTraceLogRawData(gFormatTbl, hexData, fout):	
	output_log = []
	cpuId = hexData[1] - 0x30
	slotId = hexData[0] - 0x30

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
	currIdx = 16							
	rcdHeaderSz = 16					
	numRecordIdx = 0		

	while (numRecordIdx < numRecord) and (currIdx < len(hexData)):

		numRecordIdx = numRecordIdx + 1
		rcdHeader = hexData[currIdx : (currIdx + rcdHeaderSz)]

		strSocGlobalTimer = ''.join(["{:>02x}".format(item) for item in reversed(rcdHeader[:8])])
		strLogId = '0x' + ''.join(["{:>02x}".format(item) for item in reversed(rcdHeader[8:10])])
		strLogLen = '0x' + ''.join(["{:>02x}".format(item) for item in reversed(rcdHeader[10:12])])						
		
		#fout.write('%s : CPU %d, Slot %d, LogId:0x%s, Len:0x%s' % (strSocGlobalTimer, cpuId, slotId, strLogId, strLogLen) + ', ')						
		#print('%s : CPU %d, Slot %d, LogId:0x%s, Len:0x%s' % (strSocGlobalTimer, cpuId, slotId, strLogId, strLogLen), end=", ")						
		DecodedLog = DecodedTracelog(strSocGlobalTimer, cpuId, slotId, strLogId, strLogLen)

		rcdLen = (rcdHeader[11] << 8) | rcdHeader[10]
		recordPayload = hexData[(currIdx + RECORD_HEADER_SIZE) : (currIdx + rcdLen)]
						
		for plf in gFormatTbl:
			if plf.logId == strLogId:
				if plf.totalSize == (rcdLen - RECORD_HEADER_SIZE):
					pyIdx = 0
					for x in plf.fieldData:
						#fout.write(x.fieldName + ':0x' + ''.join(["{:>02x}".format(item) for item in reversed(recordPayload[pyIdx : (pyIdx + x.fieldSize)])]) + ', ')																	
						#print(x.fieldName + ':0x' + ''.join(["{:>02x}".format(item) for item in reversed(recordPayload[pyIdx : (pyIdx + x.fieldSize)])]), end=", ")
						DecodedLog.logContent.append(x.fieldName + ':0x' + ''.join(["{:>02x}".format(item) for item in reversed(recordPayload[pyIdx : (pyIdx + x.fieldSize)])]))
						pyIdx = pyIdx + x.fieldSize									

					#fout.write('\n')
					#print()
					break
				else:
					fout.write("Decode Error!!! recordLength:%d, should be %d, please update Excel tracelog format\n" % (rcdLen-16, plf.totalSize))
					fout.write("Raw: " + ''.join(["{:>02x} ".format(item) for item in (hexData[currIdx:currIdx+rcdLen])]) + "\n")					

					print("Decode Error!!! recordLength:%d, should be %d, please update Excel tracelog format\n" % (rcdLen-16, plf.totalSize))
					print("Raw: " + ''.join(["{:>02x} ".format(item) for item in (hexData[currIdx:currIdx+rcdLen])]))
					break
		else:						
			fout.write("Decode Error!!! LogID:%s Not Found !!!\n" % (strLogId))							
			fout.write("Raw:\n" + ''.join(["{:>02X} ".format(item) for item in (hexData[currIdx:currIdx+rcdLen])]))
			fout.write("\nDump entire page Raw:\n" + ''.join(["{:>02X} ".format(item) for item in (hexData)]) + "\n")

			print("Decode Error!!! LogID:%s Not Found !!!\n" % (strLogId))							
			print("Raw:\n" + ''.join(["{:>02X} ".format(item) for item in (hexData[currIdx:currIdx+rcdLen])]))						
			print("Dump entire page Raw:\n" + ''.join(["{:>02X} ".format(item) for item in (hexData)]))
			break

		output_log.append(DecodedLog)
		currIdx = currIdx + rcdLen		

	return output_log

#=============================================================================
#   Python main
#=============================================================================
def py_main(argc, argv):

	gFormatTbl = parserExcel()

	# ------------ Decode Tracelog Bin/Txt File ------------	
	print("Start Decode Tracelog ...")

	hexRawData = []	
	with open(TRACELOG_INPUT_FILENAME, "r") as file:   
		
		lineIdx = 0
		pageDecodeLineCnt = 0
		headerCheck = True
		lines = file.readlines()

		while lineIdx < len(lines):
			line = lines[lineIdx].split('"')
			strItem = line[0].split()
			strItem.pop(0)
			hexItem = [int(x, 16) for x in strItem]

			if headerCheck:
				strSignature      = ''.join(chr(item) for item in hexItem[:4])
				pageDecodeLineCnt = 0

				if strSignature not in signatureList:						
					headerCheck = True
					lineIdx = lineIdx + PAGE_PARSER_LINE						
					continue
				else:
					headerCheck = False
            
			lineIdx = lineIdx + 1
			pageDecodeLineCnt = pageDecodeLineCnt + 1
			hexRawData.extend(hexItem)	            

			if pageDecodeLineCnt >= PAGE_PARSER_LINE:
				headerCheck = True
				
	#print(hexRawData)
	#print(len(hexRawData))

	OUTPUT_LOG = []

	with open(TRACELOG_OUTPUT_FILENAME, 'w') as fout:

		currOffset = 0
		while currOffset < len(hexRawData):    # 10 CPU * 2 slot * 3 page window						
			hexData = hexRawData[currOffset : (currOffset + PAGE_SIZE)]			
			currOffset = currOffset + PAGE_SIZE
			output_log = parserTraceLogRawData(gFormatTbl, hexData, fout)
			if output_log is not None:				
				OUTPUT_LOG.extend(output_log)					

    	# ------------ Print Output to file ------------    	
		OUTPUT_LOG = sorted(OUTPUT_LOG, key=lambda DecodedTracelog: (DecodedTracelog.strSocGlobalTimer))
		#OUTPUT_LOG = sorted(OUTPUT_LOG, key=lambda DecodedTracelog: (DecodedTracelog.slotId, DecodedTracelog.strSocGlobalTimer))			
		
		fout.write("\nSorted by SocGlobalTimer ==============================================\n")
		last_x = DecodedTracelog(0, 0, 0, 0, 0)
		for x in OUTPUT_LOG:
			if last_x == x:						
				continue
			fout.write("%s : CPU %d, Slot %d, LogId:%s, Len:%s, %s\n" % (x.strSocGlobalTimer, x.cpuId, x.slotId, x.logId, x.logLen, x.logContent))						
			last_x = x


	print("Done")
	print("%s is generated" % (TRACELOG_OUTPUT_FILENAME))

#=============================================================================
#   main
#=============================================================================
if __name__ == "__main__":
    py_main(len(sys.argv), sys.argv)

