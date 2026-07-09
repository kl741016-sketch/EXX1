import sys
import os
import os.path
from time import sleep
import time
from crc32c import crc32c
import struct
# import logging
from smbus2 import SMBusWrapper, i2c_msg, SMBus
from time import sleep
from mylog import MyLog
from collections import namedtuple
import struct

LOG=MyLog('config')

## SMBUS RAW log
SMBUS_TX_LOG  = 1
SMBUS_RX_LOG  = 1

## Inband/Outband
INBAND = 1
OUTBAND = 0
INOUTBANDFLAG = OUTBAND

## iol_test
# if no hardware = 1, disable SMBus/I2c transmission
NO_SMBUS_HARDWARE = 0

# initialize #
ssdEPID = 0xAB

## nvmeMI
historyPath = os.path.expanduser("~/.pyhistory")

# fio script path
FioPath = "fio"

SA_BASIC = 0x6A
SA_ARP = 0x61
SA_MI = 0x1D
SA_CB = 0x01
srcEPID = 0x10
destEPID = 0
# SMBus Debug Bridge mode, Z170 PC limitation
packetSizeMax = 0x18   #24

MT_MCTP = 0
MT_MI = 4
#IOL using
MT_IOL_MCTP = -1
MT_IOL_MI   = -2


NMIMT_CP = 0
NMIMT_MI = 1
NMIMT_ADMIN = 2
NMIMT_PCIE = 4

CSI_SLOT0 = 0
CSI_SLOT1 = 1

CMD_ST_IDLE = 0
CMD_ST_RUN = 1
CMD_ST_DONE = 2
# Thread control variable
threadRun       = 0   # When 0, kill all thread
threadNormal    = 0   # When 0, sleep normal thread
threadIOL       = 0   # When 0, sleep iol thread
threadIOLAll    = 0   # When 0, sleep iol all thread
threadSend      = 0   # When 0, sleep smbus send packet thread
threadMICP      = 0   # When 0, sleep MiCp thread
threadMICPR     = 0   # When 0, sleep MiCpR thread


# IdentCtrl = namedtuple('IdentCtrl',
#                        # 100:0
#                        'VID, SSVID, SN, MN, FR, RAB, IEEE, CMIC, MDTS, CNTLID VER, RTD3R, RTD3E, OAES, CTRATT, \
#                         RESV111_100, FGUID, RESV239_128, RESV252_240, NVMSR, VWCI, MEC, \
#                         OACS, ACL, AERL, FRMW, LPA, ELPE, NPSS, AVSCC, APSTA, WCTEMP, CCTEMP, MTFA, HMPRE, HMMIN, TNVMCAP, \
#                         UNVMCAP, RPMBS, EDSTT, DSTO, FWUG, KAS, HCTMA, MNTMT, MXTMT, SANICAP, RESV511_332, \
#                         SQES, CQES, MAXCMD, NN, ONCS, FUSES, FNA, VWC, \
#                         AWUN, AWUPF, NVSCC, RESV531, ACWU, RESV535_534, \
#                         SGLS, \
#                         RESV767_540, \
#                         SUBNQN, \
#                         RESV1791_1024, \
#                         NVMFABRIC2047_1792, \
#                         PSD0, PSD1, PSD2, PSD3, PSD4, PSD5, PSD6, PSD7, PSD8, PSD9, PSD10, \
#                         PSD11, PSD12, PSD13, PSD14, PSD15, PSD16, PSD17, PSD18, PSD19, PSD20, \
#                         PSD21, PSD22, PSD23, PSD24, PSD25, PSD26, PSD27, PSD28, PSD29, PSD30, PSD31, \
#                         VENDOR4095_3072')
#
# IdentCtrl_t = struct.Struct('HH20s40s8sB3sBBHIIIII12s16s112s13sBBB \
#                              HBBBBBBBBHHHII16s16sIHBBHHHHI180s \
#                              BBHIHHBBHHBBHHI228s256s768s256s\
#                              32s32s32s32s32s32s32s32s32s32s\
#                              32s32s32s32s32s32s32s32s32s32s\
#                              32s32s32s32s32s32s32s32s32s32s32s32s\
#                              1024s')


pollingState = dict(enable=0, slotMask=0b11)
StatePollDelay = 0.01

packetDefault = dict(destSA=SA_MI, cmdCode=0x0F, byteCnt=0, srcSA=SA_CB, version=1, destEPID=0, srcEPID=0, som=0, eom=0, psn=0, to=1, tag=0, msg=[], time=0)
cmdDefault = dict(name='', tag=-1, sa=0, epid=0, slot=0, isMICmd=False, isMICP=False, reqMsg=[], respMsg=[], time=0)
respMsgDefault = dict(som=0, eom=0, psn=0, lastTime=0, msg=[])
gVar = dict(issueCnt=0, cplCnt=0, obEPID=0x10, cmdIdle=[], cmdRun=[], cmdDone=[], transmit=False,tagMask=0xFF, reqPacket=[], respPacket=[], miSlotMask=0x03)
EPStatus0 = 0
EPStatus1 = 0

TimeOutDefault      = 3000 # 3 second
CmdTimeout_default  = 3000 # 6 second
CmdTimeout_iol      = 126  # 126 milliseconds

# -------------------------- Contorl primitives -------------------------------
cpVar = dict(miSlotMask = 0x03, cpSlotMask = 0x03)


