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

import os
import sys
import time

# =====================================================================================
#   All Class
# =====================================================================================
# ======== Color =============
class color:
    PURPLE    = '\033[95m'
    CYAN      = '\033[96m'
    DARKCYAN  = '\033[36m'
    BLUE      = '\033[94m'
    GREEN     = '\033[92m'
    DARKGREEN = '\033[32m'
    YELLOW    = '\033[93m'
    RED       = '\033[91m'
    BOLD      = '\033[1m'
    UNDERLINE = '\033[4m'
    END       = '\033[0m'

# ======== File Path =============
class path:
    origin      = ""
    spec        = ""
    result      = ""
    code        = ""
    oFile       = ""

class excelPath:
    MINIDUMP    = ""
    FULLDUMP    = ""
    TRACELOG    = ""
    WORKLOADLOG = ""

# ======================================================================================
#   Print Progress Bar 
# ======================================================================================
def PrintProgressBar(iteration, total, length=50):
    percent       = f"{100 * (iteration / float(total)):.1f}"
    filled_length = int(length * iteration // total)
    bar           = '▇' * filled_length + '-' * (length - filled_length)
    print(f'\rProgress: |{bar}| {percent}% Complete', end='\r')
    
    if iteration == total:
        print()
        
# ======================================================================================
#   Process file 
# ======================================================================================
def ProcessReferenceFiles(fileName):
    
    # Find Spec, Code and Output Files path
    projectPath = os.getcwd()
    path.origin = projectPath
    path.spec   = projectPath
    path.result = projectPath + "/DecodeResult"
    path.code   = projectPath + "/Decoder/DecodeMsg.c"
    path.oFile  = projectPath + "/Decoder/DecodeMsg"
    
    # Remove old decode result folder
    if os.path.isdir(path.result):
        os.system('sudo rm -r ' + path.result)

    # Create Result Folder
    os.mkdir(path.result)
    
    # Check exceute path
    if path.origin.find("Decoder") >= 0:
        serialNum   = fileName
        path.oFile  = path.origin + "/DecodeMsg"
        path.spec   = path.spec.replace("Decoder", "Spec")
        path.result = path.result + "/" + serialNum
        os.system('gcc DecodeMsg.c -o DecodeMsg')
    
    else:
        serialNum   = fileName.split('/')[2]
        path.spec   = path.spec + "/Spec"
        path.result = path.result + "/" + serialNum
        os.system('gcc ' + path.code + ' -o ' + path.oFile)
    
    os.system('chmod +x ' + path.oFile)
    print("Serial Number:" + serialNum)
    
    # Excel File Path
    excelPath.MINIDUMP    = path.spec + '/EJ5_MiniDump.xlsx'
    excelPath.FULLDUMP    = path.spec + '/EJ5_FullDump.xlsx'
    excelPath.TRACELOG    = path.spec + '/EJ5_TraceLog.xlsx'
    excelPath.WORKLOADLOG = path.spec + '/EJ5_WorkLoadLog.xlsx' 
    
    # Create Serial Number Folder
    if not os.path.isdir(path.result):
        os.mkdir(path.result)
        
    print(color.BLUE + "Start to decode...." + color.END)
    
    return

# ======================================================================================
#   Convert Micro Seconds to Time Stamp
# ======================================================================================
def ConvertMicroSec(microseconds): 
    
    # Convert to seconds
    total_seconds = microseconds / 1000000
    
    # Convert to hours
    hours = int(total_seconds // 3600)

    # Calculate remain seconds
    remaining_seconds = total_seconds % 3600

    # Convert to minutes
    minutes = int(remaining_seconds // 60)

    # Calculate remain seconds
    remaining_seconds  = remaining_seconds % 60
    fractional_seconds = remaining_seconds - int(remaining_seconds)
    seconds            = int(remaining_seconds)
    milliseconds       = int(fractional_seconds  * 1000)
    microseconds       = int((fractional_seconds * 1000000) % 1000)
    
    timestamp = str(hours) + "hrs:" + str(minutes) + "min:" + str(seconds) + "s:" + str(milliseconds) + "ms:" + str(microseconds) + "us"
	
    return timestamp
