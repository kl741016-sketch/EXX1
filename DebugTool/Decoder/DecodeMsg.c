#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DecodeMsg.h"


int main(int argc, char const *argv[])
{

    if (argc < 19)
    {
        printf("Usage: ./DecodeMsg [filename] [poolNum] [cpuid] [data0]...[data15]\n");
        return 0;
    }
    int cpuId = strtol(argv[3], NULL, 16);
    MsgRW_t msg;
    for (uint8_t idx = 0; idx < 16; idx++)
    {
        msg.all[idx] = strtol(argv[idx+4], NULL, 16);
    }

    FILE *fp = NULL;
    fp = fopen(argv[1], "a");
    if ((cpuId == 1) || (cpuId == 3))
    {
        fprintf(fp, "OP[%d] CID[%3d] E[%x] css[%3d] Laa[%X] tot[%3d] ssd[%3d] left[%3d] buf[%x] xf[%d] me[%d] frc[%3d] div.srv[%d.%d]\n"
                , msg.xferEntry.opCode
                , msg.xferEntry.hostCmdId
                , msg.error
                , msg.css
                , msg.xferEntry.laa
                , msg.xferEntry.totalNlb
                , msg.ssdCnt
                , msg.chunkInfo.leftNlb
                , msg.bufIdx
                , msg.rd.xferDone
                , msg.rd.mediaDone
                , msg.rd.frccounter
                , msg.rd.divCnt
                , msg.rd.srvCnt);
    }
    else if (cpuId == 2)
    {
        fprintf(fp, "OP[%d] E[%x]  FW[%d]  SSID:%4d Cmdid:%3d PUID|%3x\n"
                , msg.xferEntry.opCode
                , msg.error
                , msg.flowCtrl
                , msg.ssdIndex
                , msg.xferEntry.hostCmdId
                , ((msg.xferEntry.ioWt.dspec & DSPEC_PUID_MASK) >> DSPEC_PUID_SHIFT)
                );
    }
    else
    {
        fprintf(fp, "OP[%d] FW[%d] SSID:%d Cmdid:%d LAA|%x NB|%d\n"
                , msg.xferEntry.opCode
                , msg.flowCtrl
                , msg.ssdIndex
                , msg.xferEntry.hostCmdId
                , msg.xferEntry.laa
                , msg.xferEntry.totalNlb
                );
    }
    
    if (strcmp(argv[2], "end") == 0)
    {
        fprintf(fp, "=============================================================================================================================================\n");
    }

    fclose(fp);

    return 0;
}