# -------------------------- Performance test ---------------------------------
performanceTest = False
# -------------------------- Error list ---------------------------------------
NVMeMI_ver = 'Revision 1.1'
ioltestEn = 0
ioltestAllEn = 0
ioltimeoutAbort = 1 # if 1: unexpect timeout, stop test
testResult = []
origVPDdata = [] # original vpd data
modVPDdata = []  # modified vpd
gIOLcheck = dict(name='Test name', cmdRun=[], timeStamp=[], cmdCnt=0, issueCnt=0, cplCnt=0, status='pass', issueCmd=[], issuePacket=[] ,cplpacket=[], ErrorList=[], lastCmd=[], CP_ChkList=[])
checkDefault = dict(name='Test name', cmdRun=[], timeStamp=[], cmdCnt=0, issueCnt=0, cplCnt=0, status='pass', issueCmd=[], issuePacket=[] ,cplpacket=[], ErrorList=[])


# -------------------------- check list table ---------------------------------

mctpListTab = [dict(cmd='none',                         op='',                  subOP='',                name='DSA',                     offset=0,       byte=[0,0],     bits=[1,7],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='smbCmdCode',              offset=0,       byte=[1,1],     bits=[-1],       type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='ByteCnt',                 offset=0,       byte=[2,2],     bits=[-1],       type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='SSA',                     offset=0,       byte=[3,3],     bits=[1,7],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='HdrVer',                  offset=0,       byte=[4,4],     bits=[0,3],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='MctpRsrv',                offset=0,       byte=[4,4],     bits=[4,7],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='DestEID',                 offset=0,       byte=[5,5],     bits=[-1],       type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='SourceEID',               offset=0,       byte=[6,6],     bits=[-1],       type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='Msgtag',                  offset=0,       byte=[7,7],     bits=[0,2],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='TO',                      offset=0,       byte=[7,7],     bits=[3,3],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='PktSeq',                  offset=0,       byte=[7,7],     bits=[4,5],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='EOM',                     offset=0,       byte=[7,7],     bits=[6,6],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='SOM',                     offset=0,       byte=[7,7],     bits=[7,7],      type='value'),    \
              ]
# MCTP message header                                       response offset in MI msg, response byte number, response bit number
mctpMsgTab  = [dict(cmd='none',                         op='',                  subOP='',                name='MsgType',                 offset=0,       byte=[0,0],     bits=[0,6],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='IC',                      offset=0,       byte=[0,0],     bits=[7,7],      type='value'),    \
               # DSP0236 Figure 19 - MCTP Control message Format
               dict(cmd='none',                         op='',                  subOP='',                name='InstanceID',              offset=0,       byte=[1,1],     bits=[0,4],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='rsvd',                    offset=0,       byte=[1,1],     bits=[5,5],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='D',                       offset=0,       byte=[1,1],     bits=[6,6],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='Rq',                      offset=0,       byte=[1,1],     bits=[7,7],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='reserved0',               offset=0,       byte=[2,2],     bits=[-1],       type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='reserved1',               offset=0,       byte=[3,3],     bits=[-1],       type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='CommandCode',             offset=0,       byte=[2,2],     bits=[-1],       type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='CompletionCode',          offset=0,       byte=[3,3],     bits=[-1],       type='value'),    \
               # NVM-Express-Management-Interface-1.1 - Figure 34 : Control Primitive Success Response Format
               dict(cmd='none',                         op='',                  subOP='',                name='CSI',                     offset=0,       byte=[1,1],     bits=[0,0],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='R',                       offset=0,       byte=[1,1],     bits=[1,2],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='NVMeMIMsgType',           offset=0,       byte=[1,1],     bits=[3,6],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='ROR',                     offset=0,       byte=[1,1],     bits=[7,7],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='reserved',                offset=0,       byte=[2,3],     bits=[-1],       type='value'),    \
               # NVM-Express-Management-Interface-1.1 - Figure 53 : NVMe-MI Command Request Message Format
               dict(cmd='none',                         op='',                  subOP='',                name='MEB',                     offset=0,       byte=[2,2],     bits=[0,0],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='reserved2',               offset=0,       byte=[2,2],     bits=[1,7],      type='value'),    \
               dict(cmd='none',                         op='',                  subOP='',                name='reserved3',               offset=0,       byte=[3,3],     bits=[-1],       type='value'),    \
              ]

              #                                         response offset in MI msg, response byte number, response bit number
