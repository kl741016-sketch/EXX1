#!/usr/bin/python
import sys
import os
import os.path
import readline
import re
import struct
from crc32c import crc32c
from smbus2 import SMBusWrapper
from time import sleep
import time
import threading
import atexit
import rlcompleter
import iol_test as iol
import config
import traceback
import shutil
from datetime import datetime, timedelta
# import logging
from mylog import MyLog
import threadctrl
import subprocess
import random
# from ctypes import *
import ctypes
from nvmeMiStruct import *
import AdminMi

def popTag():
    for idx in range(0,8):
        if config.gVar['tagMask'] & (1<<idx):
            config.gVar['tagMask'] = config.gVar['tagMask'] & ~(1<<idx)
            return idx
    return -1

def pushTag(tag):
    if config.gVar['tagMask'] & (1<<tag):
        LOG.error ("Error: tag not release while pushTag")
    config.gVar['tagMask'] = config.gVar['tagMask'] | (1<<tag)


def cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    cmd = config.cmdDefault.copy()
    for cmdList in config.cmdListTab:
        if name.lower() == cmdList['name'].lower():
            if cmdList['mt'] == config.MT_MCTP:
                cmd['reqMsg'] = config.msg_mctp_header(cmdList['cmdCode']) + params
                break
            elif cmdList['mt'] == config.MT_MI:
                cmd['isMICmd'] = True
                cmd['reqMsg'] = config.msg_mi_header(slot, cmdList['NMIMT'])
                if cmdList['NMIMT'] == config.NMIMT_CP:
                    cmd['isMICP'] = True
                    cmd['reqMsg'] = cmd['reqMsg'] + [cmdList['opCode']] + params
                elif cmdList['NMIMT'] == config.NMIMT_MI:
                    cmd['reqMsg'] = cmd['reqMsg'] + [cmdList['opCode'], 0, 0, 0] + params
                elif cmdList['NMIMT'] == config.NMIMT_ADMIN:
                    cmd['reqMsg'] = cmd['reqMsg'] + [cmdList['opCode']] + params
                break

    if len(cmd['reqMsg']) > 0:
        if cmd['reqMsg'][0] & 0x80:
            # crc32c
            crc = crc32c(0xFFFFFFFF, cmd['reqMsg'])
            cmd['reqMsg'] = cmd['reqMsg'] + config.crc2ic(crc)
        #
        cmd['name'] = name
        cmd['sa'] = sa
        cmd['epid'] = epid
        cmd['slot'] = slot
        cmd['lenIdx'] = 0
        cmd['length'] = len(cmd['reqMsg'])
        cmd['time'] = time.time()+delay
        cmd['respCheck'] = respCheck
        cmd['checkin'] = {'Enable' : False}
        # LOG.info(name)
        # iol.printMsg('\'reqMsg\'', cmd['reqMsg'], 5, config.MsgDefault)
        # return 0
        config.gVar['cmdIdle'].append(cmd)

    return 0



def cmd_mctp_ctl(params):
    if len(params) < 1:
        LOG.info ("Use: mctp_ctl <cmd> [arg...]")
        return -1

    msgHeader = config.msg_mctp_header(params[0])
    msg = msgHeader + params[1:3]
    mctpPacket = [len(msg)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0x0) + msg
    result = config.smb(config.SA_MI, 0x0F, 'write', mctpPacket)
    sleep(1)
    retry = 1
    if result[0] == 0:
        result = [-1,[]]
        while (result[0] < 0) and (retry > 0):
            retry = retry - 1
            result = config.smb(config.SA_MI, 0x0F, 'read', [0])
            sleep(0.02)
        if result[0] >= 0:
            LOG.info ("MCTP Control Msg Response:")
            LOG.info ("\tMsg Type - %02x" % (result[1][6]))
            LOG.info ("\tFlag - %02x" % (result[1][7]))
            LOG.info ("\tCommand Code - %02x" % (result[1][8]))
            LOG.info ("\tCompletion Code - %02x" % (result[1][9]))
            if result[1][9] == 0x00:
                if result[1][8] == 0x01:
                    # SET EPID
                    LOG.info (result[1])
                    if result[1][10] & 0x30 == 0:
                        LOG.info ("\tEID assignment accepted")
                        LOG.info ("\tEID = %02x" % (result[1][11]))
                        config.destEPID = result[1][11]
                elif result[1][8] == 0x02:
                    # Get EPID
                    LOG.info (result[1][9])
                elif result[1][8] == 0x03:
                    # Get UUID
                    LOG.info (result[1][9])
                elif result[1][8] == 0x04:
                    # Get MCTP Version Support
                    LOG.info (result[1][9])
                elif result[1][8] == 0x05:
                    # Get Mesage Type Support
                    LOG.info (result[1][9])
                else:
                    LOG.info (result[1][9])
            else:
                LOG.info ("")
    return result[0]

