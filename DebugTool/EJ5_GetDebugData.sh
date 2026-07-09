#!/bin/bash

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

ver="v1.0"

# Save command line
commandLine="$0 $@"

YES="Yes"
NO="No"
PROMPT="Prompt"
ALL="ALL"
REGEX_ALL=[aA][lL][lL]
cmdList=""
MINIDUMP="0"
# FULLDUMP="1"
TRACELOG="1"
WLLDRAM="2"
WLLNAND="3"

#Reference Spec
MINIDUMPSIZE=1048576
FULLDUMPSIZE=104857600
TRACELOGSIZE=89063424
WLLDRAMSIZE=65536
WLLNANDSIZE=179404800
MINIDUMPSTART=34304
FULLDUMPSTART=1082880
TRACELOGSTART=84480
WLLDRAMSTART=18944
WLLNANDSTART=89147904


FX1="FX1"
SSSTC="SSSTC"
EJ5="EJ5"

declare -a ssstcDrives
declare -A ssstcSN
declare -a fx1Menu
declare -a supCmdList=("0" "1" "2" "3")


LOG_FILE_NAME="DEBUG.log"
debugLogFile="./$LOG_FILE_NAME"
logFile=$debugLogFile

### Define colors
# Reset
COLOR_OFF='\033[0m'        # Text Reset

# Regular Colors
BLACK='\033[0;30m'        # Black
RED='\033[0;31m'          # Red
GREEN='\033[0;32m'        # Green
YELLOW='\033[0;33m'       # Yellow
BLUE='\033[0;34m'         # Blue
PURPLE='\033[0;35m'       # Purple
CYAN='\033[0;36m'         # Cyan
WHITE='\033[0;37m'        # White

# High Intensity
I_BLACK='\033[0;90m'       # Black
I_RED='\033[0;91m'         # Red
I_GREEN='\033[0;92m'       # Green
I_YELLOW='\033[0;93m'      # Yellow
I_BLUE='\033[0;94m'        # Blue
I_PURPLE='\033[0;95m'      # Purple
I_CYAN='\033[0;96m'        # Cyan
I_WHITE='\033[0;97m'       # White

###########################
# LOG 
###########################
color_log()
{
    local string=$1
    local color=$2

    # Note colorizing should only happen on the screen
    echo -e "$color$string" $COLOR_OFF
    echo          "$string" >> $logFile
}

normal_log()
{
    color_log "$1" "$COLOR_OFF"
}

yellow_log()
{
    color_log "$1" "$I_YELLOW"
}

error_and_exit()
{
    color_log
    color_log "*** ERROR: $1" "$RED"
    color_log "*** ABORTING"  "$RED"

    exit
}

yellow_prompt()
{
    local string=$1

    # To screen with no carriage return
    echo
    echo -en "$I_YELLOW$string" $COLOR_OFF

    echo                        >> $logFile
    echo              "$string" >> $logFile
}

error_no_exit()
{
    color_log "*** ERROR: $1" "$RED"
}

info_no_exit()
{
    color_log "*** INFO: $1" "$I_YELLOW"
}

blue_log()
{
    color_log "$1" "$I_BLUE"
}

green_prompt()
{
    local string=$1

    # To screen with no carriage return
    echo
    echo -en "$I_GREEN$string" $COLOR_OFF

    echo                        >> $logFile
    echo              "$string" >> $logFile
}

blue_echo()
{
    local string=$1

    # Does not go to log file
    echo -e "$I_BLUE$string" $COLOR_OFF
}
###########################
# show menu log
###########################
show_program_header()
{
    normal_log
    normal_log "************************************************"
    normal_log "                 SSSTC @2024"
    normal_log "         Debug Data Decoding Tool $ver"
    normal_log "************************************************"
    normal_log
    normal_log "Command line: $commandLine"
}