mctpMsgData = [dict(cmd='SetEPID',                      op='',                  subOP='',                name='EPIDallocSts',               offset=4,     byte=[0,0],     bits=[0,1],      type='value'),    \
               dict(cmd='SetEPID',                      op='',                  subOP='',                name='reserved0',                  offset=4,     byte=[0,0],     bits=[2,3],      type='value'),    \
               dict(cmd='SetEPID',                      op='',                  subOP='',                name='EIDassignSts',               offset=4,     byte=[0,0],     bits=[4,5],      type='value'),    \
               dict(cmd='SetEPID',                      op='',                  subOP='',                name='reserved1',                  offset=4,     byte=[0,0],     bits=[6,7],      type='value'),    \
               dict(cmd='SetEPID',                      op='',                  subOP='',                name='EIDsetting',                 offset=4,     byte=[1,1],     bits=[-1],       type='value'),    \
               dict(cmd='SetEPID',                      op='',                  subOP='',                name='EIDpoolSize',                offset=4,     byte=[2,2],     bits=[-1],       type='value'),    \

               dict(cmd='getEPID',                      op='',                  subOP='',                name='EndpointID',                 offset=4,     byte=[0,0],     bits=[-1],       type='value'),    \
               dict(cmd='getEPID',                      op='',                  subOP='',                name='EndpointIDType',             offset=4,     byte=[1,1],     bits=[0,1],      type='value'),    \
               dict(cmd='getEPID',                      op='',                  subOP='',                name='reserved0',                  offset=4,     byte=[1,1],     bits=[1,2],      type='value'),    \
               dict(cmd='getEPID',                      op='',                  subOP='',                name='EndpointType',               offset=4,     byte=[1,1],     bits=[4,5],      type='value'),    \
               dict(cmd='getEPID',                      op='',                  subOP='',                name='reserved1',                  offset=4,     byte=[1,1],     bits=[6,7],      type='value'),    \
               dict(cmd='getEPID',                      op='',                  subOP='',                name='MediumSpecInfo',             offset=4,     byte=[2,2],     bits=[-1],       type='value'),    \

               dict(cmd='getMCTPVerSup',                op='',                  subOP='',                name='VnumEntry',                  offset=4,     byte=[0,0],     bits=[-1],       type='count'),     \
               dict(cmd='getMCTPMsgTypeSup',            op='',                  subOP='',                name='MsgTypeCnt',                 offset=4,     byte=[0,0],     bits=[-1],       type='count'),     \

              ]

miCtrlMsgData = [dict(cmd='ctrlprimitive',              op='',                  subOP='',                name='status',                     offset=4,   byte=[0,0],     bits=[-1],       type='value'),    \
                 dict(cmd='ctrlprimitive',              op='',                  subOP='',                name='Tag',                        offset=4,   byte=[1,1],     bits=[-1],       type='value'),    \
                 # Opcode = 00h
                 dict(cmd='pause',                      op='',                  subOP='',                name='PFSS0',                      offset=4,   byte=[2,2],     bits=[0,0],      type='value'),    \
                 dict(cmd='pause',                      op='',                  subOP='',                name='PFSS1',                      offset=4,   byte=[2,2],     bits=[1,1],      type='value'),    \
                 dict(cmd='pause',                      op='',                  subOP='',                name='reserved',                   offset=4,   byte=[2,2],     bits=[2,7],      type='value'),    \
                 dict(cmd='pause',                      op='',                  subOP='',                name='reserved1',                  offset=4,   byte=[3,3],     bits=[0,7],      type='value'),    \
                 # Opcode = 01h
                 dict(cmd='resume',                     op='',                  subOP='',                name='reserved',                   offset=4,   byte=[2,3],     bits=[-1],       type='value'),    \
                 # Opcode = 02h
                 dict(cmd='abort',                      op='',                  subOP='',                name='CPAS',                       offset=4,   byte=[2,2],     bits=[0,1],      type='value'),    \
                 dict(cmd='abort',                      op='',                  subOP='',                name='reserved',                   offset=4,   byte=[2,2],     bits=[2,7],      type='value'),    \
                 dict(cmd='abort',                      op='',                  subOP='',                name='reserved0',                  offset=4,   byte=[3,3],     bits=[0,7],      type='value'),    \
                 # Opcode = 03h
                 dict(cmd='getState',                   op='',                  subOP='',                name='SSTA',                       offset=4,   byte=[2,2],     bits=[0,1],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='reserved',                   offset=4,   byte=[2,2],     bits=[2,2],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='CMNICS',                     offset=4,   byte=[2,2],     bits=[3,3],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='BMICE',                      offset=4,   byte=[2,2],     bits=[4,4],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='WPTT',                       offset=4,   byte=[2,2],     bits=[5,5],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='UTUNT',                      offset=4,   byte=[2,2],     bits=[6,6],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='BHVS',                       offset=4,   byte=[2,2],     bits=[7,7],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='UDSTID',                     offset=4,   byte=[3,3],     bits=[0,0],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='ITU',                        offset=4,   byte=[3,3],     bits=[1,1],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='UMEP',                       offset=4,   byte=[3,3],     bits=[2,2],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='OSPSN',                      offset=4,   byte=[3,3],     bits=[3,3],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='BUEMP',                      offset=4,   byte=[3,3],     bits=[4,4],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='BPOPL',                      offset=4,   byte=[3,3],     bits=[5,5],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='NSSRO',                      offset=4,   byte=[3,3],     bits=[6,6],      type='value'),    \
                 dict(cmd='getState',                   op='',                  subOP='',                name='PFLG',                       offset=4,   byte=[3,3],     bits=[7,7],      type='value'),    \
                 # Opcode = 04h
                 dict(cmd='replay',                     op='',                  subOP='',                name='RR',                         offset=4,   byte=[2,2],     bits=[0,0],      type='value'),    \
                 dict(cmd='replay',                     op='',                  subOP='',                name='reserved',                   offset=4,   byte=[2,2],     bits=[1,7],      type='value'),    \
                 dict(cmd='replay',                     op='',                  subOP='',                name='reserved1',                  offset=4,   byte=[3,3],     bits=[0,7],      type='value'),    \

                ]
                                                                                        # offset in MI Response messages, byte a-b, bits -1 = not in bit fields
