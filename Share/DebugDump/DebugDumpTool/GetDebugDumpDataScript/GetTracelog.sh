#!/bin/bash

TARGET="/dev/nvme0"
FILE="Tracelog_RawBin.txt"

#Tracelog Nand Block Slot0 and Slot1 + Dram
START_OFFSET=183079424
TOTAL_LENGTH=89063424
#TOTAL_LENGTH=88080384

#Tracelog Dram
#START_OFFSET=271159808
#TOTAL_LENGTH=983040

CURR=$START_OFFSET
END=$(($START_OFFSET+$TOTAL_LENGTH))
LOOPOFFSET=262144

RAE=0
LSP=1
LID=7

printf 'Start|%d, End|%d, loopOffset|%d\n' $CURR $END $LOOPOFFSET
printf 'Please wait ...\n\n'

rm -f $FILE

loopIdx=0

while true
do

  if [ $CURR -ge $END ]; then    
    break
  fi

  printf '%d / %d, %d\n' $CURR $END $(($END-$CURR))

  if [ $(($CURR+$LOOPOFFSET)) -gt $END ]; then
    LOOPOFFSET=$(($END-$CURR))
  	printf 'update loopoffset|%d\n' $LOOPOFFSET
  fi 
   
  NUMDU=$[((LOOPOFFSET - 1) / 4) >> 16]
  NUMDL=$[((LOOPOFFSET - 1) / 4) & 0xFFFF]

  CDW10=$[(NUMDL << 16) | (RAE << 15) | (LSP << 8) | LID]
  CDW11=$NUMDU
  CDW12=$[CURR & 0xFFFFFFFF]   #LPOL
  CDW13=$[CURR >> 32]          #LPOU

  #printf 'NUMDU|%d, NUMDL|%d, LID|%d\n' $NUMDU $NUMDL $LID
  #printf 'CDW10|0x%X, CDW11|0x%X, CDW12|0x%X\n' $CDW10 $CDW11 $CDW12
  
  sudo nvme admin-passthru $TARGET --opcode=0x02 --data-len=$LOOPOFFSET --cdw10=$CDW10 --cdw11=$CDW11 --cdw12=$CDW12 --cdw13=$CDW13 -r >> $FILE
  
  CURR=$(($CURR + $LOOPOFFSET))

  loopIdx=$(($loopIdx + 1))
  printf 'loopCnt|%d\n\n' $loopIdx  

  LSP=0    #logpageId 0x07 only to speed up

  #sleep 3
done

#delete pattern line
sudo sed -i /'       0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f'/d $FILE

printf "Done, %s is generated\n" $FILE