def cmd_ad_cmd(params):
    # msg_mi_header(csi, nmimt):

    #if len(params) == 0:
    #    return -1

    #LOG.info (params)

    miHeader = config.msg_mi_header(config.CSI_SLOT0, config.NMIMT_ADMIN)

    if 0:
        #get log page           0x2
        opCode      = [0x02, 0x00, 0x00, 0x00]
        sqe_DW1     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW2     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW3     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW4     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW5     = [0x00, 0x00, 0x00, 0x00]

        data_offset = [0x00, 0x00, 0x00, 0x00]
        data_length = [0x00, 0x00, 0x00, 0x00]
        reserved0   = [0x00, 0x00, 0x00, 0x00]
        reserved1   = [0x00, 0x00, 0x00, 0x00]

        sqe_DW10    = [0x01, 0x00, 0x00, 0x00]
        sqe_DW11    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW12    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW13    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW14    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW15    = [0x00, 0x00, 0x00, 0x00]

    if 1:
        #identify           0x6
        opCode      = [0x06, 0x00, 0x00, 0x00]
        sqe_DW1     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW2     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW3     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW4     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW5     = [0x00, 0x00, 0x00, 0x00]

        data_offset = [0x00, 0x00, 0x00, 0x00]
        data_length = [0x00, 0x00, 0x00, 0x00]
        reserved0   = [0x00, 0x00, 0x00, 0x00]
        reserved1   = [0x00, 0x00, 0x00, 0x00]

        sqe_DW10    = [0x01, 0x00, 0x00, 0x00]
        sqe_DW11    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW12    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW13    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW14    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW15    = [0x00, 0x00, 0x00, 0x00]

    if 0:
        #device self test   0x14
        opCode      = [0x14, 0x00, 0x00, 0x00]
        sqe_DW1     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW2     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW3     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW4     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW5     = [0x00, 0x00, 0x00, 0x00]

        data_offset = [0x00, 0x00, 0x00, 0x00]
        data_length = [0x00, 0x00, 0x00, 0x00]
        reserved0   = [0x00, 0x00, 0x00, 0x00]
        reserved1   = [0x00, 0x00, 0x00, 0x00]

        sqe_DW10    = [0x01, 0x00, 0x00, 0x00]
        sqe_DW11    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW12    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW13    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW14    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW15    = [0x00, 0x00, 0x00, 0x00]

    if 0:
        #sanitize   0x84
        opCode      = [0x84, 0x00, 0x00, 0x00]
        sqe_DW1     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW2     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW3     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW4     = [0x00, 0x00, 0x00, 0x00]
        sqe_DW5     = [0x00, 0x00, 0x00, 0x00]

        data_offset = [0x00, 0x00, 0x00, 0x00]
        data_length = [0x00, 0x00, 0x00, 0x00]
        reserved0   = [0x00, 0x00, 0x00, 0x00]
        reserved1   = [0x00, 0x00, 0x00, 0x00]

        sqe_DW10    = [0x02, 0x00, 0x00, 0x00]
        sqe_DW11    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW12    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW13    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW14    = [0x00, 0x00, 0x00, 0x00]
        sqe_DW15    = [0x00, 0x00, 0x00, 0x00]    

    miData = miHeader + opCode + \
             sqe_DW1 + sqe_DW2 + sqe_DW3 + sqe_DW4 + sqe_DW5 + \
             data_offset + data_length + reserved0 + reserved1 + \
             sqe_DW10 + sqe_DW11 + sqe_DW12 + sqe_DW13 + sqe_DW14 + sqe_DW15

    crc = crc32c(0xFFFFFFFF, miData)    
    miData = miData + config.crc2ic(crc)

    #LOG.info ([hex(x) for x in miData])

    if 1:
        LOG.info("OB SMBUS send")                        

        MicmdListLen = len(miData)
        LOG.info("MiCmdListLen: %d" % MicmdListLen)  #24

        #LOG.info ([hex(x) for x in miData])
        
        # SMBUS multiple packet send
        if 1:
            txIdx = 0
            som = 1
            eom = 1
            seq = 0

            while 1:
                print("send - seq:%d - (%d/%d) " % (seq, txIdx, MicmdListLen))

                # config.packetSizeMax = 24
                if( MicmdListLen - txIdx > config.packetSizeMax):
                    eom = 0

                    SubMctpData = [0x1D, (config.SA_CB<<1)+1] + config.mctp_header(0,som,eom,seq,1,0) + miData[txIdx:txIdx+24]
                    result = config.smb(config.SA_MI, 0x0F, 'write', SubMctpData)                    

                    som = 0
                    seq = seq + 1
                    txIdx = txIdx + config.packetSizeMax

                    if seq == 4:
                        seq = 0
                else:
                    eom = 1
                    SubMctpData = [len(miData)+5-txIdx, (config.SA_CB<<1)+1] + config.mctp_header(0,som,eom,seq,1,0) + miData[txIdx:]
                    result = config.smb(config.SA_MI, 0x0F, 'write', SubMctpData)
                    break            

        print("send done")

        # receive
        rx_msg = []
        rx_tried = 0

        while 1:
            result = config.smb(config.SA_MI, 0x0F, 'read', [0])
            if result[0] >= 0:
                som = (result[1][5]&0x80) >> 7
                eom = (result[1][5]&0x40) >> 6
                msg = result[1][6:]                

                if som == 1:
                    rx_msg = msg
                else:
                    rx_msg = rx_msg + msg

                if eom == 1:
                    break                        

            rx_tried = rx_tried + 1            

            if rx_tried > 200:
                print("timeout")
                break

            sleep(0.010)

        #MiResponse = Command_RespMsg_s()

        # Don't how to do from list to object typecast
        #MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
        #MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

        print("cmd done")
    else:

        mctpData = [len(miData)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + miData    
        mctpData = [len(miData)+5, (config.SA_CB<<1)+1] + miData    

        result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
        
        retry = 5
        responseSize = 12
        if result[0] == 0:
            result = [-1,[]]
            while (result[0] < 0) and (retry > 0):
                retry = retry - 1
                result = config.smb(config.SA_MI, 0x0F, 'read', [0]*(6+responseSize)) # 6(mctp header)
                sleep(0.02)
        LOG.info (result[1])

    return result[0]

def cmd_mi_cmd(params):

    # msg_mi_header(csi, nmimt):

    if len(params) == 0:
        return -1

    LOG.info (params)
    NMIMT = params[0]
    #Control Primiive= 0h
    #NVMe-MI Command= 1h
    #NVMe Admin Command= 2h
    #PCIe Command= 4h
    miHeader = config.msg_mi_header(config.CSI_SLOT1, NMIMT)
    if NMIMT == config.NMIMT_CP:
        print("Control Primitive Command")
        opCode = [params[1]]
        #Pause:0h
        #Resume:1h
        #Abort:2h
        #Get State:3h
        #Replay:4h
        Tag = [0x00]
        Cpsp = [params[2], 0x00]
        #Pause, Resume, Abort:
        #   reserved
        #Get State: 
        #   Bit 00 Clear Error State Flags Sets to 1b
        #Replay:
        #   Bit 07:00 Response Replay Offset

        miData = miHeader + opCode + Tag + Cpsp
    elif NMIMT == config.NMIMT_MI:
        print("MI Command")
        opCode = [params[1], 0x00, 0x00, 0x00]
        reqDW0 = [params[2], 0x00, 0x00, params[3]]
        reqDW1 = [0x00, 0x00, 0x00, 0x00]
        miData = miHeader + opCode + reqDW0 + reqDW1
    elif NMIMT == config.NMIMT_ADMIN:
        print("Admin Command")
    elif NMIMT == config.NMIMT_PCIE:
        print("PCIe Command")
    
    #crc = crc32c(0xFFFFFFFF, miHeader+opCode+reqDW0+reqDW1)
    #miData = miHeader + opCode + reqDW0 + reqDW1 + config.crc2ic(crc)

    crc = crc32c(0xFFFFFFFF, miData)
    miData = miData + config.crc2ic(crc)

    mctpData = [len(miData)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + miData
    #print(mctpData)
    result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
    sleep(0.5)
    retry = 1
    responseSize = 12
    if result[0] == 0:
        result = [-1,[]]
        while (result[0] < 0) and (retry > 0):
            retry = retry - 1
            result = config.smb(config.SA_MI, 0x0F, 'read', [0]*(6+responseSize)) # 6(mctp header)
            sleep(0.02)
    
    #LOG.info (result[1])
    
    LOG.info ([hex(x) for x in result[1]])

    return result[0]

def cmd_mi_test1(params):
    # cmdAdd('setEPID', [], 0x1D, 0, 0, 0, {'Enable':True})
    # cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('getUUID', [], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('getMCTPVerSprt', [0xFF], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('getMCTPMsgTypeSprt', [], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':False})

    #cmdAdd('getEPID', [], 0x1D, 0, 0, 0,  {'Enable':False})
#     cmdAdd('getUUID', [], 0x1D, 0, 0, 0)
#     cmdAdd('configurationSet', [0x01, 0x02, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0)
#     cmdAdd('vpdWrite', [0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00] + range(0,0x100), 0x1D, 0, 0, 0)
#     delay = 0
    # cmdAdd('vpdRead', [0x01, 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0,  {'Enable':False})
    # cmdAdd('vpdRead', [0x04, 0x01, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0)
#     delay += 1
    # cmdAdd('replay', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0.5,  {'Enable':False})

    # cmdAdd('configurationSet', [0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('vpdWrite', [0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00] + range(0,0x100), 0x1D, 0, 0, 0, {'Enable':False})

    # This is the original dump of the ddr4 vpd data
    ddr4vpd = [00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
               00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
               00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
               00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
               0x04, 0xcb, 0x00, 0x15, 0x47, 0xa0, 0x75, 0x00, 0x00, 0x44, 0x44, 0x52, 0x34, 0x20, 0x32, 0x34,
               0x30, 0x30, 0x20, 0x32, 0x4f, 0x5a, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00, 0x02, 0xb5,
               0xff, 0x31, 0x32, 0x30, 0x38, 0x35, 0x30, 0x35, 0x32, 0x30, 0x33, 0x00, 0x00, 0x00, 0x00, 0x00,

               0x58, 0x34, 0x30, 0x30, 0x34, 0x39, 0x53, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
               0x0c, 0x4a, 0x05, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x94, 0x00, 0x00, 0x07, 0x10, 0x02, 0x00,
               0x00, 0x6b, 0x6b, 0x6b, 0x11, 0x00, 0x6b, 0x20, 0x08, 0x00, 0x05, 0x70, 0x03, 0x00, 0xa8, 0x1b,
               0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9c, 0xb4, 0xc9, 0xc9, 0xc9, 0xc9, 0xd6,
               00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
               00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
               00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
               0x05, 00, 00, 00, 00, 00, 00, 0x18, 00, 00, 00, 00, 00, 00, 00, 00,
               00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00]
    cmdAdd('vpdWrite', [0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00] + ddr4vpd, 0x1D, 0, 0, 0, {'Enable':False})

    # ddr4vpd = [0x00]
    # Hset = dict(name='vpdWrite', DOFST= 0, DLEN=0x1)
    # Hparams = config.MkMIcmdParams(Hset)
    # Hparams = Hparams + ddr4vpd
    # cmdAdd('vpdWrite', Hparams, 0x1D, 0, 0, 0, {'Enable':False, 'list':[], 'note':''})
    # #
    # #
    # Hset = dict(name='vpdRead', DOFST= 0, DLEN=0x100)
    # Hparams = config.MkMIcmdParams(Hset)
    # cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':False, 'list':[], 'note':''})

    # Hset = dict(name='reset', ResetType= 0)
    # Hparams = config.MkMIcmdParams(Hset)
    # cmdAdd('reset', Hparams, 0x1D, 0, 1, 0, {'Enable':False, 'list':[], 'note':''})

    # cmdAdd('vpdWrite', [0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00] +[0]*0x100, 0x1D, 0, 0, 0, {'Enable':False})
    #
    # Hset = dict(name='vpdRead', DOFST= 0, DLEN=0x100)
    # Hparams = config.MkMIcmdParams(Hset)
    # cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':False, 'list':[], 'note':''})
    # checklist = []

    # cmdAdd('vpdRead', [0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('pause', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('abort', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':False})

    # cmdAdd('vpdRead', [0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00], 0x1D, 0, 1, 0, {'Enable':False})
    # cmdAdd('abort', [0x00, 0x00, 0x00], 0x1D, 0, 1, 0, {'Enable':False})
    # cmdAdd('resume', [0x00, 0x00, 0x00], 0x1D, 0, 0, 3, {'Enable':False})

    # cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 1, 0, {'Enable':False})
    #
    # Hset = dict(name='getState', CESF=0, tag=0)
    # Hparams = config.MkMICtrlPrimitiveCmdParams(Hset)
    # cmdAdd('getState', Hparams, 0x1D, 0, 0, 0, {'Enable':False})
    # cmdAdd('getState', Hparams, 0x1D, 0, 1, 0, {'Enable':False})

    #
    # cmdAdd('replay', [0x00, 0x00, 0x00], 0x1D, 0, 0, 3, {'Enable':False})
    #
    # Hset = dict(name='controllerHSP', SCTLID=0, MAXRENT=0x111, INCF=1, INCPF=1, INCVF=1, ALL=1,\
    #                                   CSTS=1, CTEMP=1, PDLU=1, SPARE=1, CWARN=1, CCF=1)
    # Hparams = config.MkMIcmdParams(Hset)
    # print(Hparams)
    # cmdAdd('controllerHSP', Hparams, 0x1D, 0, 0, 0, {'Enable':False, 'list':[], 'note':''})

    # Hset = dict(name='subSystemHSP', CS=0)
    # Hparams = config.MkMIcmdParams(Hset)
    # print(Hparams)
    # cmdAdd('subSystemHSP', Hparams, 0x1D, 0, 0, 0, {'Enable':False, 'list':[], 'note':''})

    # Hset = dict(name='Identify', NSID=0xffffffff, cmdflag=0x00, ctrlID=0x00, DataOffset=0x00, DataLength=0x1000, CNS=0x00, CNTID=0x00)
    # Hparams = config.MkAdminCmdParams(Hset)
    # cmdAdd('Identify', Hparams, 0x1D, 0, 0, 0, {'Enable':False, 'list':[], 'note':''})

    return 0

def cmd_reset_test(params):

    return 0

def cmd_mi_test(params):
    miHeader = config.msg_mi_header(0, 1)
    data = []
    for value in range(0,1024):
        data.append(value & 0xFF)
    crc = crc32c(0xFFFFFFFF, miHeader+data)
    miData = miHeader + data + config.crc2ic(crc)
    lenIdx = 0
    psn = 0
    while lenIdx < len(miData):
        SOM = 0
        EOM = 0
        if lenIdx == 0:
            SOM = 1
        if lenIdx + config.packetSizeMax >= len(miData):
            EOM = 1
        length = len(miData) - lenIdx
        if length > config.packetSizeMax:
            length = config.packetSizeMax
        mctpData = [length+5, (config.SA_CB<<1)+1] + config.mctp_header(0, SOM,EOM,psn%4,1,0) + miData[lenIdx:lenIdx+length]
        psn = psn + 1
        result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
        sleep(0.01)
        lenIdx += length
    EOM = False
    result = [0, []]
    miDataResp = []
    while (EOM == False) and (result[0] == 0):
        retry = 5
        result = [-1,[]]
        while (result[0] < 0) and (retry > 0):
            retry = retry - 1
            result = config.smb(config.SA_MI, 0x0F, 'read', [0]) # 6(mctp header)
            LOG.info (">>>%d" % (result[0]))
            sleep(0.01)
        if result[0] == 0:
            EOM = result[1][5]&0x40
            miDataResp = miDataResp+result[1][6:]
            #LOG.info ([hex(x) for x in miDataResp])
        else:
            break
    crc = crc32c(0xFFFFFFFF, miDataResp[0:-4])
    if crc == struct.unpack("<I", bytearray(miDataResp[-4:]))[0]:
        LOG.info ("crc ok")
    else :
        LOG.info ("crc ng")
    return result[0]

def cmd_mi_ctl(params):
    if len(params) < 4:
        LOG.info ("Use: control <opcode> <tag> <cpsrL> <cpsrH>")
        return -1
    # CSI:0, NMIMT:Control, ROR: Request,
    miHeader = config.msg_mi_header(0, 0)
    opCode = [params[0], params[1], params[2], params[3]]
    crc = crc32c(0xFFFFFFFF, miHeader+opCode)
    miData = miHeader + opCode + config.crc2ic(crc)
    mctpData = [len(miData)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + miData
    result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
    retry = 5
    if result[0] == 0:
        result = [-1,[]]
        while (result[0] < 0) and (retry > 0):
            retry = retry - 1
            result = config.smb(config.SA_MI, 0x0F, 'read', [0]*18) # 18 = 6(mctp header) + 12(mi control response data)
            sleep(0.02)
        if result[0] >= 0:
            LOG.info ("Response:\nStatus: 0x%02X\nTag: 0x%02X\nCPSR: 0x%04X\n" % (result[1][10], result[1][11], result[1][12]+result[1][13]<<8))
        LOG.info (result)
    return result[0]
def cmd_br_reset(params):
    result = config.smb(config.SA_MI, 0x01, 'write', [])
    return result[0]

def cmd_arp_prepare(params):
    result = config.smb(config.SA_ARP, 0x01, 'write', [])
    return result[0]
def cmd_arp_reset(params):
    result = config.smb(config.SA_ARP, 0x02, 'write', [])
    return result[0]

def cmd_mi_basic(params):
    if len(params) < 1:
        LOG.info ("use: basic cmd_code")
        return -1
    elif not isinstance(params[0], int):
        LOG.info ("Invalid cmd_code %s" % params[0])
        return -1

    LOG.info("MI Basic: %x" % params[0])

    result = config.smb(0x6A, params[0], 'read', [0]*18)

    iol.printMsg('\'Response\'', result[1], 5, config.MsgDefault)

    return result[0]


def cmd_arp_udid(params):
    print("kyle")
    if len(params) < 1:
        print("00")
        LOG.info ("use: arp_udid newSA")
        return -1
    elif not isinstance(params[0], int):
        print("01")
        LOG.info ("Invalid new SA address %s" % params[0])
        return -1

    result = config.smb(config.SA_ARP, 0x03, 'read', [0]*18)
    if result[0] >= 0:
        print("1111")
        LOG.info ([hex(x) for x in result[1]])
        data = result[1]
        data[-1] = params[0]
        result = config.smb(config.SA_ARP, 0x04, 'write', data)
        if result[0] >=0:
            print("2222")
            if (data[13] & 0xC0) == 0x80:
                print("3333")
                # UDID Type is Management EndPoint
                config.SA_MI = params[0]
                LOG.info ("MI SA change to 0x%02X" % (config.SA_MI))
            return 0
        else:
            return -1
    else:
        return result[0]

def cmd_basic(params):
    bSA = 0x6A
    cmdcode = params[0]
    length  = params[1]

    # result = smb(bSA, cmdcode, 'write', [])
    result = config.smb(bSA, cmdcode, 'read', [0]*length)

    print(result[1])
    print("read:")
    try:
        for i in range(length):
            print ("{:02X}".format(result[1][i]))
    except:
        print("no data")
    return result[0]

# def showResult(MsgType, NMIMT, opcode, psn, msg):
#     LOG.debug("MsgType:%d NMIMT:%d opcode:%d psn:%d"%(MsgType, NMIMT, opcode, psn))
#     for cmdList in config.cmdListTab:
#         if (MsgType == cmdList['mt'] and MsgType == config.MT_MCTP and cmdList['mt'] == config.MT_MCTP):
#             if(opcode == cmdList['cmdCode']):
#                 LOG.info("Resp: cmd-%s "%(cmdList['name']))
#         elif (MsgType == cmdList['mt'] and MsgType == config.MT_MI and cmdList['mt'] == config.MT_MI):
#             if 'opCode' in cmdList:
#                 if(opcode == cmdList['opCode'] and NMIMT == cmdList['NMIMT']):
#                     LOG.info("Resp: cmd-%s "%(cmdList['name']))
#     LOG.info ('RAW:')
#     LOG.info ([hex(x) for x in msg])

def job():
    prevSlot = 1
    replay = 0
    lastCmd = [{},{}]
    while config.threadRun:
        if config.threadNormal:
            if ((config.gVar['issueCnt'] != config.gVar['cplCnt']) or len(config.gVar['cmdIdle']) > 0):
                if len(config.gVar['cmdIdle']) > 0:
                    tag = popTag()
                    if tag >= 0:
                        cmdValid = False
                        i = 0
                        # LOG.info(config.gVar['cmdIdle'])
                        for i, sniffCmd in enumerate(config.gVar['cmdIdle']):
                            if time.time() < sniffCmd['time']:
                                continue
                            if sniffCmd['isMICmd'] == False:
                                # MCTP control
                                cmdValid = True
                                break
                            else:
                                if prevSlot == 0 and sniffCmd['slot'] == 1:
                                    if sniffCmd['isMICP'] == True or config.gVar['miSlotMask'] & 0x02:
                                        prevSlot = 1
                                        cmdValid = True
                                        break
                                elif prevSlot == 1 and sniffCmd['slot'] == 0:
                                    if sniffCmd['isMICP'] == True or config.gVar['miSlotMask'] & 0x01:
                                        prevSlot = 0
                                        cmdValid = True
                                        break


                        if cmdValid == True:
                            cmd = config.gVar['cmdIdle'].pop(i)
                            if cmd['isMICmd'] == True and cmd['isMICP'] == False:
                                config.gVar['miSlotMask'] = config.gVar['miSlotMask'] & ~(1<<cmd['slot'])
                                lastCmd[cmd['slot']] = cmd
                            # cmd['time'] = time.time()
                            # LOG.info('\'time cmd\': {}'.format( time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(cmd['time']))))
                            cmd['time'] = datetime.now()
                            config.gVar['cmdRun'].append(cmd)
                            config.gVar['issueCnt'] = config.gVar['issueCnt'] + 1

                            cmd['tag'] = tag
                            lenIdx = 0
                            psn = 0
                            length = len(cmd['reqMsg'])
                            while lenIdx < length:
                                som = 0
                                eom = 0
                                lenTmp = length - lenIdx
                                if lenTmp > config.packetSizeMax:
                                    lenTmp = config.packetSizeMax
                                if lenIdx == 0:
                                    som = 1
                                if lenIdx + lenTmp >= length:
                                    eom = 1

                                mctpHdr = config.mctp_header(cmd['epid'],som, eom, psn%4, 1, tag)
                                packet = []
                                # LOG.info(mctpHdr)
                                packet = packet + [lenTmp+5, (config.SA_CB<<1)+1] + mctpHdr + cmd['reqMsg'][lenIdx:lenIdx+lenTmp]
                                lenIdx = lenIdx + lenTmp
                                psn = psn + 1

                                if cmd['isMICP']:
                                    pcktCnt = len(config.gVar['reqPacket'])
                                    config.gVar['reqPacket'].insert(pcktCnt/2, packet)
                                else:
                                    config.gVar['reqPacket'].append(packet)
                                LOG.info("Req: cmd-%s slot-%d tag-%d" % (cmd['name'], cmd['slot'], cmd['tag']))
                                iol.printMsg('packet', packet, 10, config.MsgDefault)
                            iol.printMsg(cmd['name'] + ' reqMsg', cmd['reqMsg'], 10, config.MsgDefault)
                                # LOG.info([hex(x) for x in packet])

                            # start transmit to EP
                            config.gVar['transmit'] = True

                        else:
                            pushTag(tag)
                            if prevSlot == 0:
                                prevSlot = 1
                            else:
                                prevSlot = 0
                                # LOG.info [hex(x) for x in packet]
                # Timeout check
                for i, cmd in enumerate(config.gVar['cmdRun']):
                    delta = datetime.now()-cmd['time']
                    if  (delta.total_seconds() *1000) > config.TimeOutDefault: # 126 milliseconds
                        # LOG.info('\'time now\': {}'.format( time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(time.time()))))
                        LOG.error ("%s > %d timeout" % (cmd['name'], config.TimeOutDefault))
                        iol.iolcmdTimeout(cmd)
                        pushTag(cmd['tag'])
                        config.gVar['miSlotMask'] = config.gVar['miSlotMask'] | (1<<cmd['slot'])
                        config.gVar['cmdRun'].pop(i)
                        config.gVar['cplCnt'] = config.gVar['cplCnt'] + 1
                        break


                # if len(config.gVar['reqPacket']) > 0:
                #     print("{} {} {}".format(config.gVar['cmdRun'][0]['name'], config.gVar['cmdRun'][0]['tag'],datetime.now()))
                #     config.smb(config.SA_MI, 0x0F, 'write', config.gVar['reqPacket'].pop(0))
                #     #sleep(0.002)

                # Receive Msg
                if config.gVar['issueCnt'] != config.gVar['cplCnt']:
                    # LOG.info('issue : %d cpl : %d' % (config.gVar['issueCnt'], config.gVar['cplCnt'])
                    result = config.smb(config.SA_MI, 0x0F, 'read', [0])
                    if result[0] >= 0:
                        # Do not print get state
                        config.showResult((result[1][6] & 0b01111111), (result[1][7] & 0b00000001), (result[1][5]&0x07), ((result[1][7] & 0b01111000)>>3), ((result[1][5]&0x30) >> 4), result[1][6:])
                        # if(config.pollingState['enable'] == 0 and (result[1][6] & 0b01111111 == 4) and (result[1][10] == 0x03)):
                        #     LOG.info ('RAW:')
                        #     LOG.info ([hex(x) for x in result[1]])
                        epid = result[1][3]
                        som = (result[1][5]&0x80) >> 7
                        eom = (result[1][5]&0x40) >> 6
                        psn = (result[1][5]&0x30) >> 4
                        to =  (result[1][5]%0x08) >> 3
                        tag = (result[1][5]&0x07) >> 0
                        msg = result[1][6:]
                        if epid == config.srcEPID and to == 0 and tag < 8:
                            if som == 1 and config.respMsgTbl[tag]['som'] == 0:
                                config.respMsgTbl[tag]['som'] = 1
                                config.respMsgTbl[tag]['psn'] = psn
                                config.respMsgTbl[tag]['msg'] = msg
                            elif som == 0 and config.respMsgTbl[tag]['som'] == 1:
                                if (psn+4 - config.respMsgTbl[tag]['psn']) % 4 == 1:
                                    config.respMsgTbl[tag]['msg'] = config.respMsgTbl[tag]['msg'] + msg
                                    config.respMsgTbl[tag]['psn'] = psn
                                else:
                                    config.respMsgTbl[tag]['som'] = 0
                            if eom == 1:
                                config.respMsgTbl[tag]['som'] = 0  # done

                                msgValid = False
                                if config.respMsgTbl[tag]['msg'][0] & 0x80:
                                    crc = crc32c(0xFFFFFFFF, config.respMsgTbl[tag]['msg'][0:-4])
                                    if crc == struct.unpack("<I", bytearray(config.respMsgTbl[tag]['msg'][-4:]))[0]:
                                        msgValid = True
                                    else:
                                        LOG.error ("CRC Error HOST[{0:08X}]DEV[{1:08X}]".format(crc, struct.unpack("<I", bytearray(config.respMsgTbl[tag]['msg'][-4:]))[0]))
                                        # LOG.error ([hex(x) for x in config.respMsgTbl[tag]['msg']])
                                        iol.printMsg('recMsg', config.respMsgTbl[tag]['msg'], 5, config.MsgDefault)
                                else:
                                    msgValid = True
                                if msgValid == True:
                                    for i, cmd in enumerate(config.gVar['cmdRun']):
                                        if cmd['tag'] == tag:
                                            cmd = config.gVar['cmdRun'].pop(i)
                                            cmd['respMsg'] = config.respMsgTbl[tag]['msg']
                                            config.gVar['cmdDone'].append(cmd)
                                            config.gVar['cplCnt'] = config.gVar['cplCnt'] + 1
                                            break

                        sleep(0.001)
                    else:
                        sleep(0.001)

                if len(config.gVar['cmdDone']) > 0:
                    cmd = config.gVar['cmdDone'].pop(0)
                    # update cmd respMsg
                    # Replay
                    if (cmd['name'] == 'replay' and cmd['respMsg'][6] == True):
                        config.gVar['issueCnt'] = config.gVar['issueCnt'] + 1
                        config.gVar['cmdRun'].append(lastCmd[cmd['slot']])
                        replay = 1

                    if (cmd['isMICmd'] == True) and (cmd['isMICP'] == False):
                        config.gVar['miSlotMask'] = config.gVar['miSlotMask'] | (1<<cmd['slot'])

                    # Not print get state poll message
                    if(config.pollingState['enable'] == False and cmd['name'] == 'getState'):
                        LOG.info ("Cmd:%s Tag:%d OK" % (cmd['name'], cmd['tag']))
                    if(replay == 0):
                        pushTag(cmd['tag'])
                    else:
                        replay = 0

                    if(config.pollingState['enable'] and cmd['name'] == 'getState'):
                        config.pollingState['slotMask'] = config.pollingState['slotMask'] | (1<<cmd['slot'])
                        if(cmd['slot'] == 0):
                            config.EPStatus0 = cmd['respMsg'][5]
                        else:
                            config.EPStatus1 = cmd['respMsg'][5]
                    else:
                        # LOG.info ('Response:')
                        # LOG.info ([hex(x) for x in cmd['respMsg']])
                        # LOG.info ("")
                        iol.printMsg('respMsg', cmd['respMsg'], 10, config.MsgDefault)
            else:
                sleep(0.1)
        else:
            sleep(0.1)

def jobS():
    while config.threadRun:
        if(config.threadSend):
            if len(config.gVar['reqPacket']) and config.gVar['transmit'] :
                # LOG.info("{} {} {}".format(config.gVar['cmdRun'][0]['name'], config.gVar['cmdRun'][0]['tag'],datetime.now()))
                packet = config.gVar['reqPacket'].pop(0)
                for cmd in config.gVar['cmdRun']:
                    MsgType = cmd['reqMsg'][0] & 0b01111111
                    packetMsgType = packet[6] & 0b01111111
                    if(config.pollingState['enable'] == 0):
                        if(MsgType == packetMsgType):
                            LOG.info("{} {} {}".format(cmd['name'], cmd['tag'],datetime.now()))
                        else:
                            LOG.info("{} {} {}".format("unknown cmd", "unknown",datetime.now()))
                config.smb(config.SA_MI, 0x0F, 'write', packet)
                sleep(0.001)                
            else:
                config.gVar['transmit'] = False
                sleep(0.01)
        else:
            sleep(0.1)

def mkCommand(name, params, sa, epid, slot, delay, respCheck, checkin):
    cmd = config.cmdDefault.copy()
    for cmdList in config.cmdListTab:
        if name.lower() == cmdList['name'].lower():
            if cmdList['mt'] == config.MT_MCTP:
                cmd['reqMsg'] = config.msg_mctp_header(cmdList['cmdCode']) + params
                break
            elif cmdList['mt'] == config.MT_MI:
                cmd['isMICmd'] = True
                cmd['reqMsg'] = config.msg_mi_header(slot, cmdList['NMIMT'])
                if cmdList['NMIMT'] == config.NMIMT_CP:
                    cmd['isMICP'] = True
                    cmd['reqMsg'] = cmd['reqMsg'] + [cmdList['opCode']] + params
                elif cmdList['NMIMT'] == config.NMIMT_MI:
                    cmd['reqMsg'] = cmd['reqMsg'] + [cmdList['opCode'], 0, 0, 0] + params
                elif cmdList['NMIMT'] == config.NMIMT_ADMIN:
                    cmd['reqMsg'] = cmd['reqMsg'] + [cmdList['opCode']] + params
                break

    if len(cmd['reqMsg']) > 0:
        if cmd['reqMsg'][0] & 0x80:
            # crc32c
            crc = crc32c(0xFFFFFFFF, cmd['reqMsg'])
            cmd['reqMsg'] = cmd['reqMsg'] + config.crc2ic(crc)
        #
        cmd['name'] = name
        cmd['sa'] = sa
        cmd['epid'] = epid
        cmd['slot'] = slot
        cmd['lenIdx'] = 0
        cmd['length'] = len(cmd['reqMsg'])
        cmd['time'] = time.time()+delay
        cmd['respCheck'] = respCheck
        cmd['checkin'] = checkin
        return cmd

    return 0

def jobStatePoll():
    #MICPslotMask = 0
    slot         = 0

    while 0 and config.pollingState['enable']:
        if(config.ioltestEn == 0):
            if(config.pollingState['slotMask'] & (1<<slot)):
                tag = popTag()
                if tag >= 0:
                    Hset = dict(name='getState', CESF=0, tag=0)
                    Hparams = config.MkMICtrlPrimitiveCmdParams(Hset)
                    cmd = mkCommand('getState', Hparams, 0x1D, 0, slot, 0, {'Enable':False}, {'Enable':True, 'Register':config.EPStatus0})
                    # MICPslotMask = MICPslotMask & (1<<cmd['slot'])
                    cmd['time'] = datetime.now()
                    config.gVar['cmdRun'].append(cmd)
                    config.gVar['issueCnt'] = config.gVar['issueCnt'] + 1

                    cmd['tag'] = tag
                    lenIdx = 0
                    psn = 0
                    length = len(cmd['reqMsg'])
                    while lenIdx < length:
                        som = 0
                        eom = 0
                        lenTmp = length - lenIdx
                        if lenTmp > config.packetSizeMax:
                            lenTmp = config.packetSizeMax
                        if lenIdx == 0:
                            som = 1
                        if lenIdx + lenTmp >= length:
                            eom = 1

                        mctpHdr = config.mctp_header(cmd['epid'],som, eom, psn%4, 1, tag)
                        packet = []
                        packet = packet + [lenTmp+5, (config.SA_CB<<1)+1] + mctpHdr + cmd['reqMsg'][lenIdx:lenIdx+lenTmp]
                        lenIdx = lenIdx + lenTmp
                        psn = psn + 1

                        if cmd['isMICP']:
                            pcktCnt = len(config.gVar['reqPacket'])
                            config.gVar['reqPacket'].insert(pcktCnt/2, packet)
                        else:
                            config.gVar['reqPacket'].append(packet)
                        LOG.debug("Req: cmd-%s slot-%d tag-%d" % (cmd['name'], cmd['slot'], cmd['tag']))
                        # iol.printMsg('packet', packet, 10, config.MsgDefault)
                    config.pollingState['slotMask'] = config.pollingState['slotMask'] & ~(1<<cmd['slot'])
                    if(slot):
                        slot = 0
                    else:
                        slot = 1
                config.gVar['transmit'] = True
        sleep(config.StatePollDelay)

def PreparePerformanceTest(params):
    LOG.info("Prepare precondition ")

    cmd = "fio " + config.FioPath + "/precondition"
    proc = subprocess.Popen([cmd], stdout=subprocess.PIPE, shell=True)
    (out, err) = proc.communicate()
    LOG.info(out)
    return 0

def randomVPD(params):
    checklist = []
    length = int(random.random()*0x100)
    offset = int(random.random()*0x100)
    data   = range(length -1 + int(random.random()*2))
    if(length+offset>0x100):
        if(length > 0x100):
            checklist.append(iol.mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
            checklist.append(iol.mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0xC, 0)))
        elif(offset > 0x100):
            checklist.append(iol.mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
            checklist.append(iol.mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
    elif(len(data) != length):
        checklist.append(iol.mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidCmdInDataSize']))
    else:
        checklist.append(iol.mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))

    Hset = dict(name='vpdWrite', DOFST=offset, DLEN=length)
    Hparams = config.MkMIcmdParams(Hset)
    #Hparams = Hparams + data
    Hparams.extend(data)
    if(params['cmd'] == 'vpdWrite'):
        note = params['cmd'] + ' length:'+str(length)+' offset:'+str(offset)+' datalen:'+str(len(data))
        iol.cmdAdd('vpdWrite', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':note})
    else:
        note = params['cmd'] + ' length:'+str(length)+' offset:'+str(offset)+' datalen:'+str(len(data))
        iol.cmdAdd('vpdRead', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':note})
    checklist = []


def jobFillMIcmd():
    LOG.info("Start issue MI command")

    # mctp & mi cmd percentiage
    mctpPercent = 10
    miPercent   = 90

    vpdreadPER  = 50
    vpdwritePER = 50

    cmdcount  = 0
    checklist = []
    flowControl = {'vpdread':{ 'all':0, 'percent':vpdreadPER},
                   'vpdwrite':{ 'all':0, 'percent':vpdwritePER}}

    while(config.performanceTest):

        if(len(config.gVar['cmdIdle']) < 10):
            # push cmd into poll

            if(int(random.random()*100) > vpdwritePER ):
                # first cmd
                randomVPD({'cmd':'vpdWrite'})
            else:
                randomVPD({'cmd':'vpdRead'})
        else:
            sleep(0.01)



def PerformanceWithMI(params):
    LOG.info("Performance with MI")

    config.performanceTest = True

    if(params[0] == 1):
        # start MI command push thread
        LOG.info("Start fill mi command")
        bgJob_randomMI = threading.Thread(target = jobFillMIcmd) #send smbus packet
        bgJob_randomMI.start()

        LOG.info("Start perform fio test script")
        cmd = "sudo fio " + config.FioPath + "/SeqReadTest"
        proc = subprocess.Popen([cmd], stdout=subprocess.PIPE, shell=True)
        (out, err) = proc.communicate()
        LOG.info(out)
    else:
        LOG.info("Start perform fio test script")
        # sudo fio fio/SeqReadTest
        cmd = "sudo fio " + config.FioPath + "/SeqReadTest"
        proc = subprocess.Popen([cmd], stdout=subprocess.PIPE, shell=True)
        (out, err) = proc.communicate()
        LOG.info(out)

    print("end")
    config.performanceTest = False
    return 0

def dumpGetStatus(params):
    LOG.info("MI Status[0]")
    LOG.info("Pause Flag:%d"%((config.EPStatus0 & (1<<15))>>15))
    LOG.info("NSSRO:%d"     %((config.EPStatus0 & (1<<14))>>14))
    LOG.info("BPOPL:%d"     %((config.EPStatus0 & (1<<13))>>13))
    LOG.info("BUEMT :%d"    %((config.EPStatus0 & (1<<12))>>12))
    LOG.info("OSPSN :%d"    %((config.EPStatus0 & (1<<11))>>11))
    LOG.info("UMEP :%d"     %((config.EPStatus0 & (1<<10))>>10))
    LOG.info("ITU :%d"      %((config.EPStatus0 & (1<<9))>>9))
    LOG.info("UDSTID :%d"   %((config.EPStatus0 & (1<<8))>>8))
    LOG.info("BHVS :%d"     %((config.EPStatus0 & (1<<7))>>7))
    LOG.info("UTUNT :%d"    %((config.EPStatus0 & (1<<6))>>6))
    LOG.info("WPTT :%d"     %((config.EPStatus0 & (1<<5))>>5))
    LOG.info("BMICE :%d"    %((config.EPStatus0 & (1<<4))>>4))
    LOG.info("CMNICS :%d"   %((config.EPStatus0 & (1<<3))>>3))
    LOG.info("SSTA :%d"     %(config.EPStatus0 & 0b11))

    LOG.info("MI Status[1]")
    LOG.info("Pause Flag:%d"%((config.EPStatus1 & (1<<15))>>15))
    LOG.info("NSSRO:%d"     %((config.EPStatus1 & (1<<14))>>14))
    LOG.info("BPOPL:%d"     %((config.EPStatus1 & (1<<13))>>13))
    LOG.info("BUEMT :%d"    %((config.EPStatus1 & (1<<12))>>12))
    LOG.info("OSPSN :%d"    %((config.EPStatus1 & (1<<11))>>11))
    LOG.info("UMEP :%d"     %((config.EPStatus1 & (1<<10))>>10))
    LOG.info("ITU :%d"      %((config.EPStatus1 & (1<<9))>>9))
    LOG.info("UDSTID :%d"   %((config.EPStatus1 & (1<<8))>>8))
    LOG.info("BHVS :%d"     %((config.EPStatus1 & (1<<7))>>7))
    LOG.info("UTUNT :%d"    %((config.EPStatus1 & (1<<6))>>6))
    LOG.info("WPTT :%d"     %((config.EPStatus1 & (1<<5))>>5))
    LOG.info("BMICE :%d"    %((config.EPStatus1 & (1<<4))>>4))
    LOG.info("CMNICS :%d"   %((config.EPStatus1 & (1<<3))>>3))
    LOG.info("SSTA :%d"     %(config.EPStatus1 & 0b11))

def cmd_help(params):
    LOG.info ("Help:")
    LOG.info (params)
    return 0

cmdTable = {
    #'basic': cmd_basic,
    'arp_prepare': cmd_arp_prepare,
    #'arp_reset': cmd_arp_reset,
    'arp_udid': cmd_arp_udid,
    #'br_reset': cmd_br_reset,
    'ad_cmd': cmd_ad_cmd,
    'mi_cmd': cmd_mi_cmd,
    #'mi_basic' : cmd_mi_basic,
    #'mi_test': cmd_mi_test,
    #'mi_test1': cmd_mi_test1,
    'mi_ctl': cmd_mi_ctl,
    'mctp_ctl': cmd_mctp_ctl,
    'iol' : iol.cmd_iol_test,
    'ioldump' : iol.cmd_dump,
    'crc' : iol.crc_calculate,
    'dumpSts' : dumpGetStatus,
    'prefill' : PreparePerformanceTest,
    'performance' : PerformanceWithMI,
    #'ident' : iol.DetermineMISupport,
    #'help': cmd_help
}

def cmd_dispatch(params):
    cmd = params.pop(0)
    return cmdTable.get(cmd, cmd_help)(params)

def DumpSupportCmd():    
    for i, item in enumerate(cmdTable):
        print (i, item)

class Flags_bits(LittleEndianStructure):
    _fields_ = [
            ("logout", c_uint8, 1),
            ("userswitch", c_uint8, 1),
            ("suspend", c_uint8, 1),
            ("idle", c_uint8, 1),
        ]

class Flags(Union):
    _fields_ = [("b", Flags_bits),
                ("asbyte", c_uint8 *2)]

    def __init__(self):
        self.asbyte[0] = 0xc

flags = Flags()

#print(flags.b.idle)
#print(flags.b.suspend)
#print(flags.b.userswitch)
#print(flags.b.logout)

#print(flags.asbyte[0])
#print(flags.asbyte[1])

if __name__ == "__main__":

    LOG=MyLog('JOB')

    if os.path.exists(config.historyPath):
        readline.read_history_file(config.historyPath)
    atexit.register(config.save_history)

    os.system("sudo modprobe -i i2c_i801")

    threadctrl.trdCtrl('normal')
    bgJobT = threading.Thread(target = job)
    bgJobS = threading.Thread(target = jobS) #send smbus packet
    bgJobSts = threading.Thread(target = jobStatePoll)
    config.threadRun = True
    config.pollingState['enable'] = True

    iol.ioltestInitial(config.packetlistTab)
    ## Test
    # config.threadRun = False
    # iol.cmd_iol_test([4,8])
    # cmd_mi_test1([])
    # iol.cmd_dump([])
    # iol.reportAll('LOG','tmpdata.log')
    # listC = [config.colors['original']]*0x20
    # listC[20] = config.colors['red']
    # print(listC)
    # iol.printMsg('Test', range(0x20), 10, {'mode':'user', 'color list':listC})
    # exit()
    # Test

    # if (AdminMi.GetDiskInfo(AdminMi.device) == -1):
    #     print("Device : %s not found!\n" % AdminMi.device);
    #     exit();
    # AdminMi.DumpS(AdminMi.gDiskIOInfo.id_ctrl.d)

    # nvme_identify_ctrl
    # print(type(AdminMi.gDiskIOInfo.id_ctrl.d.vid))
    # print(type(AdminMi.gDiskIOInfo.id_ctrl.d.sn))
    # print(isinstance(type(AdminMi.gDiskIOInfo.id_ctrl.d.sn), ctypes.c_char))


    config.TimeOutDefault = config.CmdTimeout_default
    bgJobT.start()
    bgJobS.start()
    bgJobSts.start()

    bgJoball = threading.Thread(target = iol.job_all)
    bgJobIOL = threading.Thread(target = iol.jobIOL)
    bgJoball.start()
    bgJobIOL.start()

    while(1):
        string = input("Cmd> ")
        params = string.lower().split()
        if len(params) == 0:
            DumpSupportCmd()
            continue

        if params[0] == 'q' or params[0] == 'Q' or params[0] == 'exit':        
            config.save_history()
            threadctrl.trdCtrl('exit')
            bgJobT.join(5)
            bgJobS.join(5)
            bgJobSts.join(5)
            break
        else:
            for i, element in enumerate(params):
                if element.isdigit():
                    params[i] = int(element,10)
                else:
                    try:
                        # LOG.info(params, element, int(element, 16))
                        params[i] = int(element, 16)
                    # except Exception as e:
                    #     #    LOG.error(e)
                    #     error_class = e.__class__.__name__
                    #     detail = e.args[0]
                    #     cl, exc, tb = sys.exc_info()
                    #     lastCallStack = traceback.extract_tb(tb)[-1]
                    #     fileName = lastCallStack[0]
                    #     lineNum = lastCallStack[1]
                    #     funcName = lastCallStack[2]
                    #     errMsg = "File \"{}\", line {}, in {}: [{}] {}".format(fileName, lineNum, funcName, error_class, detail)
                    #     LOG.error(errMsg)
                    except ValueError:
                        pass
            if cmd_dispatch(params) < 0:
                LOG.warning("NG")

                #while(1):
                #    continue
            else:
                LOG.info("Pass")