miCmdSetData  = [dict(cmd='MI_CMDInvalidParamsError',   op='',                  subOP='',               name='status',                      offset=4,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='MI_CMDInvalidParamsError',   op='',                  subOP='',               name='PEL',                         offset=4,   byte=[1,3],     bits=[-1],     type='value'),    \

                 dict(cmd='NVMeMICommandResponseMsg',   op='',                  subOP='',               name='status',                      offset=4,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='NVMeMICommandResponseMsg',   op='',                  subOP='',               name='NVMeManagementResponse',      offset=4,   byte=[1,3],     bits=[-1],     type='value'),    \
                 dict(cmd='NVMeMICommandResponseMsg',   op='',                  subOP='',               name='ResponseData',                offset=4,   byte=[4,-3],    bits=[-1],     type='count'),    \
                # cmd opcode = 0x00
                 dict(cmd='ReadNVMeMIDataStructure',    op='',                  subOP='',               name='status',                      offset=4,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='',                  subOP='',               name='RespDataLen',                 offset=4,   byte=[1,2],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='',                  subOP='',               name='reserved',                    offset=4,   byte=[3,3],     bits=[-1],     type='value'),    \

                 dict(cmd='ReadNVMeMIDataStructure',    op='NvmSubSysInfo',     subOP='',               name='NumOfPort',                   offset=8,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='NvmSubSysInfo',     subOP='',               name='NvmMI_MJR',                   offset=8,   byte=[1,1],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='NvmSubSysInfo',     subOP='',               name='NvmMI_MNR',                   offset=8,   byte=[2,2],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='NvmSubSysInfo',     subOP='',               name='reserved0',                   offset=8,   byte=[3,31],    bits=[-1],     type='value'),    \

                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='',               name='PortType',                    offset=8,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='',               name='reserved0',                   offset=8,   byte=[1,1],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='',               name='MaxMCTPxfUnit',               offset=8,   byte=[2,3],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='',               name='MangmentEPbuf',               offset=8,   byte=[4,7],     bits=[-1],     type='value'),    \

                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='PCIe',           name='PCIeMaxPayload',              offset=8,   byte=[8,8],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='PCIe',           name='PCIeSupLinkSpeed',            offset=8,   byte=[9,9],     bits=[0,3],    type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='PCIe',           name='reserved1',                   offset=8,   byte=[9,9],     bits=[4,7],    type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='PCIe',           name='PCIeNegotiatedLinkWidth',     offset=8,   byte=[12,12],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='PCIe',           name='PCIePortNumber',              offset=8,   byte=[13,13],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='PCIe',           name='reserved2',                   offset=8,   byte=[14,31],   bits=[-1],     type='value'),    \

                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='SMBus',          name='CurVPDSMbusAddr',             offset=8,   byte=[8,8],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='SMBus',          name='MaxVPDSMBusFreq',             offset=8,   byte=[9,9],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='SMBus',          name='CurManagementEPSMBusAddr',    offset=8,   byte=[10,10],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='SMBus',          name='MaxManagementEPSMBusFreq',    offset=8,   byte=[11,11],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='SMBus',          name='NvmeBasicManagement',         offset=8,   byte=[12,12],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='PortInfoData',      subOP='SMBus',          name='reserved1',                   offset=8,   byte=[13,31],   bits=[-1],     type='value'),    \

                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='PortIdentifier',              offset=8,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='reserved1',                   offset=8,   byte=[1,4],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='PCIeRoutingIDInfo',           offset=8,   byte=[5,5],     bits=[0,0],    type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='reserved2',                   offset=8,   byte=[5,5],     bits=[1,7],    type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='PCIeRoutingID',               offset=8,   byte=[6,7],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='PCIeVendorID',                offset=8,   byte=[8,9],     bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='PCIeDeviceID',                offset=8,   byte=[10,11],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='PCIeSubSysVendorID',          offset=8,   byte=[12,13],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='PCIeSubSysDeviceID',          offset=8,   byte=[14,15],   bits=[-1],     type='value'),    \
                 dict(cmd='ReadNVMeMIDataStructure',    op='CtrlInfo',          subOP='',               name='reserved3',                   offset=8,   byte=[16,31],   bits=[-1],     type='value'),    \
                 # cmd opcode = 0x01

                 # cmd opcode = 0x02
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='status',                      offset=4,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='reserved1',                   offset=4,   byte=[1,2],     bits=[-1],     type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='RENT',                        offset=4,   byte=[3,3],     bits=[-1],     type='value'),    \

                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='CTLID',                       offset=8,   byte=[0,1],     bits=[-1],     type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='RDY',                         offset=8,   byte=[2,2],     bits=[0,0],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='CFS',                         offset=8,   byte=[2,2],     bits=[1,1],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='SHST',                        offset=8,   byte=[2,2],     bits=[2,3],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='NSSRO',                       offset=8,   byte=[2,2],     bits=[4,4],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='CECO',                        offset=8,   byte=[2,2],     bits=[5,5],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='NAC',                         offset=8,   byte=[2,2],     bits=[6,6],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='FA',                          offset=8,   byte=[2,2],     bits=[7,7],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='reserved2',                   offset=8,   byte=[3,3],     bits=[-1],     type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='CTEMP',                       offset=8,   byte=[4,5],     bits=[-1],     type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='PDLU',                        offset=8,   byte=[6,6],     bits=[-1],     type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='SPARE',                       offset=8,   byte=[7,7],     bits=[-1],     type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='ST',                          offset=8,   byte=[8,8],     bits=[0,0],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='TAUT',                        offset=8,   byte=[8,8],     bits=[1,1],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='RD',                          offset=8,   byte=[8,8],     bits=[2,2],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='RO',                          offset=8,   byte=[8,8],     bits=[3,3],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='VMBF',                        offset=8,   byte=[8,8],     bits=[4,4],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='reserved3',                   offset=8,   byte=[8,8],     bits=[5,7],    type='value'),    \
                 dict(cmd='ControllerHSP',              op='',                   subOP='',              name='reserved4',                   offset=8,   byte=[9,15],    bits=[-1],     type='value'),    \
                 # cmd opcode = 0x03

                # cmd opcode = 0x04
                 dict(cmd='ConfigurationGet',           op='',                   subOP='',              name='status',                      offset=4,   byte=[0,0],     bits=[-1],     type='value'),    \
                 dict(cmd='ConfigurationGet',           op='SMBusFreq',          subOP='',              name='SMBusFrequency',              offset=4,   byte=[1,1],     bits=[0,3],    type='value'),    \
                 dict(cmd='ConfigurationGet',           op='SMBusFreq',          subOP='',              name='reserved',                    offset=4,   byte=[1,1],     bits=[4,7],    type='value'),    \
                 dict(cmd='ConfigurationGet',           op='SMBusFreq',          subOP='',              name='reserved0',                   offset=4,   byte=[2,3],     bits=[-1],     type='value'),    \

                 dict(cmd='ConfigurationGet',           op='MCTPxfUnitSize',     subOP='',              name='xfUnitSize',                  offset=4,   byte=[1,2],     bits=[-1],     type='value'),    \
                 dict(cmd='ConfigurationGet',           op='MCTPxfUnitSize',     subOP='',              name='reserved0',                   offset=4,   byte=[3,3],     bits=[-1],     type='value'),    \

                ]

