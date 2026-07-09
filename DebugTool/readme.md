# [Operating environment and tools]
  - Operating system
    - `Ubuntu 16.04` or higher version

  - Tools
    - Python version: 3

      - Openpyxl: Please execute `sudo apt-get install python3-openpyxl`

    - GCC

      - Please execute `sudo apt install build-essential`
    
    - Bash version: 4 or higher version
    
    - Excel dump data format
      
      - Please reference **SSSTC_MiniDump.xlsx**, **SSSTC_FullDump.xlsx** and **FX1_SRS_TraceLog.xlsx** in Spec folder

# [How to use]
  1. Use the script in **DebugTool** folder to retrieve dump data
      - Usage: 
        - $ bash FX1_GetDebugData.sh         
    
        **Notice: Need to review the BASE offset in Telemetry format spec**
  
  2. Manual Decoding Dumped Data (Choose `N` in "Do you want to decode (Y/N):")    
  
      **Notice: Need to move the "Serial Number" folder to the "Decoder" folder** 
      - Usage: 
          - $ python3 DebugDumpTool.py [Folder Name]

# [Output Files]
  1. RawData folder
      - Mini Dump    : MiniDump_RawBin.txt (0 ~ 1)
      - Trace Log    : TraceLog_RawBin.txt
      - Work Load Log: WllDram_RawBin.txt, WllNand_RawBin.txt

  2. DecodeResult folder
      - Mini Dump    : MiniDump.txt (0 ~ 1)
      - Trace Log    : Tracelog_Decoded.txt 
      - Work Load Log: WorkLoadLog_Decode.xlsx

# [Terminal Sample]
  1. Device Menu

      ```
      ************************************************
                      SSSTC @2024
              Debug Data Decoding Tool v1.0
      ************************************************

      Command line: EJ5_GetDebugData.sh 

      KIOXIA drives detected: 1

      FX1
      ===
            Device       SN                   Model                          Capacity         FW Rev
            ------------ -------------------- ------------------------------ ---------------- --------
        0:  /dev/nvme0   KFX123456789         EJ5-2W3840P                    SAMPLE 7.68 TB   1RZA50A0

      Extering x or X will exit script

      Make selection:

  2. Support Command Menu
      ```
          Cmd Usage:
              all   : Get All Debug Data
                0   : Get Mini Dump Data
                1   : Get Trace Log Data
                2   : Get Work Load Log (Latest 16 hours)
                3   : Get Work Load Log (Full Nand)

          Cmd selection:
      ``````
      **Usage: enter commands you want -> ex. Cmd selection:`0` `1` (It will execute `Get Mini Dump Data` and `Get Trace Log Data` cmd)**

  3. Check if need to decode Raw Datas
      ```
        Do you want to decode (Y/N):
      ``````  
        - Enter `Y` or `y`: Auto decoding the raw data  