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

# =====================================================================================
#  ______   _______  ______            _______   _________ _______  _______  _
# (  __  \ (  ____ \(  ___ \ |\     /|(  ____ \  \__   __/(  ___  )(  ___  )( \
# | (  \  )| (    \/| (   ) )| )   ( || (    \/     ) (   | (   ) || (   ) || (
# | |   ) || (__    | (__/ / | |   | || |           | |   | |   | || |   | || |
# | |   | ||  __)   |  __ (  | |   | || | ____      | |   | |   | || |   | || |
# | |   ) || (      | (  \ \ | |   | || | \_  )     | |   | |   | || |   | || |
# | (__/  )| (____/\| )___) )| (___) || (___) |     | |   | (___) || (___) || (____/\
# (______/ (_______/|/ \___/ (_______)(_______)     )_(   (_______)(_______)(_______/
#
# =====================================================================================

# Please execute 'pip install openpyxl' first
from io import open
import struct
import os
import sys
import shutil
import PeripheralTool
import MiniDump
import TraceLog
import WorkLoadLog
from PeripheralTool import color

#=============================================================================
#   Debug dump usage
#=============================================================================
def Usage():
  
  print("<< SSSTC decode debug dump binary data tool >>")
  print(color.YELLOW + 'Please execute pip install openpyxl first' + color.END)
  print(color.RED + 'Usage: python3 main.py [folder name]' + color.END)
  
  return
#=============================================================================
#  main function
#=============================================================================
def py_main(argc, argv):
  
  # Check Beforehand
  if (argc < 2):
    Usage()
    return
  else:
    if not os.path.isdir(argv[1]):
      print(color.RED + "Can Not Find This Folder !!!!" + color.END)
      return
  
  # Process Files
  PeripheralTool.ProcessReferenceFiles(argv[1])
  
  # Decode Mini Dump
  MiniDump.Decode(argv[1])
  
  # Decode Full Dump
  
  # Decode TraceLog    
  TraceLog.Decode(argv[1])
  
  # Decode WLL
  WorkLoadLog.Decode(argv[1])
  
  # Remove __pycache__
  # if os.path.isdir("__pycache__"):
  #   os.system("rm -r __pycache__")
  


#=============================================================================
#   main
#=============================================================================
if __name__ == "__main__":
  py_main(len(sys.argv), sys.argv)