Fpacket       = [dict(cmd='none',           op='',          subOP='',   name='packetCnt',   type='count'                    , byte=[0,0]                   ),       \
                 dict(cmd='none',           op='',          subOP='',   name='PktSeq',      type='increment'                                               ),       \
                 dict(cmd='none',           op='',          subOP='',   name='PktDrop',     type='timeout'                                                 ),       \
                 dict(cmd='none',           op='',          subOP='',   name='PktSmallest', type='compare',                                    value='last'),       \


                 dict(cmd='none',           op='',          subOP='',   name='TagOwner',    type='equal',        offset=5,      bits=[0,2],     value='tag'),       \
                 dict(cmd='none',           op='',          subOP='',   name='InstanceID',  type='equal',        offset=7,      bits=[0,4],                ),       \
                 dict(cmd='none',           op='',          subOP='',   name='MIC',         type='equal',        offset=6,      bits=[0,0],                ),       \

                 dict(cmd='none',           op='',          subOP='',   name='ReplayRRO',   type='replay',       offset=0,      bits=[0,0],                ),       \

                 dict(cmd='none',           op='',          subOP='',   name='SOMEOM',      type='SOMEOM',       offset=5,      bits=[6,7],                ),       \
                 # VPDread type 'VPDorig' compare with original vpd read data
                 # name 'Vpdinit' use for save first VPD read for VPDorig compare data
                 dict(cmd='VPDread',        op='saveData',  subOP='',   name='Vpdinit',     type='VPDorig'                                       ,value=[0,0]),     \
                 dict(cmd='VPDread',        op='compare',   subOP='',   name='VPDcomp',     type='VPDorig'                                       ,value=[0,0]),     \
                 dict(cmd='VPDread',        op='compareMOD',subOP='',   name='VPDcomp',     type='VPDmod'                                        ,value=[0,0]),     \
                 # VPDread type 'VPDmodify' compare with modified VPD data(after vpdwrite )
                 # trace modified data use VPDread, modVPD
                 dict(cmd='VPDwrite',       op='modData',   subOP='',   name='Vpdmodify',   type='VPDmod'                                        ,value=[0,0]),     \


                ]

                #                           startIdx=MCTP byte
packetlistTab = [dict(type='f_mctp',            stardIdx=0,     table=mctpListTab), \
                 dict(type='f_mctp_head',       startIdx=8,     table=mctpMsgTab),  \
                 dict(type='f_mctp_data',       startIdx=12,    table=mctpMsgData), \
                 dict(type='f_mi_ctrl_prim',    startIdx=12,    table=miCtrlMsgData),   \
                 dict(type='f_mi_cmd_set',      startIdx=12,    table=miCmdSetData),    \
                 dict(type='f_packet',          startIdx=-1,    table=Fpacket),    \

                ]
# DSP0236 Table 13 - MCTP Control Message Completion Codes
mctpCtrlComp = dict(SUCCESS                 =       0x00,
                    ERROR                   =       0x01,
                    ERROR_INVALID_DATA      =       0x02,
                    ERROR_INVALID_LENGTH    =       0x03,
                    ERROR_NOT_READY         =       0x04,
                    ERROR_UNSUPPORTED_CMD   =       0x05,
                    COMMAND_SPECIFIC_START  =       0x80,
                    COMMAND_SPECIFIC_END    =       0xFF,
                    )
# MI response code
RespMsgSts = dict(success               =       0x00,
                  MoreProcRequire       =       0x01,
                  InternalErr           =       0x02,
                  InvalidCmdOpCode      =       0x03,
                  InvalidParams         =       0x04,
                  InvalidCmdSize        =       0x05,
                  InvalidCmdInDataSize  =       0x06,
                  AccessDenied          =       0x07,
                  ReservedStart         =       0x08,
                  ReservedEnd           =       0x1F,
                  VpdUpdateExceeded     =       0x20,
                  PCIeInaccessible      =       0x21,
                  ManagEPBuffCleared    =       0x22,
                  EnclosureServiceFail  =       0x23,
                  )

