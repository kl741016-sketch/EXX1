# Please execute 'pip install openpyxl' first
from openpyxl import load_workbook, Workbook
from io import open
import struct
import os
import sys

print('Usage: python %s XXXX.xlsx\n' % sys.argv[0])
if (len(sys.argv) < 2):
    print('Program exits due to lack of parameter.')
    os._exit(0)
else:
    InputFileName = sys.argv[1].split('.')[0]
    InputFileExt = sys.argv[1].split('.')[1]
    if (InputFileExt != 'xlsx'):
        print('Program exits due to file extension type not xlsx.')
        os._exit(0)

# Read excel file
wb = load_workbook(InputFileName + '.xlsx')
ws = wb.active
m_row = ws.max_row
h_row = 5

# Parse Header data
header = {}
header['signature'] = 0xa5b55b5a
header['name'] = bytes(str(ws.cell(row=1, column=3).value).encode('utf-8'))
header['vender'] = bytes(str(ws.cell(row=2, column=3).value).encode('utf-8'))
header['type'] = bytes(str(ws.cell(row=3, column=3).value).encode('utf-8'))
header['size'] = int(ws.cell(row=4, column=3).value)
header['freq'] = int(ws.cell(row=5, column=3).value)
header['resv'] = 0
header['len'] = m_row - h_row
header['checksum'] = 0

# Parse DDR Parameter data
ddr_list = []
for i in range(h_row + 1, m_row + 1):
    #print('number=%d' % i)
    reg_addr_str = str(ws.cell(row=i, column=2).value)
    if reg_addr_str.startswith('0x'):
        reg_addr_int = int(reg_addr_str, 16)
    else:
        reg_addr_int = int(reg_addr_str, 0)

    reg_data_str = str(ws.cell(row=i, column=3).value)
    if reg_data_str == '0x0':
        reg_data_int = 0
    elif reg_data_str.startswith('0x'):
        reg_data_int = int(reg_data_str, 16)
    else:
        reg_data_int = int(reg_data_str, 0)

    reg_action_str = str(ws.cell(row=i, column=4).value)
    if reg_action_str == '0x0':
        reg_action_int = 0
    elif reg_action_str.startswith('0x'):
        reg_action_int = int(reg_action_str, 16)
    else:
        reg_action_int = int(reg_action_str, 0)
    ddr_list += [reg_action_int] + [reg_addr_int] + [reg_data_int]


def write_to_bin():
    with open(InputFileName + '.bin', 'wb') as fout:
        bytes = struct.pack('<I16s8s16s5I', header['signature'], header['name'], header['type'], header['vender'],
                            header['size'], header['freq'], header['resv'], header['len'], header['checksum'])
        fout.write(bytes)
        num = 1
        for i in ddr_list:
            if num % 3 == 1:
                item = struct.pack('<B', i)
                fout.write(item)
            else:
                item = struct.pack('<I', i)
                fout.write(item)
            num +=1

write_to_bin()

#calculate the checksum
checksum_total = 0
with open(InputFileName + '.bin', 'rb') as fin:
    data = fin.read(1)
#    num = 1
#    while data:
#        if num % 3 == 1:
#            number = struct.unpack("<B", data)[0]
#            print('number=0x%x' %number)
#            checksum_total += number
#            print('checksum_total=', checksum_total)
#            data = fin.read(4)

#        else:
#            number = struct.unpack("<I", data)[0]
#            print('number=0x%x' %number)
#            checksum_total += number
#            print('checksum_total=', checksum_total)
#            if num % 3 == 0:
#                data = fin.read(1)
#            else:
#                data = fin.read(4)
#        num +=1
    while data:
        number = struct.unpack("<B", data)[0]
        #print('number=%d' % number)
        checksum_total += number
        data = fin.read(1)
header['checksum'] = checksum_total & 0xFFFFFFFF

# Write to binary file with correct checksum
write_to_bin()


#==========================================================================
# Generate C code from binary file
#==========================================================================

#===================== 1 byte C code =============================
if 1:
    with open(InputFileName + '.bin', 'rb') as fin:
        data = fin.read()

    newLine = 0

    with open(InputFileName + '.c', 'w') as fout:

        fout.write("/*\n")
        fout.write("  **********************************************************\n")
        fout.write("   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.\n")
        fout.write("   Confidential.\n")
        fout.write("  **********************************************************\n")
        fout.write("*/\n\n")

        fout.write("#include \"CharIo.h\"\n\nconst uint8_t DDR_Config[] = {\n");

        for i in range(0, len(data)):
            #print(i)

            if newLine !=0 and newLine % 15 == 0:            
                #print("")    
                fout.write("\n")    
            
            hexadecimal_result = format(data[i],"02X")

            if i + 1 >= len(data):
                hexadecimal_result = "0x" + hexadecimal_result
            else:
                hexadecimal_result = "0x" + hexadecimal_result + ", "

            #print(hexadecimal_result, end='')    
            fout.write(hexadecimal_result)        

            newLine += 1
        
        fout.write(" };\n")    

#===================== 4 byte C code =============================
if 0:
    with open(InputFileName + '.bin', 'rb') as fin:
        data = fin.read()

    for i in range( (4-(len(data) % 4)) ):
        data += bytes([0])

    newLine = 0

    with open(InputFileName + '_4byte.c', 'w') as fout:

        fout.write("/*\n")
        fout.write("  **********************************************************\n")
        fout.write("   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.\n")
        fout.write("   Confidential.\n")
        fout.write("  **********************************************************\n")
        fout.write("*/\n\n")

        fout.write("#include \"CharIo.h\"\n\nconst uint32_t DDR_Config[] = {\n");

        for i in range(0, len(data), 4):
            #print(i)

            if newLine !=0 and newLine % 4 == 0:            
                #print("")    
                fout.write("\n")    

            #dwData = data[i] << 24 | data[i+1] << 16 | data[i+2] << 8 | data[i+3]    
            dwData = data[i+3] << 24 | data[i+2] << 16 | data[i+1] << 8 | data[i]    
            hexadecimal_result = format(dwData,"08X")

            if i+4 >= len(data):
                hexadecimal_result = "0x" + hexadecimal_result
            else:
                hexadecimal_result = "0x" + hexadecimal_result + ", "

            #print(hexadecimal_result, end='')    
            fout.write(hexadecimal_result)        

            newLine += 1
        
        fout.write(" };\n")
os.remove(InputFileName + '.bin')
print('See output file: %s.c' % InputFileName)
print('Finished.\n')
