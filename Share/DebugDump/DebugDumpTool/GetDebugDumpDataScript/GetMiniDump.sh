#!/bin/sh

TARGET="/dev/nvme0"
OPCODE="0x02"
MINIDUMPSIZE=0x1F4000
BASE=0xc200 #reference spec
OFFSET=256000 #250k Bytes
END=$(($BASE + $MINIDUMPSIZE)) #697344
FILE="MiniDump_RawBin.txt"

sum=$BASE #185344

rm -f MiniDumpData.txt

while true
do
  if [ $sum == $END ]; then
    printf 'Finish %x\n' $sum
    break
  fi
  sudo nvme admin\-passthru $TARGET --opcode=$OPCODE -data\-len=$OFFSET -cdw10=0xF9FF0108 -cdw11=0 -cdw12="$sum" -r >> $FILE
  sum=$(($sum + $OFFSET))
  printf '%d\n' $sum
  sleep 3
done