NMI_ConfigGetID = dict(SMBusI2CFrequency = 0x01,
                       HealthStatusChange = 0x02,
                       MCTPTransmissionUnitSize = 0x03,
                      )

def save_history(historyPath=historyPath):
    import readline
    readline.write_history_file(historyPath)

def printMsg(name, message, offset, color):

    # color format : {'mode':'', 'color list':[...]}
    #   mode : original => ignor color list
    #   mode : user     => pop color list, and change specific number color
    headerF = colors['green']
    idxF    = colors['blue']

    if(color['mode'] == 'original'):
        fmt = [colors['original']]*len(message)
    elif(color['mode'] == 'user'):
        fmt = color['color list']
        if(len(fmt) != len(message)):
            LOG.error("printMsg color fmt error")
            fmt = [colors['original']]*len(message)

    buf     = []
    textbuf = ''
    LOG.info(''.center((offset-2),' ') + headerF + '\'{}\' length[{:>d}]:'.format(name, len(message)) + colors['original'])
    LOG.info(idxF + ''.center((offset+6),' ') + '  '.join('{:>02X}'.format(k) for k in range(16)) + colors['original'])
    LOG.info(''.center((offset),' ') + ''.center(68,'-'))
    startIdx = 0
    for k, msg in enumerate(message):
        buf.append(msg)
        if (((k+1) % 16 == 0 ) or (k == len(message)-1) ):
            textbuf += idxF + ''.center(offset,' ') + '{:>03X}'.format(k&(~0xF)) + colors['original'] + ' | '
            textbuf += '  '.join('{}{:>02X}{}'.format(c, k, colors['original']) for c, k in zip(fmt[startIdx:k+1], buf))
            LOG.info(textbuf)
            startIdx = k
            textbuf = ''
            buf = []

def MkParamsErrLocation(Byte, Bit):
    return (((Byte & 0xFFFF) << 8 ) | (Bit & 0b11))

def MkMICtrlPrimitiveCmdParams(params):
    CPSP = 0

    if(params['name'] == 'pause'):      # 0x00
        CPSP = 0x0000
    elif(params['name'] == 'resume'):   # 0x01
        CPSP = 0x0000
    elif(params['name'] == 'abort'):    # 0x02
        CPSP = params['CPAS']&0b11
    elif(params['name'] == 'getState'): # 0x03
        CPSP = params['CESF']&0b1
    elif(params['name'] == 'replay'):   # 0x04
        CPSP = params['RRO']&0xFF
    else:
        LOG.info('unknown MI command name %s' % params['name'])

    return [params['tag']&0xFF] + list(struct.unpack("2B", struct.pack("h", CPSP)))


def MkMIcmdParams(params):
    global NMI_ConfigGetID
    dw0 = 0
    dw1 = 0

    if(params['name'] == 'readMIDS'): # 0x00
        dw0 = (params['CTRLID']&0xFFFF) | ((params['portID']&0xFF)<<16) | ((params['DTYP']&0xFF)<<24)
        dw1 = 0x00
    elif(params['name'] == 'subSystemHSP'): # 0x01
        dw0 = 0
        dw1 = (params['CS']<<31)
    elif(params['name'] == 'controllerHSP'): # 0x02
        dw0 = ((params['SCTLID']&0xFFFF) | ((params['MAXRENT']&0xFF)<<16) | ((params['INCF']&0x01)<<24) | ((params['INCPF']&0x01)<<25) | ((params['INCVF']&0x01)<<26) | ((params['ALL']&0x01)<<31) ) & 0x87FFFFFF
        dw1 = ((params['CSTS']&0x01) | ((params['CTEMP']&0x01)<<1) | ((params['PDLU']&0x01)<<2) | ((params['SPARE']&0x01)<<3) | ((params['CWARN']&0x01)<<4) | ((params['CCF']&0x01)<<31) ) & 0x8000001F
    elif(params['name'] == 'configurationSet'): # 0x03
        if(params['configID'] == NMI_ConfigGetID['SMBusI2CFrequency']): # 0x01
            dw0 = (params['configID']&0xFF) | ((params['SMBusFrequency']&0xF)<<8) | ((params['portID']&0xFF)<<24)
            dw1 = 0x00
        elif(params['configID'] == NMI_ConfigGetID['HealthStatusChange']): # 0x02
            dw0 = 0x00 # not ready
            dw1 = 0x00 # not ready
        elif(params['configID'] == NMI_ConfigGetID['MCTPTransmissionUnitSize']): # 0x03
            dw0 = (params['configID']&0xFF) | ((params['portID']&0xFF)<<24)
            dw1 = (params['MCTPTransmissionUnitSize']&0xFFFF)
        # Undefined ID
        else:
            dw0 = (params['configID']&0xFF) | ((params['portID']&0xFF)<<24)
            dw1 = 0
    elif(params['name'] == 'configurationGet'): # 0x04
        if(params['configID'] == NMI_ConfigGetID['HealthStatusChange']): # 0x02
            dw0 = (params['configID']&0xFF)
            dw1 = 0x00
        else:
            dw0 = (params['configID']&0xFF) | ((params['portID']&0xFF)<<24)
            dw1 = 0x00
    elif(params['name'] == 'vpdRead' or params['name'] == 'vpdWrite' ):    # 0x05, 0x06
        dw0 = params['DOFST'] & 0xFFFF
        dw1 = params['DLEN'] & 0xFFFF
    elif(params['name'] == 'reset'):    # 0x05, 0x06
        dw0 = params['ResetType']<<24 & 0xFF
        dw1 = 0x00
    else:
        LOG.info('unknown MI command name %s' % params['name'])

    return list(struct.unpack("8B", struct.pack("L", ((dw1<<32) | dw0))))