show_CmdUsage()
{
    normal_log
    normal_log     "Cmd Usage:"
    normal_log     "<<Get Debug Data>>"
    normal_log     "     all  : Get All Debug Data"
    normal_log     "      0   : Get Mini Dump Data"
    # normal_log     "      1   : Get Full Dump Data"
    normal_log     "      1   : Get Trace Log Data"
    normal_log     "      2   : Get Work Load Log (Latest 16 hours)"
    normal_log     "      3   : Get Work Load Log (Full Nand)"
}

show_time_stamps()
{
    normal_log
    normal_log "Start time: $startTimeStamp"
    normal_log "Stop  time: $stopTimeStamp"
}
###########################
# show_product_menu
###########################
show_product_menu()
{
    local productString=$1
    shift
    local driveArray=("$@")

    local driveCount=${#driveArray[@]}

    if [[ $driveCount -gt 0 ]]
    then
        # Show menu section
        normal_log
        normal_log "$productString"
        normal_log "==="

        normal_log "$menuHeader1"
        normal_log "$menuHeader2"
        for (( i=0; i<$driveCount; i++ ))
        do
            thisDriveInfo=${driveArray[$i]}
            normal_log "$thisDriveInfo"
        done
    fi
}

###########################
# get_value_from_line
###########################
get_value_from_line()
{
    local line="$1"

    # Value is everything after the colon (:)
    value=`echo "$line" | awk 'END { x=index($0, ":"); printf(substr($0,x+1)) }'`

    # Clean-up
    # Remove              trailing spaces   leading spaces
    value=$(echo $value | sed "s/ ?$//"   | sed "s/^ *$//")
}

###########################
# get_drive_data
###########################
# This routine will set global variables that are used in rest of program
get_drive_data()
{
    drive=$1

    local line=""
    local nvmeCommand=""

    local modelMatch='mn\s*:'
    local serialMatch='sn\s*:'
    local firmwareMatch='fr\s*:'
    local ssidMatch='ssvid\s*:'
    local capacityMatch='tnvmcap\s*:'
    local tempFile="./.tmp.txt"

    nvmeCommand="sudo nvme id-ctrl -H $drive"

    # Run the command to create tempFile for this drive
    `$nvmeCommand > $tempFile`

    # Now pull drive information from tempFile
    line=`cat $tempFile | grep "$modelMatch"`
    get_value_from_line "$line"
    model="$value"

    line=`cat $tempFile | grep "$serialMatch"`
    get_value_from_line "$line"
    serialNumber="$value"

    line=`cat $tempFile | grep "$firmwareMatch"`
    get_value_from_line "$line"
    firmware="$value"

    line=`cat $tempFile | grep "$ssidMatch"`
    get_value_from_line "$line"
    ssid="$value"

    line=`cat $tempFile | grep "$capacityMatch"`
    get_value_from_line "$line"
    capacityBytes="$value"

    TB_1=$((10**12))
    capacityBytes=$(echo $capacityBytes | sed 's/,//g')
    capacityTbytes=`printf %.2f $((10**3 * capacityBytes / $TB_1))e-3`
    capacity="$capacityTbytes TB"

    # Remove tempFile
    sudo rm -f $tempFile

    # Assign product based on model information
    product=""
    declare -a products=("$SSSTC" "$EJ5")
    
    for thisProduct in ${products[@]}
    do
        # see if model contain product
        if [[ $model  == *"$thisProduct"* ]]
        then
            product=$thisProduct
        fi
    done
}

###########################
# find_ssstc_drives
###########################
find_ssstc_drives()
{
    local driveList=("$@")

    # Array indexes used for building menus
    local fx1Index=0

    # This string eases maintenance to allow for a consistent format for menu
    local menuFormatString="%5s  %-12s %-20s %-40s %-10s %-s"

    # Header strings are built once
    #
    # NOTE: Header2 is really ugly as bash does not allow for easily repeating same character
    #       Number of dashes (-) must equal size of field specified in menuFormatString
    #       Index does not get printed out...so no dashes either
    #                                         Index
    printf -v menuHeader1 "$menuFormatString" ""    "Device"       "SN"                   "Model"                                    "Capacity"   "FW Rev"
    printf -v menuHeader2 "$menuFormatString" ""    "------------" "--------------------" "----------------------------------------" "----------" "--------"

    # Define valid user selections list
    userSelectionsList=""

    # Force sequential ordering of drive list
    # Fixes issue with having non-contiguous NVME numbering...
    # Drive number can be very large
    maxDriveCount=1000
    for (( index=0; index<$maxDriveCount; index++ ))
    do
        # Drives are 0 to maxDriveCount minus 1, sequentially
        drive="/dev/nvme$index"

        # Only process drives in system drive list
        found=$NO
        for listDrive in ${driveList[@]}
        do
            if [[ $listDrive == $drive ]]
            then
                found=$YES
                break
            fi
        done

        # Skip if drive not found in system drive list
        if [[ $found == $NO ]]
        then
            continue
        fi

        get_drive_data $drive

        # Skip if product is not found in product list
        if [[ $product == "" ]]
        then
            continue
        fi

        # Build product menus if our drive
        # Make sure that the drive belongs to SSSTC
        if [[ $ssid == *"0x1179"* ]] || [[ $ssid == *"0x1e0f"* ]] || [[ $ssid == *"0x1e95"* ]]
        then
            # Build menu strings
            printf -v menuString "$menuFormatString" "$index:" "$drive" "$serialNumber" "$model" "$capacity" "$firmware"

            case $product in

                $SSSTC) fx1Menu[$fx1Index]=$menuString
                      fx1Index=$((fx1Index + 1))
                   ;;

                $EJ5) fx1Menu[$fx1Index]=$menuString
                    fx1Index=$((fx1Index + 1))
                ;;
            esac

            ssstcDrives[$index]="$drive"
            ssstcSN[$drive]="$serialNumber"
            ssstcDriveCount=$((ssstcDriveCount + 1))

            # Add this index to user selections list
            userSelectionsList="$userSelectionsList $index"
        fi
    done
}

