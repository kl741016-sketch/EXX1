#!/bin/sh

TARGET="/dev/nvme0"
OPCODE="0x02"
FULLDUMPSIZE=0xDB00000
BASE=0x200200
OFFSET=262144 #256k Bytes
END=$(($BASE + $FULLDUMPSIZE))
FILE="FullDump_RawBin.txt"

sum=$BASE

rm -f FullDumpData.txt

while true
do
  if [ $sum == $END ]; then
    printf 'Finish %x\n' $sum
    break
  fi
  sudo nvme admin\-passthru $TARGET --opcode=$OPCODE -data\-len=$OFFSET -cdw10=0xFFFF0108 -cdw11=0 -cdw12="$sum" -r >> $FILE
  sum=$(($sum + $OFFSET))
  printf '%d\n' $sum
  sleep 3
done