def MkAdminCmdParams(params):
    dw = []
    DW = []
    dw.append( ((params['cmdflag']&0xff)<<8) | ((params['ctrlID']&0xffff)<<16) ) # dw0
    dw.append( (params['NSID']&0xffffffff) )     # dw1
    dw.append( 0x00000000 )     # dw2
    dw.append( 0x00000000 )     # dw3
    dw.append( 0x00000000 )     # dw4
    dw.append( 0x00000000 )     # dw5
    dw.append( (params['DataOffset']&0xffffffff) )     # dw6
    dw.append( (params['DataLength']&0xffffffff) )     # dw7
    dw.append( 0x00000000 )     # dw8
    dw.append( 0x00000000 )     # dw9
    if(params['name'] == 'Identify'):
        dw.append( (params['CNS']&0xff) | ((params['CNTID']&0xffff)<<16) )     # dw10
    else:
        dw.append( 0x00000000 )     # dw10
    dw.append( 0x00000000 )     # dw11
    dw.append( 0x00000000 )     # dw12
    dw.append( 0x00000000 )     # dw13
    dw.append( 0x00000000 )     # dw14
    dw.append( 0x00000000 )     # dw15


    #for offset, k in enumerate(dw):
    for k in enumerate(dw):
        # print("ofst:{0:},k:0x{1:08X}".format(offset, k))
        DW = DW + (list(struct.unpack("4B", struct.pack("I", k))))

    # pop first byte for NVMe Admin command Request Format opcode in cmdAdd func
    DW.pop(0)

    print('DW', DW)

    return DW

# ---------------------------------------------------------------------------------------


# ---------------------------- HSP: Health Status Poll ----------------------------------
cmdListTab = [dict(name='setEPID',              mt=MT_MCTP,     cmdCode=0x01,       paramLen=[2,4]),    \
              dict(name='getEPID',              mt=MT_MCTP,     cmdCode=0x02,       paramLen=[0,4]),    \
              dict(name='getUUID',              mt=MT_MCTP,     cmdCode=0x03,       paramLen=[0,17]),   \
              dict(name='getMCTPVerSprt',       mt=MT_MCTP,     cmdCode=0x04,       paramLen=[0,17]),   \
              dict(name='getMCTPMsgTypeSprt',   mt=MT_MCTP,     cmdCode=0x05,       paramLen=[0,17]),   \
              dict(name='prePareEPdiscovery',   mt=MT_MCTP,     cmdCode=0x0B,       paramLen=[0,17]),   \
              dict(name='EPdiscovery',          mt=MT_MCTP,     cmdCode=0x0C,       paramLen=[0,17]),   \
              dict(name='pause',                mt=MT_MI,       NMIMT=NMIMT_CP,     opCode=0x00),       \
              dict(name='resume',               mt=MT_MI,       NMIMT=NMIMT_CP,     opCode=0x01),       \
              dict(name='abort',                mt=MT_MI,       NMIMT=NMIMT_CP,     opCode=0x02),       \
              dict(name='getState',             mt=MT_MI,       NMIMT=NMIMT_CP,     opCode=0x03),       \
              dict(name='replay',               mt=MT_MI,       NMIMT=NMIMT_CP,     opCode=0x04),       \
              dict(name='readMIDS',             mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x00),       \
              dict(name='subSystemHSP',         mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x01),       \
              dict(name='controllerHSP',        mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x02),       \
              dict(name='configurationSet',     mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x03),       \
              dict(name='configurationGet',     mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x04),       \
              dict(name='vpdRead',              mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x05),       \
              dict(name='vpdWrite',             mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x06),       \
              dict(name='reset',                mt=MT_MI,       NMIMT=NMIMT_MI,     opCode=0x07),       \
              dict(name='GetlogPage',           mt=MT_MI,       NMIMT=NMIMT_ADMIN,  opCode=0x02),       \
              dict(name='Identify',             mt=MT_MI,       NMIMT=NMIMT_ADMIN,  opCode=0x06),       \
              dict(name='GetFeature',           mt=MT_MI,       NMIMT=NMIMT_ADMIN,  opCode=0x0a),       \

              dict(name='replayspecific',       mt=MT_MI,                                  ),       \
              dict(name='iolMCTPSpec',          mt=MT_IOL_MCTP,                            ),       \
              dict(name='iolMISpec'  ,          mt=MT_IOL_MI,                              ),       \

             ]



respMsgTbl = []
for tagIdx in range(0,8):
    item = respMsgDefault.copy()
    respMsgTbl.append(item)

crcTbl = [0x00, 0x07, 0x0E, 0x09, 0x1C, 0x1B, 0x12, 0x15, \
        0x38, 0x3F, 0x36, 0x31, 0x24, 0x23, 0x2A, 0x2D, \
        0x00, 0x70, 0xE0, 0x90, 0xC7, 0xB7, 0x27, 0x57, \
        0x89, 0xF9, 0x69, 0x19, 0x4E, 0x3E, 0xAE, 0xDE]