###########################
# validate_selection
###########################
validate_selection()
{
    local selection=$1

    local numbers='^[0-9]+$'

    # Determine valid selections
    local drivesCount=${#ssstcDrives[@]}
    local maxSelection=$((drivesCount - 1))
    local validSelectionMessage="Must be one of the following options: $validSelections"

    # Validate input
    if ! [[ $selection =~ $numbers ]]
    then
        validSelection=$NO

        normal_log
        error_no_exit "Invalid selection: '$selection'"
        info_no_exit  "$validSelectionMessage"
    else
        # Set drive based on selection
        drive=${ssstcDrives[$selection]}

        if [[ $drive == "" ]]
        then
            validSelection=$NO

            normal_log
            error_no_exit "Invalid selection: '$selection'"
            info_no_exit  "$validSelectionMessage"
        else
            validSelection=$YES
        fi
    fi
}

validate_cmd_check()
{
    local selection=$1

    for cmd in ${selection[@]}
    do
        for val in ${supCmdList[@]}
        do
            if [[ $cmd == $val ]]
            then
                validSelection=$YES
                break
            else
                validSelection=$NO
            fi
        done
    done

    if [[ $validSelection == $NO ]]
    then
        normal_log
        error_no_exit "Invalid selection: '$selection'"
    fi
}

###########################
# prompt_user_for_drive
###########################
prompt_user_for_drive()
{
    if [[ $ssstcDriveCount -eq 0 ]]
    then
        error_and_exit "No SSSTC drives detected"
    fi

    # Globally define valid selections
    if [[ $ssstcDriveCount -eq 1 ]]
    then
        validSelections="$userSelectionsList"
    else
        # More than 1 drive, add 'all' option
        validSelections="$userSelectionsList or all"
    fi

    # Show menus
    show_product_menu $FX1 "${fx1Menu[@]}"
    yellow_log
    yellow_log "Extering x or X will exit script"
    
    # Global intentionally
    validSelection=$NO
    while [[ $validSelection == $NO ]]
    do
        userDriveList=""
        selections=""
        
        # Multi-select message if more than one drive
        if [[ $ssstcDriveCount -gt 1 ]]
        then
            yellow_log
            yellow_log "= Space separated selections allowed ="

            # Now prompt for selection
            yellow_prompt  "Make selection <$validSelections>:"
        else
            # Now prompt for selection
            yellow_prompt  "Make selection:"
        fi

        read selections

        # Allow user to select more than one drive in any order
        for selection in $selections
        do
            # Allow graceful eXit
            if [[ $selection == "X" || $selection == "x" ]]
            then
                echo
                echo "Exiting"
                echo
                exit -1
            fi

            validate_selection $selection

            # If any of the selections is not valid, then stop and re-prompt
            if [[ $validSelection == $NO ]]
            then
                break
            fi

            # Add selection to drive list
            userDriveList="$userDriveList /dev/nvme$selection"
        done
    done
}

choose_cmd_for_drive()
{   
    # Global intentionally
    validSelection=$NO

    # Show cmd menu
    show_CmdUsage

    while [[ $validSelection == $NO ]]
    do
        cmdSelect=""

        yellow_prompt  "Cmd selection:"

        read cmdSelect

        # Allow user to select more than one drive in any order
        for selection in $cmdSelect
        do
            # Allow selecting all 
            if [[ $selection == $REGEX_ALL ]]
            then
                validSelection=$YES
                break
            fi

            # Allow graceful eXit
            if [[ $selection == "X" || $selection == "x" ]]
            then
                echo
                echo "Exiting"
                echo
                exit -1
            fi

            validate_cmd_check $selection

            # If any of the selections is not valid, then stop and re-prompt
            if [[ $validSelection == $NO ]]
            then
                break
            fi
        done
    done
}

choose_decode_for_drive()
{
    # Global intentionally
    validSelection=$NO
    decode=$YES

    while [[ $validSelection == $NO ]]
    do
        isDecode=""

        yellow_prompt  "Do you want to decode (Y/N):"

        read isDecode

        # Allow user to select more than one drive in any order
        for selection in $isDecode
        do
            # Allow selecting all 
            if [[ $selection == "Y" || $selection == "y" ]]
            then
                validSelection=$YES
                decode=$YES
                break
            
            elif [[ $selection == "N" || $selection == "n" ]]
            then
                echo
                echo "No decode..."
                validSelection=$YES
                decode=$NO
                break
            else
                validSelection=$NO
                break
            fi
        done
    done
}
###########################
# verify_ssstc_drive
###########################
verify_ssstc_drive()
{
    local validDrive=$NO

    # Check to see if drive selected is actually in SSSTC drive list
    for thisDrive in ${ssstcDrives[@]}
    do
        if [[ $thisDrive == $drive ]]
        then
            validDrive=$YES
            break
        fi
    done

    # Validate given drive is in SSSTC drive list
    if [[ $validDrive != $YES ]]
    then
        error_and_exit "$drive IS NOT in SSSTC drive list"
    fi
}

###########################
# get_drive_list_from_user
###########################
get_drive_list_from_user()
{
    # Capture all devices with no namespace
    driveList=$(sudo ls /dev/nvme[0-9]* | grep -E 'nvme[0-9]+$')

    find_ssstc_drives $driveList

    normal_log
    normal_log "SSSTC drives detected: $ssstcDriveCount"

    # If no drive provided, then prompt user with menus
    userDriveList=""
    prompt_user_for_drive

    choose_cmd_for_drive

    # Final check of user drive list
    driveCount=0
    for drive in $userDriveList
    do
        # Check to see if drive is in SSSTC drive list
        verify_ssstc_drive "$drive" "${ssstcDrives[@]}"

        driveCount=$((driveCount + 1))
    done

    driveListToProcess=$userDriveList
}
###########################
# Get Debug Data
###########################
do_get_mini_dump()
{
    local device=$1
    local path=$2

    divide=4
    namestart=0
    LOOPOFFSET=131072   
    START_OFFSET=$MINIDUMPSTART
    TOTAL_LENGTH=$MINIDUMPSIZE

    filePath="$path/MiniDump_RawBin"$namestart".txt"
    

    green_prompt "Start to Get <MiniDump>"
    green_prompt "Please wait ..."
    printf "\n"

    CURR=$START_OFFSET
    END=$(($START_OFFSET+$TOTAL_LENGTH))

    RAE=0
    LSP=1
    LID=8

    rm -f $filePath

    loopIdx=0

    while true
    do
        if [ $loopIdx -eq $divide ]; then
            loopIdx=0
            sudo sed -i /'       0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f'/d $filePath
            namestart=$(($namestart + 1))
            filePath="$path/MiniDump_RawBin"$namestart".txt"
            rm -f $filePath
        fi

        if [ $CURR -ge $END ]; then    
            break
        fi

        if [ $(($CURR+$LOOPOFFSET)) -gt $END ]; then
            LOOPOFFSET=$(($END-$CURR))
        fi 
        
        NUMDU=$[((LOOPOFFSET - 1) / 4) >> 16]
        NUMDL=$[((LOOPOFFSET - 1) / 4) & 0xFFFF]

        CDW10=$[(NUMDL << 16) | (RAE << 15) | (LSP << 8) | LID]
        CDW11=$NUMDU
        CDW12=$[CURR & 0xFFFFFFFF]   #LPOL
        CDW13=$[CURR >> 32]          #LPOU

        #printf 'NUMDU|%d, NUMDL|%d, LID|%d\n' $NUMDU $NUMDL $LID
        #printf 'CDW10|0x%X, CDW11|0x%X, CDW12|0x%X\n' $CDW10 $CDW11 $CDW12
        printf 'loopCnt|%d ' $loopIdx 

        sudo nvme admin-passthru $device --opcode=0x02 --data-len=$LOOPOFFSET --cdw10=$CDW10 --cdw11=$CDW11 --cdw12=$CDW12 --cdw13=$CDW13 -r >> $filePath
        
        CURR=$(($CURR + $LOOPOFFSET))

        loopIdx=$(($loopIdx + 1))

    done

    green_prompt "Get <$dataName> finish"
}

do_get_full_dump()
{
    local device=$1
    local path=$2

    LOOPOFFSET=131072
    START_OFFSET=$FULLDUMPSTART
    TOTAL_LENGTH=$FULLDUMPSIZE

    filePath="$path/FullDump_RawBin.txt"

    green_prompt "Start to Get <FullDump>"
    green_prompt "Please wait ..."
    printf "\n"

    CURR=$START_OFFSET
    END=$(($START_OFFSET+$TOTAL_LENGTH))

    RAE=0
    LID=8
    LSP=1

    rm -f $filePath

    loopIdx=0

    while true
    do
        if [ $CURR -ge $END ]; then    
            break
        fi

        if [ $(($CURR+$LOOPOFFSET)) -gt $END ]; then
            LOOPOFFSET=$(($END-$CURR))
        fi 
        
        NUMDU=$[((LOOPOFFSET - 1) / 4) >> 16]
        NUMDL=$[((LOOPOFFSET - 1) / 4) & 0xFFFF]

        CDW10=$[(NUMDL << 16) | (RAE << 15) | (LSP << 8) | LID]
        CDW11=$NUMDU
        CDW12=$[CURR & 0xFFFFFFFF]   #LPOL
        CDW13=$[CURR >> 32]          #LPOU

        #printf 'NUMDU|%d, NUMDL|%d, LID|%d\n' $NUMDU $NUMDL $LID
        #printf 'CDW10|0x%X, CDW11|0x%X, CDW12|0x%X\n' $CDW10 $CDW11 $CDW12
        printf 'loopCnt|%d ' $loopIdx 

        sudo nvme admin-passthru $device --opcode=0x02 --data-len=$LOOPOFFSET --cdw10=$CDW10 --cdw11=$CDW11 --cdw12=$CDW12 --cdw13=$CDW13 -r >> $filePath
        
        CURR=$(($CURR + $LOOPOFFSET))

        loopIdx=$(($loopIdx + 1))
    done

    sudo sed -i /'       0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f'/d $filePath

    green_prompt "Get <FullDump> finish"
}

do_get_trace_log()
{
    local device=$1
    local path=$2

    LOOPOFFSET=131072

    START_OFFSET=$TRACELOGSTART
    TOTAL_LENGTH=$TRACELOGSIZE
    filePath="$path/TraceLog_RawBin.txt"

    green_prompt "Start to Get <TraceLog>"
    green_prompt "Please wait ..."
    printf "\n"

    CURR=$START_OFFSET
    END=$(($START_OFFSET+$TOTAL_LENGTH))

    RAE=0
    LSP=1
    LID=7
    
    rm -f $filePath

    loopIdx=0

    while true
    do
        if [ $CURR -ge $END ]; then    
            break
        fi

        if [ $(($CURR+$LOOPOFFSET)) -gt $END ]; then
            LOOPOFFSET=$(($END-$CURR))
        fi 
        
        NUMDU=$[((LOOPOFFSET - 1) / 4) >> 16]
        NUMDL=$[((LOOPOFFSET - 1) / 4) & 0xFFFF]

        CDW10=$[(NUMDL << 16) | (RAE << 15) | (LSP << 8) | LID]
        CDW11=$NUMDU
        CDW12=$[CURR & 0xFFFFFFFF]   #LPOL
        CDW13=$[CURR >> 32]          #LPOU

        #printf 'NUMDU|%d, NUMDL|%d, LID|%d\n' $NUMDU $NUMDL $LID
        #printf 'CDW10|0x%X, CDW11|0x%X, CDW12|0x%X\n' $CDW10 $CDW11 $CDW12
        printf 'loopCnt|%d ' $loopIdx 

        sudo nvme admin-passthru $device --opcode=0x02 --data-len=$LOOPOFFSET --cdw10=$CDW10 --cdw11=$CDW11 --cdw12=$CDW12 --cdw13=$CDW13 -r >> $filePath
        
        CURR=$(($CURR + $LOOPOFFSET))

        loopIdx=$(($loopIdx + 1))

        LSP=0    #logpageId 0x07 only to speed up 
    done

    #delete pattern line
    sudo sed -i /'       0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f'/d $filePath

    green_prompt "Get <TraceLog> finish"
}

do_get_wll_dram()
{
    local device=$1
    local path=$2

    LOOPOFFSET=$WLLDRAMSIZE
    START_OFFSET=$WLLDRAMSTART
    filePath="$path/WllDram_RawBin.txt"

    green_prompt "Start to Get <WLL DRAM>"
    green_prompt "Please wait ..."
    printf "\n"

    RAE=0
    LSP=1
    LID=7
    
    rm -f $filePath
    
    CURR=$START_OFFSET
    
    NUMDU=$[((LOOPOFFSET - 1) / 4) >> 16]
    NUMDL=$[((LOOPOFFSET - 1) / 4) & 0xFFFF]

    CDW10=$[(NUMDL << 16) | (RAE << 15) | (LSP << 8) | LID]
    CDW11=$NUMDU
    CDW12=$[CURR & 0xFFFFFFFF]   #LPOL
    CDW13=$[CURR >> 32]          #LPOU

    sudo nvme admin-passthru $device --opcode=0x02 --data-len=$LOOPOFFSET --cdw10=$CDW10 --cdw11=$CDW11 --cdw12=$CDW12 --cdw13=$CDW13 -r >> $filePath

    #delete pattern line
    sudo sed -i /'       0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f'/d $filePath

    green_prompt "Get <WLL DRAM> finish"
}

do_get_wll_nand()
{
    local device=$1
    local path=$2

    LOOPOFFSET=131072

    START_OFFSET=$WLLNANDSTART
    TOTAL_LENGTH=$WLLNANDSIZE
    filePath="$path/WllNand_RawBin.txt"

    green_prompt "Start to Get <WLLNAND>"
    green_prompt "Please wait ..."
    printf "\n"

    CURR=$START_OFFSET
    END=$(($START_OFFSET+$TOTAL_LENGTH))

    RAE=0
    LSP=1
    LID=7
    
    rm -f $filePath

    loopIdx=0

    while true
    do
        if [ $CURR -ge $END ]; then    
            break
        fi

        if [ $(($CURR+$LOOPOFFSET)) -gt $END ]; then
            LOOPOFFSET=$(($END-$CURR))
        fi 
        
        NUMDU=$[((LOOPOFFSET - 1) / 4) >> 16]
        NUMDL=$[((LOOPOFFSET - 1) / 4) & 0xFFFF]

        CDW10=$[(NUMDL << 16) | (RAE << 15) | (LSP << 8) | LID]
        CDW11=$NUMDU
        CDW12=$[CURR & 0xFFFFFFFF]   #LPOL
        CDW13=$[CURR >> 32]          #LPOU

        #printf 'NUMDU|%d, NUMDL|%d, LID|%d\n' $NUMDU $NUMDL $LID
        #printf 'CDW10|0x%X, CDW11|0x%X, CDW12|0x%X\n' $CDW10 $CDW11 $CDW12
        printf 'loopCnt|%d ' $loopIdx 

        sudo nvme admin-passthru $device --opcode=0x02 --data-len=$LOOPOFFSET --cdw10=$CDW10 --cdw11=$CDW11 --cdw12=$CDW12 --cdw13=$CDW13 -r >> $filePath
        
        CURR=$(($CURR + $LOOPOFFSET))

        loopIdx=$(($loopIdx + 1))

        LSP=0    #logpageId 0x07 only to speed up 
    done

    #delete pattern line
    sudo sed -i /'       0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f'/d $filePath

    green_prompt "Get <WLLNAND> finish"
}

do_get_all_data()
{
    #$1->drive, $2->output file path

    #Mini Dump
    do_get_mini_dump $1 $2 

    # #Full Dump
    # do_get_full_dump $1 $2

    #Trace Log
    do_get_trace_log $1 $2

    #WLL Dram
    do_get_wll_dram $1 $2

    #WLL Nand
    do_get_wll_nand $1 $2
}

###########################
# setup_for_this_drive
###########################
execute_for_this_drive()
{
    local drive=$1
    local driveNumber=$2
    local driveCount=$3

    local progressMessage="==> Processing $drive -- Drive $driveNumber of $driveCount"

    # Used globally
    outputPath="./RawData/"${ssstcSN[$drive]}""

    # Make final output directory if necessary
    sudo rm -r $outputPath
    mkdir -p $outputPath

    blue_log
    blue_log "$progressMessage"

    for cmd in $cmdSelect
    do 
        if [[ $cmd == $REGEX_ALL ]]
        then
            do_get_all_data $drive $outputPath
            break
        
        elif [[ $cmd == $MINIDUMP ]]
        then
            do_get_mini_dump $drive $outputPath

        elif [[ $cmd == $FULLDUMP ]]
        then 
            do_get_full_dump $drive $outputPath

        elif [[ $cmd == $TRACELOG ]]
        then 
            do_get_trace_log $drive $outputPath
        
        elif [[ $cmd == $WLLDRAM ]]
        then
            do_get_wll_dram $drive $outputPath
             
        elif [[ $cmd == $WLLNAND ]]
        then 
            do_get_wll_nand $drive $outputPath
        fi
    done
}

execute_decode()
{
    if [ $decode == $YES ]
    then
        python3 "./Decoder/main.py" $outputPath
    fi
}
####################
#   MAIN ROUTINE
####################

# Remove previous BXU log file
sudo rm -f $debugLogFile

show_program_header

####################
# User prompts
####################

get_drive_list_from_user

# Process drive list
driveNumber=0
for drive in $driveListToProcess
do
    driveNumber=$((driveNumber+1))

    # Create new folders and log file
    execute_for_this_drive $drive $driveNumber $driveCount

    choose_decode_for_drive

    execute_decode 

    # Generate time stamp for start of this drive
    driveTimeStamp=`date +"%Y%m%d-%H:%M"`

done

# Remove Debug log file
sudo rm -f $debugLogFile

blue_echo
blue_echo "\n==> Processing Completed! <=="
blue_echo