def showResult(MsgType, slot, tag, NMIMT, psn, msg):
    # LOG.info("MsgType:%d slot:%d NMIMT:%d opcode:%d psn:%d"%(MsgType, slot, NMIMT, opcode, psn))
    LOG.info("Resp: slot-%d tag-%d" % (slot, tag))
    LOG.info ('RAW:')
    LOG.info ([hex(x) for x in msg])

def getPEC(data, crc):
    for value in data:
        crc = value ^ crc
        crc = crcTbl[crc&0x0f] ^ crcTbl[0x10|((crc>>4)&0x0f)]
    return crc

def smb(sa,cmd,op,data):
    if(NO_SMBUS_HARDWARE):
        if op == 'write':
            LOG.info("smb => SA : 0x%02x Cmd : 0x%02x op : %s\n" % (sa, cmd, op))
            printMsg("Data", data, 10, MsgDefault)
            return [0,[0]*10]
        else:
            return [-1,[0]*10]
    else:
        try:
            #with SMBusWrapper(5) as bus:            
            with SMBusWrapper(0) as bus:                
                crc = getPEC([sa*2,cmd],0x00)
                if op == 'write':
                    crc = getPEC(data,crc)
                    data.append(crc)

                    if SMBUS_TX_LOG:
                        LOG.info ("[SMB tx]\n----------------")
                        LOG.info ("sa:" + hex(sa) + ", cmd:" + hex(cmd))                  
                        LOG.info ([hex(x) for x in data])  
                        LOG.info ("")

                    bus.write_i2c_block_data(sa, cmd, data)

                    return [0, []]
                else:
                    if cmd == 0x0f:                        
                        
                        # print("rd1")
                        data1 = bus.read_i2c_block_data(sa, cmd, 0x03) #0x47)                        
                        length = data1[2]
                        data2 = bus.read_i2c_block_data(sa, cmd, length+1)
                        data = data1 + data2
                        #data = data[0:length+2]


                        # print("rd1")
                        #data = bus.read_i2c_block_data(sa, cmd, 0x20) #0x47)                        
                        #length = data[0]
                        #data = data[0:length+2]
                    else:
                        #data = bus.read_i2c_block_data(sa, cmd, len(data)+1)
                        # print("rd2")
                        data = bus.read_i2c_block_data(sa, cmd, 0x05)
                    crc = 0
                    crc = getPEC(data[0:-1],crc)
                    print("crc:", hex(crc))
                    
                    # print("rd3")

                    if SMBUS_RX_LOG:
                        LOG.info ("[SMB rx]\n----------------")                    
                        LOG.info ([hex(x) for x in data])                    
                        LOG.info ("")
                    
                    if data[0] > 0 and data[0] == len(data)-2 and crc == data[-1]:

                        #LOG.debug ("Response:")
                        #LOG.debug ("Length - %02x" % (data[0]))
                        #LOG.debug ("Source SA - %02x" % (data[1]))
                        #LOG.debug ("MCTP Header:")
                        #LOG.debug ("\tVersion - %02x" % (data[2]))
                        #LOG.debug ("\tconfig.destEPID - %02x" % (data[3]))
                        #LOG.debug ("\tconfig.srcEPID - %02x" % (data[4]))
                        #LOG.debug ("\tSOM.EOM.PSN.TO.TAG|%1x.%1x.%1x.%1x.%1X" % ((data[5]&0x80)>>7, (data[5]&0x40)>>6, (data[5]&0x30)>>4, (data[5]&0x08)>>3, (data[5]&0x07)>>0))
                                                                       
                        return [0,data[0:-1]]
                    return [-1,data]
        except Exception as e:
            LOG.debug(e)
            return [-1,[]]

# som: start of message
# eom: end of message
# seq: packet sequence number
# to: tag owner
# tag: message tag
def mctp_header(epid, som, eom, seq, to, tag):
    return [0x1, epid, srcEPID, (tag<<0)|(to<<3)|(seq<<4)|(eom<<6)|(som<<7)]

def msg_mctp_header(cmd):
    mt = 0
    ic = 0
    Rq = 1
    D = 0
    InstanceID = 0
    return [mt|ic<<7, Rq<<7 | D<<6 | InstanceID, cmd]

# mt: message type: this filed shall be set to 4h in all NVMe-MI messages
# ic: integrity check, should be set to 1
# csi: command slot identifier
# nmimt: NVMe-MI Message Type
#   1: NVMe-MI Command
#   2: NVMe Admin Command
#   4: PCIe Command
# ROR: Request or Response, 0 for Request Messages, 1 for Response Messages
def msg_mi_header(csi, nmimt):
    mt = MT_MI    #4
    ic = 1
    ror = 0
    meb = 0
    return [mt|ic<<7, csi|(nmimt<<3)|(ror<<7), meb, 0]

def crc2ic(crc):
    return list(struct.unpack("4B", struct.pack("I", crc)))


MsgDefault = {'mode':'original'}

colors = dict(original='\033[1;0m',
              gray    ='\033[1;30m',
              red     ='\033[1;31m',
              green   ='\033[1;32m',
              yellow  ='\033[1;33m',
              blue    ='\033[1;34m',
              magenta ='\033[1;35m',
              cyan    ='\033[1;36m',
              white   ='\033[1;37m')

