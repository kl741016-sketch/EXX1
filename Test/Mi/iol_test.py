#!/usr/bin/python
import time
import config
import sys
import os
import os.path
from time import sleep
import time
from crc32c import crc32c
import struct
import traceback
import threading
import re
# import logging
from mylog import MyLog, LogSetting
from datetime import datetime, timedelta
import threadctrl
import subprocess
import random


LOG=MyLog('IOL')

def crc_calculate(params):
    LOG.info('[iol]  \'params\':[' + ' ,'.join('{:>02X}'.format(k) for k in params) + ']')
    crc = crc32c(0xFFFFFFFF, params)
    result = config.crc2ic(crc)
    LOG.info('[iol]  \'crc\': {0:>8X}'.format(crc))
    LOG.info('[iol]  \'result\':[' + ' ,'.join('{:>02X}'.format(k) for k in result) + ']')
    return 0

def ioltestInitial(table):
    # initial LOG handler
    #iol check list table mask bits initialize
    for tab in table:
        for checklist in tab['table']:
            if 'bits' in checklist:
            # if(checklist['type'] == 'value' or checklist['type'] == 'equal'):
                bitsMask = 0
                # LOG.info(checklist)
                # if 'bits' == -1, not in bit fields, use byte field
                if(checklist['bits'][0] == -1):
                    # reserved field in byte fields, check byte by byte
                    bitsMask = 'allbytes'
                    checklist['bits'] = [0,7]
                    # if(checklist['name'][0:8] == 'reserved'):
                    #     bitsMask = 0xff
                    # else:
                    #     byteCnt = checklist['byte'][1] - checklist['byte'][0] +1
                    #     for k in range(byteCnt):
                    #         bitsMask |= 0xff << (k*8)
                else:
                    for k in range(checklist['bits'][0], checklist['bits'][1]+1):
                            bitsMask  |= 1<<k
                checklist['BitMask'] = bitsMask
                # LOG.info(checklist)
                # LOG.info('{:b}'.format(checklist['BitMask']))
            elif(checklist['type'] == 'count'):
                continue
            elif(checklist['type'] == 'increment'):
                continue
            elif(checklist['type'] == 'timeout'):
                continue
            elif(checklist['type'] == 'SOMEOM'):
                continue
            elif(checklist['type'] == 'compare'):
                continue
            elif(checklist['type'] == 'VPDorig'):
                continue
            elif(checklist['type'] == 'VPDmod'):
                continue
            else:
                LOG.error('unknown checking list table type {}'.format(checklist['type']))
                exit()



def printMsg(name, message, offset, color):

    # color format : {'mode':'', 'color list':[...]}
    #   mode : original => ignor color list
    #   mode : user     => pop color list, and change specific number color
    headerF = config.colors['green']
    idxF    = config.colors['blue']

    if(color['mode'] == 'original'):
        fmt = [config.colors['original']]*len(message)
    elif(color['mode'] == 'user'):
        fmt = color['color list']
        if(len(fmt) != len(message)):
            LOG.error("printMsg color fmt error")
            fmt = [config.colors['original']]*len(message)

    buf     = []
    textbuf = ''
    LOG.info(''.center((offset-2),' ') + headerF + '\'{}\' length[{:>d}]:'.format(name, len(message)) + config.colors['original'])
    LOG.info(idxF + ''.center((offset+6),' ') + '  '.join('{:>02X}'.format(k) for k in range(16)) + config.colors['original'])
    LOG.info(''.center((offset),' ') + ''.center(68,'-'))
    startIdx = 0
    for k, msg in enumerate(message):
        buf.append(msg)
        if (((k+1) % 16 == 0 ) or (k == len(message)-1) ):
            textbuf += idxF + ''.center(offset,' ') + '{:>03X}'.format(k&(~0xF)) + config.colors['original'] + ' | '
            textbuf += '  '.join('{}{:>02X}{}'.format(c, k, config.colors['original']) for c, k in zip(fmt[startIdx:k+1], buf))
            LOG.info(textbuf)
            startIdx = k
            textbuf = ''
            buf = []

def cmd_dump(params):


    LOG.info('')
    LOG.info(' Dunp info start '.center(84,'-'))
    LOG.info('issueCnt:%d cplCnt:%d obEPID:%X' % (config.gVar['issueCnt'], config.gVar['cplCnt'], config.gVar['obEPID']))
    LOG.info('CmdIdel : %d' % len(config.gVar['cmdIdle']))
    LOG.info(''.center(2,' ') + ''.center(70,'='))

    for idx, cmd in enumerate(config.gVar['cmdIdle']):
        LOG.info('{0:<2}:\'name\': {1:>8}, \'slot\': {2}, \'isMICmd\': {3:<1}, \'length\': {4:<3d}, \'sa\': 0x{5:<2X}, \'epid\': 0x{6:<2X}'\
               .format(idx, cmd['name'] ,cmd['slot'], cmd['isMICmd'], cmd['length'], cmd['sa'], cmd['epid']) )
        LOG.info('   \'lenIdx\': {0:<4d}, \'time\': '.format(cmd['lenIdx']) + time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(cmd['time'])) )
        LOG.info ('[iol] Note : {}'.format(cmd['respCheck']['note']))


        printMsg('\'reqMsg\'', cmd['reqMsg'], 5, config.MsgDefault)

        if(cmd['respCheck']['Enable'] == True):
            LOG.info('   \'Response check\':')
            for checklist in cmd['respCheck']['list']:
                LOG.info('      %s' % checklist)

        LOG.info(''.center(2,' ') + ''.center(70,'='))

    LOG.info('    ioltestEn : {}'.format(config.ioltestEn))
    LOG.info('    gIOLcheck : ')
    LOG.info('\t\'Test name\':{0:} \n\t\'cmdCnt\':{1:>2d} \' \'issueCnt\':{2:>2d} \'cplCnt\':{3:>2d} \'cmdRun\':{4:}'\
           .format(config.gIOLcheck['name'], config.gIOLcheck['cmdCnt'], config.gIOLcheck['issueCnt'], config.gIOLcheck['cplCnt'], config.gIOLcheck['cmdRun']))

    for idx, name in enumerate(config.gIOLcheck['cmdRun']):
        LOG.info('[{}]\tcmd:{:} =>'.format(idx, name))

        for cmd in config.gIOLcheck['issueCmd']:
            # if(packet['CmdName'] == cmd['name'] and packet['timeStamp'] == cmd['time']):
            if(cmd['name'] == name and  cmd['time'] == config.gIOLcheck['timeStamp'][idx]):
                LOG.info('\tslot:{}, isMICmd:{}, tag:{}, isMICP:{}'.format(cmd['slot'], cmd['isMICmd'], cmd['tag'], cmd['isMICP']))
                LOG.info('\t\'time\':{}'.format(cmd['time']))
                # LOG.info('    \'time\': '.format( time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(cmd['time'])) ))
                printMsg('reqMsg', cmd['reqMsg'], 10, config.MsgDefault)
                printMsg('respMsg', cmd['respMsg'], 10, config.MsgDefault)

                LOG.info('\t\'issuePacket:\':')
                count = 0
                for packet in config.gIOLcheck['issuePacket']:
                    if(packet['CmdName'] == cmd['name'] and packet['timeStamp'] == cmd['time']):
                        LOG.info('\t\'time\':{}'.format(cmd['time']))
                        printMsg('[{}]'.format(str(count)), packet['packet'], 14, config.MsgDefault)
                        count = count +1

                count = 0
                LOG.info('\t\'cplpacket:\':')
                for packet in config.gIOLcheck['cplpacket']:
                    if(packet['CmdName'] == cmd['name'] and packet['timeStamp'] == cmd['time']):
                        LOG.info('\t\'time\':{}'.format(cmd['time']))
                        printMsg('[{}]'.format(str(count)), packet['packet'], 14, config.MsgDefault)
                        count = count +1

                if (cmd['respCheck']['Enable']):
                    if('note' in cmd['respCheck']):
                        LOG.info ('\tNote : {}'.format(cmd['respCheck']['note']))
                    LOG.info('\tchecklist :')
                    while( len(cmd['respCheck']['list']) ):
                        checklist = cmd['respCheck']['list'].pop(0)
                        LOG.info ('\t\t{}'.format(checklist))

        LOG.info('\t' + ''.center(70,'-'))

    LOG.info('\t\'Errirlist\':')
    for err in config.gIOLcheck['ErrorList']:
        LOG.info('\t\t{}'.format(err))


    LOG.info(''.center(2,' ') + ''.center(70,'='))

    LOG.info(' Dunp info End '.center(84,'-'))
    LOG.info('')
    return 0

def iolcmdTimeout(cmd):
    if(config.ioltestEn):
        # LOG.info('timeout checking', cmd['respCheck']['Enable'], cmd['respCheck']['list'][0]['name'], cmd['respCheck']['list'][0]['name'] == 'PktDrop')
        # LOG.info(cmd['respCheck']['list'])
        # if(cmd['respCheck']['Enable'] == True and cmd['respCheck']['list'][0]['name'] == 'PktDrop'):
        status = 1
        if(cmd['respCheck']['Enable'] == True):
            for checklist in cmd['respCheck']['list']:
                if(checklist['name'] == 'PktDrop'):
                    status = 0
                    config.gIOLcheck['cplCnt'] = config.gIOLcheck['cplCnt'] +1
                    LOG.error ('[iol] cmd : {0} timeout, checking list : {1}, ok'\
                       .format(cmd['name'], cmd['respCheck']['list'] ))

        if(status):
            config.gIOLcheck['status'] = 'cmd timeout'
            if('note' in cmd['respCheck']):
                LOG.info ('[iol] Note : {}'.format(cmd['respCheck']['note']))
            LOG.error ('%s %s ' % (config.gIOLcheck['name'], config.gIOLcheck['status']))
            config.ioltestEn = False
            threadctrl.trdCtrl('normal')
            # cmd_dump([])

            if(config.ioltimeoutAbort):
                print("timeout abort")
                for _ in range(len(config.gVar['cmdIdle'])):
                    cmd = config.gVar['cmdIdle'].pop(0)
                    LOG.debug('%s release' % cmd['name'])


def iolResultCheck(cmd):
    LOG.info('[iol] response checking')
    # LOG.debug(cmd)
    CMDcplpacket = []
    # LOG.debug(config.gIOLcheck['cplpacket'])
    for packet in (config.gIOLcheck['cplpacket']):
        if(packet['CmdName'] == cmd['name'] and packet['timeStamp'] == cmd['time']):
            CMDcplpacket.append(packet['packet'])
    try:
        if (cmd['respCheck']['Enable'] and len(CMDcplpacket)>0):
            LOG.info ('[iol] Note : {}'.format(cmd['respCheck']['note']))
            while( len(cmd['respCheck']['list']) ):
                checklist = cmd['respCheck']['list'].pop(0)
                
                LOG.info('\n[iol] name :%s,   type :%s' % (checklist['name'], checklist['type'])) 
                #LOG.info ('[iol] checklist : {}'.format(checklist))

                # LOG.debug(CMDcplpacket)
                # LOG.info (cmd['respMsg'][checklist['offset']+checklist['byte']],  checklist['value'])

                # ----------------------------------------------------------------------------- #
                if(checklist['type'] == 'value'):
                    val = 0
                    state = 0
                    if(checklist['byte'][1] < 0 and checklist['byte'][0] >= 0):
                        endidx = len(cmd['respMsg']) + checklist['byte'][1] # last byte[-1], second last byte[-2]
                    else:
                        endidx = checklist['byte'][1]+1

                    for shift, k in enumerate(range(checklist['byte'][0], endidx)):
                        val = val | (cmd['respMsg'][checklist['offset']+k ] << (shift*8))

                    if (isinstance(checklist['BitMask'], int)): 
                        val = (val & checklist['BitMask'] ) >> checklist['bits'][0]

                    #  if checklist value is list, compare a range of value
                    if(isinstance(checklist['value'], list)):
                        checklist['value'].sort()
                        if((val < checklist['value'][0] or val > checklist['value'][1]) and checklist['equal'] == True):
                            state = 1
                        elif((val > checklist['value'][0] and val < checklist['value'][1]) and checklist['equal'] == False):
                            state = 1
                    # if checklist is value, compare value
                    elif( val != checklist['value'] and checklist['equal'] == True):
                        state = 1
                    elif(val == checklist['value'] and checklist['equal'] == False):
                        state = 1

                    if(state == 1):
                        config.gIOLcheck['status'] = 'check value fail'
                        config.gIOLcheck['ErrorList'].append(checklist)
                        # LOG.debug ('[iol] checklist : {}'.format(checklist))
                        if(isinstance(checklist['value'], list)):
                            LOG.error ('[iol] Unexpect response value : 0x{0:X} not in 0x[{1:X}~{2:X}]'.format(val, checklist['value'][0], checklist['value'][1]))
                        else:
                            LOG.error ('[iol] Unexpect response value : 0x{0:X} != 0x{1:X}'.format(val, checklist['value']))
                    else:
                        # LOG.debug ('[iol] checklist : {}'.format(checklist))
                        if(isinstance(checklist['value'], list)):
                            LOG.info ('[iol] response value : 0x{0:X} in 0x[{1:X}~{2:X}]'.format(val, checklist['value'][0], checklist['value'][1]))
                        else:
                            LOG.info ('[iol] response value : 0x{0:X} == 0x{1:X}'.format(val, checklist['value']))

                # ---------------------------------------------------------------------------- #
                elif(checklist['name'] == 'MIC'):

                    cmd['respMsg']
                    sVal = struct.unpack("<I", bytearray(cmd['respMsg'][-4:]))[0]
                    rVal = crc32c(0xFFFFFFFF, cmd['respMsg'][:-4])

                    # sVal = struct.unpack("<I", bytearray(packet[-4:]))[0]
                    # rVal = crc32c(0xFFFFFFFF, packet[checklist['offset']:-4])
                    if(rVal != sVal):
                        config.gIOLcheck['status'] = 'fail'
                        config.gIOLcheck['ErrorList'].append(checklist)
                        LOG.error ('[iol] Unexpect response  {0} : 0x{1:X} ,cmd {2} : 0x{3:X}'\
                           .format(checklist['name'], rVal, checklist['name'], sVal ))
                    else:
                        LOG.info ('[iol] response packet {0} : 0x{1:X} ,cmd {2} : 0x{3:X}, ok'\
                           .format(checklist['name'], rVal, checklist['name'], sVal ))
                # ---------------------------------------------------------------------------- #
                elif(checklist['type'] == 'compare'):
                    if(checklist['name'] == 'PktSmallest'): # endendendend
                        slen = len(CMDcplpacket[checklist['value']])
                        for idx, packet in enumerate(CMDcplpacket):
                            if(len(packet) < slen and idx < (len(CMDcplpacket)-1)):
                                config.gIOLcheck['status'] = 'fail'
                                config.gIOLcheck['ErrorList'].append(checklist)
                                LOG.error ('[iol] Upexpect packet[{}] length:{} > packet[{}] length:{}'.format(idx, len(packet), checklist['value'], slen))
                                break
                            else:
                                LOG.info ('[iol] packet[{}] length:{} < packet[{}] length:{}'.format(idx, len(packet), checklist['value'], slen))


                # ---------------------------------------------------------------------------- #
                elif(checklist['type'] == 'count'):
                    count1 = 0
                    count2 = 0
                    if(checklist['name'] == 'packetCnt'):
                        count1 = len(CMDcplpacket)
                        if(count1 == checklist['value']):
                            LOG.info ('[iol] response packet cnt : {0} ,checking list : {1}, ok'\
                               .format(count1, checklist ))
                        else:
                            config.gIOLcheck['status'] = 'fail'
                            config.gIOLcheck['ErrorList'].append(checklist)
                            LOG.error ('[iol] Upexpect packet cnt : {0} ,checking list : {1}'\
                               .format(count1, checklist ))
                    elif(checklist['name'] == 'VnumEntry' or checklist['name'] == 'MsgTypeCnt' or checklist['name'] == 'ResponseData'):
                        if(checklist['cmd'] == 'getMCTPVerSup'):
                            count1 = (cmd['respMsg'][checklist['offset']]*4)
                            count2 = len(cmd['respMsg'][checklist['offset']+checklist['byte'][0]+1:])
                        elif(checklist['name'] == 'MsgTypeCnt'):
                            count1 = cmd['respMsg'][checklist['offset']]
                            count2 = len(cmd['respMsg'][checklist['offset']+checklist['byte'][0]+1:])
                        elif(checklist['cmd'] == 'ResponseData'): # for MI command last four bits is MIC
                            count1 = checklist['value']
                            count2 = len(cmd['respMsg'][checklist['offset']+checklist['byte'][0]+1:-4])


                        if (isinstance(checklist['BitMask'], int)):
                            count1 = count1 & checklist['BitMask']

                        if(count1 != count2):
                            config.gIOLcheck['status'] = 'fail'
                            config.gIOLcheck['ErrorList'].append(checklist)
                            LOG.error('[iol] response {}:{} not meet the data length {}'\
                               .format(checklist['name'], count1, count2 ))
                        else:
                            LOG.info('[iol] response {}:{} meet the data length {}, ok'\
                               .format(checklist['name'], count1, count2 ))

                    else:
                        config.gIOLcheck['status'] = 'check type unknown'
                        config.gIOLcheck['ErrorList'].append(checklist)
                        LOG.error('[iol] unexpect checking name {}, please checking code carefully'.format(checklist['name']))
                # ---------------------------------------------------------------------------- #
                elif(checklist['type'] == 'increment'):
                    # response packet : [byte count, SSA, HrdVer, DestEID, SourceEID, (SOM,EOM,PktSeq#,TO,MsgTag), (IC,MessageType), (CSI,R,NMIMT,ROR), R, R, Data, ..., MIC]
                    k = 0
                    PacketSeq = []
                    if(checklist['name'] == 'PktSeq'):
                        for packet in CMDcplpacket:
                            # LOG.info(k, ((packet['packet'][5] & 0b110000)>>4), (k%4))
                            PacketSeq.append((packet[5] & 0b110000)>>4)
                            if( PacketSeq[k] != (k%4)):
                                config.gIOLcheck['status'] = 'fail'
                                config.gIOLcheck['ErrorList'].append(checklist)
                                LOG.error ('[iol] Upexpect PktSeq# : {0} for checking list : {1}'\
                                   .format(PacketSeq, checklist ))
                                break
                            k+=1
                        LOG.info ('[iol] response PktSeq# : {0} ,checking list : {1}, ok'\
                           .format(PacketSeq, checklist ))

                # ---------------------------------------------------------------------------- #
                elif(checklist['type'] == 'timeout'):
                    config.gIOLcheck['status'] = 'fail'
                    config.gIOLcheck['ErrorList'].append(checklist)
                    LOG.error('[iol] unexpect pass {} op {}, for checking list {}'.format(cmd['name'], cmd['opCode'], checklist))

                # ---------------------------------------------------------------------------- #
                elif(checklist['type'] == 'replay'):
                    status = 0
                    #lastCmd = config.gIOLcheck['lastCmd'][cmd['slot']]
                    RRO = cmd['reqMsg'][6]
                    headerA = []
                    msgA =[]
                    lastCmdPkt = []
                    search = dict(Cmdname='', count=0, slot=0, time=0)
                    # search the last cmd for specific slot cmd header
                    for idx, Pkt in enumerate(config.gIOLcheck['cplpacket'][-1::-1]): # search from last packet by packet
                        search['slot'] = Pkt['packet'][7]&0b1
                        if(search['slot'] == cmd['slot'] and Pkt['CmdName'] != 'replay' and Pkt['CmdName'] != 'replayCmd' and (search['time'] == Pkt['timeStamp'] or search['time'] == 0)):
                            search['Cmdname'] = Pkt['CmdName']
                            search['time'] = Pkt['timeStamp']
                            break
                    # Grab specific cmd complete packet
                    for Pkt in config.gIOLcheck['cplpacket']:
                        if(Pkt['CmdName'] == search['Cmdname'] and Pkt['timeStamp'] == search['time']):
                            lastCmdPkt.append(Pkt['packet'])
                    # Assembly packet into Messages, for replay command with RRO
                    if(RRO < len(lastCmdPkt)):
                        for idx, Pkt in enumerate(lastCmdPkt):
                            SOM    = (Pkt[5]&0b10000000)>>7
                            # EOM    = (Pkt[5]&0b01000000)>>6
                            # PktSeq = (Pkt[5]&0b00110000)>>4
                            # TO     = (Pkt[5]&0b00001000)>>3
                            # MsgTag = (Pkt[5]&0b00000111)
                            if(SOM == 1):
                                headerA = Pkt[6:10]
                                if(idx == RRO):
                                    msgA = msgA + Pkt[10:]
                            elif(idx >= RRO):
                                msgA = msgA + Pkt[6:]
                    else:
                        # invalid Replay Response Offset > packet length
                        status = 1
                    msgA = headerA + msgA
                    if(cmd['respMsg'] != msgA and status == 0):
                        status = 1

                    LOG.info('RRO : %d'% RRO)
                    printMsg('lastCmdRepack', msgA, 10, config.MsgDefault)
                    printMsg('ReplaylastCmd', cmd['respMsg'], 10, config.MsgDefault)

                    if(status == 1):
                        config.gIOLcheck['status'] = 'fail'
                        config.gIOLcheck['ErrorList'].append(checklist)
                        LOG.error ('[iol] Unexpect replay response ')
                    else:
                        LOG.info ('[iol] Replay ok')

                # ---------------------------------------------------------------------------- #
                elif(checklist['type'] == 'equal'):
                    if(checklist['name'] == 'TagOwner'):
                        sVal = cmd['tag']
                    else:
                        sVal = checklist['value']
                        # tag = cmd['tag']
                    for idx, packet in enumerate(CMDcplpacket):
                        # LOG.infoMsg('resp packet', packet, 10)
                        # LOG.info(checklist)
                        rVal = (packet[checklist['offset']] >> checklist['bits'][0]) & checklist['BitMask']
                        # pTag = (packet[checklist['offset']] >> checklist['bits'][0]) & checklist['BitMask']
                        if(rVal != sVal):
                            config.gIOLcheck['status'] = 'fail'
                            config.gIOLcheck['ErrorList'].append(checklist)
                            LOG.error ('[iol] Unexpect response packet{0} {1} : 0x{2:X} ,cmd {3} : 0x{4:X}'\
                               .format(idx, checklist['name'], rVal, checklist['name'], sVal ))
                        else:
                            LOG.info ('[iol] response packet{0} {1} : 0x{2:X} ,cmd {3} : 0x{4:X}, ok'\
                               .format(idx, checklist['name'], rVal, checklist['name'], sVal ))

                elif(checklist['type'] == 'SOMEOM'):
                    if((CMDcplpacket[0][checklist['offset']] >> checklist['bits'][1]) & 0x1 != 1 or \
                       (CMDcplpacket[-1][checklist['offset']] >> checklist['bits'][0]) & 0x1 != 1):
                       config.gIOLcheck['status'] = 'fail'
                       config.gIOLcheck['ErrorList'].append(checklist)
                       LOG.error ('[iol] response packet SOM or EOM error')
                    elif(len(CMDcplpacket) > 2):
                        for packet in CMDcplpacket[1:-1]:   # list[0]: first, list[-1]:last, list[1:-1]:second to second last
                            if((packet[checklist['offset']]>>checklist['bits'][0]) & 0b11 != 0):
                                config.gIOLcheck['status'] = 'fail'
                                config.gIOLcheck['ErrorList'].append(checklist)
                                LOG.error ('[iol] response packet SOM or EOM error')
                    else:
                        LOG.info ('[iol] checklist : {}, ok'.format( checklist ))
                elif(checklist['type'] == 'VPDorig' ):
                    if(cmd['respMsg'][4] == config.RespMsgSts['success']):
                        # specific checklist['value'] = [offset, length]
                        offset = checklist['value'][0]
                        length = checklist['value'][1]
                        if(checklist['op'] == 'saveData'):
                            config.origVPDdata = cmd['respMsg'][8+offset:8+offset+length]
                            config.modVPDdata  = cmd['respMsg'][8+offset:8+offset+length]
                            LOG.info('Get original VPD data')
                            printMsg('origVPD', config.origVPDdata, 10, config.MsgDefault)
                        elif(checklist['op'] == 'compare'):
                            # if(config.origVPDdata[offset:offset+length] == cmd['respMsg'][8+offset:8+offset+length]):
                            a = config.origVPDdata[offset:offset+length]
                            c = cmd['respMsg'][8:8+length]
                            if(len(list( set(a).symmetric_difference( set(c) ) ) ) == 0):
                                LOG.info ('[iol] checklist : {}, ok'.format( checklist ))
                            else:
                                config.gIOLcheck['status'] = 'fail'
                                config.gIOLcheck['ErrorList'].append(checklist)
                                LOG.info ('[iol] offset : {} length : {} different in compare:\n\t{}'.format(offset, length ,list(set(a).symmetric_difference(set(c)))))
                                printMsg('origVPD', config.origVPDdata, 10, config.MsgDefault)
                                printMsg('a', a, 10, config.MsgDefault)
                                printMsg('b', c, 10, config.MsgDefault)
                    else:
                        config.gIOLcheck['status'] = 'fail'
                        config.gIOLcheck['ErrorList'].append(checklist)
                        #LOG.info ('[iol] Error response [{}] in compare:\n\t{}'.format(cmd['respMsg'][4]))
                        LOG.info ('[iol] Error response [{}] in compare:\n\t'.format(cmd['respMsg'][4]))
                elif(checklist['type'] == 'VPDmod'):
                    if(cmd['respMsg'][4] == config.RespMsgSts['success']):
                        # specific checklist['value'] = [offset, length]
                        offset = checklist['value'][0]
                        length = checklist['value'][1]
                        if(checklist['op'] == 'modData'):
                            if(len(cmd['respCheck']['data']) == length):
                                config.modVPDdata[offset:offset+length] = cmd['respCheck']['data']
                                printMsg('ModifiedVPD', config.modVPDdata, 10, config.MsgDefault)
                                if(len(config.modVPDdata) != 256):
                                    LOG.error("modVPDdata length error :{}, checking code carefully".format(len(config.modVPDdata)))
                            else:
                                LOG.error("data length error :{}, checking code carefully".format(len(cmd['respCheck']['data'])))
                        elif(checklist['op'] == 'compareMOD'):
                            a = config.modVPDdata[offset:offset+length]
                            c = cmd['respMsg'][8:8+length]
                            if(len(list( set(a).symmetric_difference( set(c) ) ) ) == 0):
                                LOG.info ('[iol] checklist : {}, ok'.format( checklist ))
                            else:
                                config.gIOLcheck['status'] = 'fail'
                                config.gIOLcheck['ErrorList'].append(checklist)

                                LOG.info ('[iol] offset : {} length : {} different in compare:'.format(offset, length) + \
                                          '[' + ','.join('0x{:>02X}'.format(k) for k in list(set(a).symmetric_difference(set(c)))) + ']')

                            listC = [config.colors['original']]*len(config.origVPDdata)
                            for idx in [i for i, item in enumerate(a) if a[i] != c[i]]:
                                listC[idx] = config.colors['red']
                            # printMsg('origVPD', config.origVPDdata, 10, config.MsgDefault)
                            printMsg('modVPD', config.modVPDdata, 10, {'mode':'user', 'color list':listC})
                            printMsg('ReadResult', c, 10, {'mode':'user', 'color list':listC})

                # ---------------------------------------------------------------------------- #
                # ---------------------------------------------------------------------------- #
                else:
                    config.gIOLcheck['status'] = 'check type unknown'
                    config.gIOLcheck['ErrorList'].append(checklist)
                    LOG.error('[iol] unexpect checking type {}, please checking code carefully'.format(checklist['type']))
        else:
            LOG.error('\'cmd\':{0}, \'respCheck\':{1}, \n\'packet\'[len:{2}]:{3}'.format(cmd['name'], cmd['respCheck']['Enable'], len(CMDcplpacket), CMDcplpacket))

        LOG.info('')

    except Exception as e:
        LOG.error(e)
        return [-1,[]]

    # LOG.info(config.ioltestEn, config.gIOLcheck['cplCnt'], config.gIOLcheck['cmdCnt'], config.gIOLcheck['status'])
    if(config.ioltestEn):
        config.gIOLcheck['cplCnt'] = config.gIOLcheck['cplCnt']+1
        if(config.gIOLcheck['cplCnt'] == config.gIOLcheck['cmdCnt']):
            config.ioltestEn = False
            threadctrl.trdCtrl('normal')
            config.TimeOutDefault = config.CmdTimeout_default
            LOG.info ('%s %s ' % (config.gIOLcheck['name'], config.gIOLcheck['status']))
            # cmd_dump([])
            # exit()
        elif(config.gIOLcheck['status'] != 'pass'):
            config.ioltestEn = False
            threadctrl.trdCtrl('normal')
            config.TimeOutDefault = config.CmdTimeout_default
            for k in range(len(config.gVar['cmdIdle'])):
                cmd = config.gVar['cmdIdle'].pop(0)
                LOG.debug('%s release' % cmd['name'])
            LOG.info ('%s %s ' % (config.gIOLcheck['name'], config.gIOLcheck['status']))
            # cmd_dump([])
            # exit()

# def mkMCTPpacketCheckDict(name, params, Byte, Bits):
#     checkItem = dict('name'=name, 'params'=params, 'Byte'=Byte, 'Bits'=Bits)
#     LOG.info (checkItem)
#     return checkItem


# def DetermineMISupport(params):
#     pcilist = subprocess.check_output('lspci', shell = True)
#     nvmelist = subprocess.check_output('ls /dev', shell = True)
#
#     # 01:00.0 Non-Volatile memory controller: Lite-On Technology Corporation Device 61a0 (rev 01)
#     pcidev = re.search("([0-9-a-f]{2}:[0-9-a-f]{2}.[0-9-a-f]) Non-Volatile memory controller.([\s\w\-]+)(.+)", pcilist)
#     nvmedev = re.search("nvme\d", nvmelist)
#     # print "list:", nvmelist
#     # print "list:", pcilist
#     if(pcidev and nvmedev):
#         print "pci:", pcidev.group(1), pcidev.group(2), pcidev.group(3)
#         print "dev:", nvmedev.group(0)
#         identtifyDev = subprocess.check_output('sudo nvme admin-passthru -o 0x6 -4 1 /dev/' + nvmedev.group() + ' -r -l 0x1000 -b > ident', shell = True)
#         # Read SMBus support
#         with open('ident', 'rb') as identBin:
#             buf = identBin.read()
#             NVMSR, VWCI, MEC = struct.unpack('>BBB', buf[253:255+1])
#             print config.IdentCtrl_t.size
#             SSDident = config.IdentCtrl._make(config.IdentCtrl_t.unpack(buf[0:4096+1]))
#         print SSDident.VID, SSDident.SN, SSDident.NVMSR, SSDident.VWCI, SSDident.MEC,
#         print("NVMSR:0x{:X}, VWCI:0x{:X},  MEC:0x{:X}".format(NVMSR, VWCI, MEC))
#     return 1



def mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    rest = {}
    # print("mkMCTPctrlMsgCheck type[{}] cmd[{}] op[{}] subop[{}] name[{}] equal[{}] value[{}]".format(type, cmd, op, subOP, name, equal, value))
    for tab in config.packetlistTab:
        try:
            if(type == tab['type']):
                for list in tab['table']:
                    if(list['cmd']==cmd and list['op']==op and list['subOP']==subOP and list['name']==name):
                        rest.update(list)
                        rest['value'] = value
                        rest['equal'] = equal
                        return rest
        except Exception as e:
            LOG.error(e)
            LOG.info(rest)
            rest = {cmd:'mkChkErr', op:'',  subOP:'', name:'', type:'mkChkErr'}
            return rest
    if (bool(rest) == False):
        rest = {cmd:'none', op:'',  subOP:'', name:'', type:'unknown'}
        print("err", rest)
        return rest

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
            elif cmdList['mt'] == config.MT_IOL_MCTP:
                cmd['mctp_xf_header'] = params['mctp_xf_header']
                cmd['reqMsg'] = params['mctp_header'] + params['params']
                cmd['opCode'] = params['opCode'][0]
                break
            elif cmdList['mt'] == config.MT_IOL_MI:
                cmd['mctp_xf_header'] = params['mctp_xf_header']
                cmd['isMICmd'] = params['isMICmd']
                cmd['isMICP'] = params['isMICP']
                cmd['reqMsg'] = params['mi_header'] + params['opCode'] + params['params']
                cmd['opCode'] = params['opCode'][0]

    # LOG.info(name, cmd['reqMsg'])
    if len(cmd['reqMsg']) > 0:
        if cmd['reqMsg'][0] & 0x80:
            # crc32c
            crc = crc32c(0xFFFFFFFF, cmd['reqMsg'])

            if(isinstance(params, dict) and len(params['MIC'])):
                cmd['reqMsg'] = cmd['reqMsg'] + params['MIC']
            else:
                cmd['reqMsg'] = cmd['reqMsg'] + config.crc2ic(crc)
        
        cmd['name'] = name
        cmd['sa'] = sa
        cmd['epid'] = epid
        cmd['slot'] = slot
        cmd['lenIdx'] = 0
        cmd['length'] = len(cmd['reqMsg'])
        cmd['time'] = time.time()+delay
        cmd['respCheck'] = respCheck
        cmd['checkin'] = {'Enable' : False}
        config.gVar['cmdIdle'].append(cmd)

        if(config.ioltestEn):
            config.gIOLcheck['cmdCnt'] = config.gIOLcheck['cmdCnt']+1
    return 0

def MCTPinit(params):
    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head', 'none',     '', '',   'CompletionCode',    True,  0))
    # Bit 7:6 of Byte 2 are reserved
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data', 'SetEPID',  '', '',   'reserved0',         True,  0))
    #  Bit 5:4 of Byte 2 of response can only have 00b and 01bas values, 10b and 11b are reserved
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data', 'SetEPID',  '', '',   'EIDassignSts',     False,  0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data', 'SetEPID',  '', '',   'EIDassignSts',     False,  0b11))
    # Bit 3:2 of byte 2 are reserved
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data', 'SetEPID',  '', '',   'reserved1',         True,  0))
    # Bit 1:0 of byte 2 can only have 00b, 10b as values, 11b is reserved
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data', 'SetEPID',  '', '',   'EPIDallocSts',      False,  0b11))    
    # EID setting (byte 3) = 0xAB
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data', 'SetEPID',  '', '',   'EIDsetting',        True,  config.ssdEPID))
    
    cmdAdd('setEPID', [0, config.ssdEPID], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


# ------------------------- IOL Test ----------------------------------

# ***********************************************************************
#                           GROUP 1
# ***********************************************************************

# Test 1.1 - MCTP Endpoint ID - (FYI)
def MctpEndpointID(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):    
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    
    MCTPinit([])
    print("kyke11111")
    
    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',     'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',     'EndpointID',       True,     config.ssdEPID))    
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 1.1.1 - MCTP Endpoint ID Response - Reserved Bits - (FYI)
def MctpEndpointIDRsvdBits(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):    
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    
    MCTPinit([])

    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 1.2 - MCTP Packet Sequence Number - (FYI)
def MctpPacketSeqNumber(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):    
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    
    MCTPinit([])

    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})    

    # iol test spec supposed return MCTP default transmision size = 0x40(64Byte),
    # but for bridge debug mode, set default transmission size = 0x18
    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'MCTPxfUnitSize', '',   'xfUnitSize',   True,     config.packetSizeMax))
    #checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'MCTPxfUnitSize', '',   'xfUnitSize',   True,     0x40))
    cmdAdd('configurationGet', [0x03, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})

    # checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'packetCnt',   True,     5))
    # iol spec assume packet transmission unit size is 64 Byte, but in SMB_BR_DBG mode, Z170 limit, transmition unit size in 24 byte
    vpdLenRead   = 0x80
    VpdPacketCnt = int(( (vpdLenRead + 11) / config.packetSizeMax) + 1)

    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'packetCnt',   True,     VpdPacketCnt))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktSeq',     True,     0))
    cmdAdd('vpdRead', [0x00, 0x00, 0x00, 0x00, vpdLenRead , 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})        
    checklist = []

# Test 1.3 - MCTP Tag Owner and Message Tag Bits - (FYI)
def MctpTagOwnerAndMsgTagBits(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    
    checklist = []
    MCTPinit([])

    # get transmition unit size
    # iol test spec supposed return MCTP default transmision size = 0x40(64Byte),
    # but for bridge debug mode, set default transmission size = 0x18
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '',               '',   'status',       True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'MCTPxfUnitSize', '',   'xfUnitSize',   True,     config.packetSizeMax))
    cmdAdd('configurationGet', [0x03, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # iol spec assume packet transmission unit size is 64 Byte, but in SMB_BR_DBG mode, Z170 limit, transmition unit size in 24 byte
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'TagOwner',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'SOMEOM',     True,     0))
    cmdAdd('vpdRead', [0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 1.4.1 - MCTP Bad Packet 1 - (FIY)
def MCTPBadPacket1(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send MCTP packet (Get Endpoint ID command) with SOM and EOM not set ("middle" packet)
    # wait for 126 milliseconds(MT2, response timeout)
    config.TimeOutDefault = 126
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
    #  mctp_header(cmd['epid'],som, eom, psn%4, 1, tag)
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=config.mctp_header(0x1D,0, 0, 0, 1, 0), \
                  mctp_header=config.msg_mctp_header(0x02), \
                  mi_header=[], \
                  opCode=[0x02], params=[],\
                  MIC=[])
    cmdAdd('iolMCTPSpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send MCTP packet (Get Endpoint ID command) with SOM not set and EOM set ("middle" packet)
    # wait for 126 milliseconds(MT2, response timeout)
    config.TimeOutDefault = 126
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
    #  mctp_header(cmd['epid'],som, eom, psn%4, 1, tag)
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=config.mctp_header(0x1D,0, 1, 0, 1, 0), \
                  mctp_header=config.msg_mctp_header(0x02), \
                  mi_header=[], \
                  opCode=[0x02], params=[],\
                  MIC=[])
    cmdAdd('iolMCTPSpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 1.4.2 - MCTP Bad Packet 2 - (FYI)
def MCTPBadPacket2(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    MCTPinit([])

    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0))
    cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    
    # step 4. Configuration get with a wrong MIC
    checklist = []
    config.TimeOutDefault = 126
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=[], \
                  mctp_header=[], \
                  mi_header=config.msg_mi_header(0, config.NMIMT_MI), \
                  opCode=[0x04, 0x00, 0x00, 0x00], params=[0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00],\
                  MIC=[0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff])
    cmdAdd('iolMISpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})

    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0))
    cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    
    checklist = []

# Test 1.4.3 - MCTP Bad Packet 3 - (FYI)
def MCTPBadPacket3(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    
    MCTPinit([])

    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})    

    # Send MCTP packet (Get Endpoint ID command) with TO bit set to zero
    # wait for 126 milliseconds(MT2, response timeout)
    checklist = []
    config.TimeOutDefault = 126
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
    #  mctp_header(cmd['epid'],som, eom, psn%4, to, tag)
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=config.mctp_header(0x1D,1 , 1, 0, 0, 0), \
                  mctp_header=config.msg_mctp_header(0x02), \
                  mi_header=[], \
                  opCode=[0x02], params=[],\
                  MIC=[])
    cmdAdd('iolMCTPSpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})

    checklist = []
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 1.4.4 - MCTP Bad Packet 4 - (FYI)
def MCTPBadPacket4(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,    config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


    # Send MCTP packet (Get Endpoint ID command) with with Destination EID set to invalid EID(0x11, 0x22, 0x33)
    # wait for 126 milliseconds(MT2, response timeout)
    config.TimeOutDefault = 126
    DestEID = [0x11, 0x22, 0x33]
    for eid in DestEID:
        checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
        #  mctp_header(cmd['epid'],som, eom, psn%4, to, tag)
        params = dict(isMICmd=True, \
                      isMICP=False, \
                      mctp_xf_header=config.mctp_header(eid,1 , 1, 0, 1, 0), \
                      mctp_header=config.msg_mctp_header(0x02), \
                      mi_header=[], \
                      opCode=[0x02], params=[],\
                      MIC=[])
        cmdAdd('iolMCTPSpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

    # Send MCTP packet (Get Endpoint ID command) with with Destination EID set to valid (0xAB) : initial value
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,    config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 1.4.5 - MCTP Bad Packet 5 - (FYI)
def MCTPBadPacket5(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,    config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send MCTP packet (Get Endpoint ID command) with bad header version(set to 2 instead of 1)
    # wait for 126 milliseconds(MT2, response timeout)
    config.TimeOutDefault = 126
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
    #  mctp_header(cmd['epid'],som, eom, psn%4, to, tag)
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=[0x2, config.ssdEPID, config.srcEPID, (0<<0)|(1<<3)|(0<<4)|(1<<6)|(1<<7)], \
                  mctp_header=config.msg_mctp_header(0x02), \
                  mi_header=[], \
                  opCode=[0x02], params=[],\
                  MIC=[])
    cmdAdd('iolMCTPSpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,    config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# ***********************************************************************
#                           GROUP 2
# ***********************************************************************
# Test2.1 - MCTP Control Instance ID - (FYI)
def MCTPControlInstanceID(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,    config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send MCTP packet (Get Endpoint ID command) with Instance ID set to 0x6, 0xC, 0x11, 0x1F
    # wait for 126 milliseconds(MT2, response timeout)
    InstanceID = [0x6, 0xC, 0x11, 0x1F]
    config.TimeOutDefault = 126
    for id in InstanceID:
        checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'InstanceID', True,     id))
        #  msg_mctp_header(cmd): [mt|ic<<7, Rq<<7 | D<<6 | InstanceID, cmd]
        params = dict(isMICmd=True, \
                      isMICP=False, \
                      mctp_xf_header=[], \
                      mctp_header=[0|0<<7, 1<<7 | 0<<6 | id, 0x02], \
                      mi_header=[], \
                      opCode=[0x02], params=[],\
                      MIC=[])
        cmdAdd('iolMCTPSpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

# ***********************************************************************
#                           GROUP 3
# ***********************************************************************
# Test 3.1 - MCTP Command Set Endpoint ID - (FYI)
def MCTPCommandSetEndpointID(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):

    MCTPinit([])

# Test 3.2 - MCTP Command Get MCTP verison - (FYI)
def MCTPCommandGetMCTPVersion(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # MCTP Get Version Support with Message Type Number set to 0xFF (MCTP base specification Version information)
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getMCTPVerSup',     '', '',   'VnumEntry',        True,     0))
    cmdAdd('getMCTPVerSprt', [0xFF], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # MCTP Get Version Support with Message Type Number set to 0x00
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getMCTPVerSup',     '', '',   'VnumEntry',        True,     0))
    cmdAdd('getMCTPVerSprt', [0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # MCTP Get Version Support with Message Type Number set to 0x00
    # completion code in response data is set to 0x80 (Message Type not support)
    MsgTypeNum = [0x10, 0x70]

    for type in MsgTypeNum:
        checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     0x80))
        # checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getMCTPVerSup',     '', '',   'VnumEntry',        True,     0))
        cmdAdd('getMCTPVerSprt', [type], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

# Test 3.3 - MCTP Command Get Message Type - (FYI)
def MCTPCommandGetMessageType(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # MCTP Get Message Type Support
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['SUCCESS']))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getMCTPMsgTypeSup', '', '',   'MsgTypeCnt',       True,     0))
    cmdAdd('getMCTPMsgTypeSprt', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

#  Test 3.4 - MCTP Command Prepare for Endpoint Discovery
def MCTPCommandPrepareforEndpointDiscovery(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('prePareEPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

#  Test 3.5 - MCTP Command Endpoint Discovery
def MCTPCommandEndpointDiscovery(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

#  Test 3.6 - MCTP Command Get Endpoint ID
def MCTPCommandGetEndpointID(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     config.mctpCtrlComp['SUCCESS']))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


# ***********************************************************************
#                           GROUP 4
# ***********************************************************************
# Test4.1 - NVMe-MI Invalid Opcode - (mandatory)
def NVMeMIInvalidOpcode(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0))
    cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    invalidOP = [{'op':0x08, 'slot':0},
                 {'op':0x29, 'slot':1},
                 {'op':0x5A, 'slot':0},
                 {'op':0xBE, 'slot':1},]
    for para in invalidOP:
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     config.RespMsgSts['InvalidCmdOpCode']))
        params = dict(isMICmd=True, \
                      isMICP=False, \
                      mctp_xf_header=[], \
                      mctp_header=[], \
                      mi_header=config.msg_mi_header(para['slot'], config.NMIMT_MI), \
                      opCode=[para['op'], 0x00, 0x00, 0x00], params=[0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00],\
                     MIC=[])
        cmdAdd('iolMISpec', params, 0x1D, 0, para['slot'], 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0))
    cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test4.2 - NVMe-MI Reserved Identifier - (mandatory)
def NVMeMIReservedIdentifier(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Configuration Get Command requesting MCTP Transmission Unit Size
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0))
    Hset = dict(name='configurationGet', portID= 0x2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Configuration Get Command with Configuration Identifier set to 0x00, 0x04, 0x56, 0xBF
    ConfigID = [0x00, 0x04, 0x56, 0xBF]
    for id in ConfigID:
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(8, 0)))
        Hset = dict(name='configurationGet', portID= 0x2, configID=id)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

# Test 4.3 - NVMe-MI Health Status Change - (Mandatory)
def NVMeMIHealthStatusChange(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Configuration Get with Configuration identifier set to 0x02(Health status change)
    # Ensure that configuration get command returns with successful completion
    # Ensure that the NVMe Management Response field is reserved and that no Response data was returned.
    # MI-spec 1.1 Figure 58 - (NVMe Management Response Field - bits 8:31 of dw 1 of the response)
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',          '', '',   'status',                   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'NVMeManagementResponse',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'ResponseData',             True,     0))
    Hset = dict(name='configurationGet', portID= 0x2, configID=config.NMI_ConfigGetID['HealthStatusChange'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


# Test 4.4 - NVMe-MI Reserved Configuration Identifier - (Mandatory)
def NVMeMIReservedConfigurationIdentifier(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Perform Configuration Get to ensure SMBus is supported
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',          '', '',   'status',                   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'SMBusFreq', '',  'SMBusFrequency',           True,     [1,3]))
    Hset = dict(name='configurationGet', portID= 0x2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Configuration Set Command with configuration identifier 0x03 ( MCTP Transmission Unit Size : Size = 64 Byte)
    # In Bridge debug mode, transmision unit size is 0x18
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'status',                   True,     config.RespMsgSts['success']))
    Hset = dict(name='configurationSet', portID= 0x2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'], MCTPTransmissionUnitSize=config.packetSizeMax)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform configuration set command with configuration identifier set to [0x00, 0x04, 0x56, 0xBF](invalid)
    # Ensure that for the reset of the command with invalid configuration identifer, invalid parameter error response is sent
    configID = [0x00, 0x04, 0x56, 0xBF]
    for id in configID:
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(8, 0)))
        Hset = dict(name='configurationSet', portID= 0x2, configID=id)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

    # Perform Configuration Set Command with configuration identifier set ti SMBus/I2C frequency and frequency set to 100kHz
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'status',                   True,     0))
    Hset = dict(name='configurationSet', portID= 0x2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'], SMBusFrequency=0x01)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform configuration set command with configuration identifier set ot SMBus/I2C Frequency and Frequency set to [0x00, 0x04, 0x0F] and non SMBus/I2C port
    # Ensure that for the reset of commands at invalid Prameter error response is sent
    # Do not specifiy invalid port id, so check all invalid value
    freqSet = [0x00, 0x04, 0x0F]
    for fq in freqSet:
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(9, 0)))
        Hset = dict(name='configurationSet', portID= 0x2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'], SMBusFrequency=fq)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

    port = [0x00]
    port.extend(range(0x04, 0x0F))
    for pid in port:
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(11, 0)))
        Hset = dict(name='configurationSet', portID= pid, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'], SMBusFrequency=0x01)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

# Test 4.5 - NVMe-MI MAXRENT Error - (Mandatory)
def NVMeMIMAXRENTError(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Perform controller health status poll command with following parameters:
    #   a. -report all set:
    #   b. Include PCI Functions set
    #   c.  Controller Status Changes set
    #   d. -MAXRENT set to 0xFF ( which results in 256 entries, as this is zero-based value), all other parameters set to zero
    # Ensure proper response is returned, and status is set to Invalid Paramerer
    # In the Parameter Error Location field of the response the byte position is set to 10 and bit position to 0
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(10, 0)))
    Hset = dict(name='controllerHSP', SCTLID=0, MAXRENT=0xFF, INCF=1, INCPF=0, INCVF=0, ALL=1,\
                                      CSTS=1, CTEMP=0, PDLU=0, SPARE=0, CWARN=0, CCF=0)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('controllerHSP', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

#  Test 4.6 - NVMe-MI Reserved Data Structure Type - ( Mandatory)
def NVMeMIReservedDataStructureType(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Read NVMe-MI Data Structure Command with Data Structure Type set to 0x05
    # iol spec expect returned invalid parameter for nvme-mi spec 1.0a
    # We support nvme-mi spec 1.1,  DTYP = 0x05 (Management Endpoint Buffer Command Support List)
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x02, DTYP=0x05)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    invalidDTYP = [0x23, 0x56, 0x9A, 0xFF]
    for TYP in invalidDTYP:
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(11, 0)))
        Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x02, DTYP=TYP)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('readMIDS', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []



# Test 4.7 - NVMe-MI Invalid VPD Read Size
def NVMeMIInvalidVPDReadSize(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Read VPD with data length set to 7 bytes and offset to 1 byte
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    Hset = dict(name='vpdRead', DOFST= 1, DLEN=7)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    VPDRset = [{'length':5, 'offset':260},
               {'length':300, 'offset':5}]

    for VPDr in VPDRset:
        if(VPDr['length'] > 0x100 and VPDr['length']+VPDr['offset']>0x100):
            checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0xC, 0)))
        elif(VPDr['offset'] > 0x100 and VPDr['length']+VPDr['offset']>0x100):
            checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
        else:
            checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))

        Hset = dict(name='vpdRead', DOFST=VPDr['offset'], DLEN=VPDr['length'])
        Hparams = config.MkMIcmdParams(Hset)
        #LOG.debug('Hparams', Hparams)
        LOG.debug(Hparams)
        cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []


# Test 4.8 - NVMe-MI Invalid VPD Write Status
def NVMeMIInvalidVPDWriteStatus(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Write VPD with data length set to 7 bytes and offset to 1 byte
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    Hset = dict(name='vpdWrite', DOFST= 1, DLEN=7)
    Hparams = config.MkMIcmdParams(Hset)
    Hparams.extend(range(7))
    cmdAdd('vpdWrite', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Write VPD with following setting
    # We have some question in iol spec:
    #  b. in the Parameter Error Location field of the response the byte position is set to 10(0x0A) and bit position to 0.
    VPDWset = [{'length':5, 'offset':260, 'data':range(5)},
               {'length':300, 'offset':5, 'data':range(300)}]

    for VPDr in VPDWset:
        if(VPDr['length']+VPDr['offset']>0x100):
            if(VPDr['length'] > 0x100):
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0xC, 0)))
            elif(VPDr['offset'] > 0x100):
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
        else:
            checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))

        Hset = dict(name='vpdWrite', DOFST=VPDr['offset'], DLEN=VPDr['length'])
        Hparams = config.MkMIcmdParams(Hset)                
        Hparams.extend(VPDr['data'])
        # LOG.info('Hparams', Hparams)
        cmdAdd('vpdWrite', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

    # config.TimeOutDefault = 3000

    # for testidx in range(100):
    #     length = int(random.random()*0x100)
    #     offset = int(random.random()*0x100)
    #     data   = range(length -1 + int(random.random()*2))
    #     if(length+offset>0x100):
    #         if(length > 0x100):
    #             checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
    #             checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0xC, 0)))
    #         elif(offset > 0x100):
    #             checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
    #             checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
    #     elif(len(data) != length):
    #         checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidCmdInDataSize']))
    #     else:
    #         checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    #
    #     Hset = dict(name='vpdWrite', DOFST=offset, DLEN=length)
    #     Hparams = config.MkMIcmdParams(Hset)
    #     Hparams = Hparams + data
    #     note = params['cmd'] + ' length:'+str(length)+' offset:'+str(offset)+' datalen:'+str(len(data))
    #     cmdAdd('vpdWrite', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':note})
    #     checklist = []
    #     if(len(config.gVar['cmdIdle']) < 6):
    #         sleep(0.01)
    #     if(config.gIOLcheck['status'] != 'pass'):
    #         break

    for length in range(0, 257, 17):
        for offset in range(0, 257, 19):
            for datalen in range(3):
                data = range(length -1 + datalen)
                if(length+offset>0x100):
                    if(length > 0x100):
                        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
                        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0xC, 0)))
                    elif(offset > 0x100):
                        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
                        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
                elif(len(data) != length):
                    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidCmdInDataSize']))
                else:
                    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))

                Hset = dict(name='vpdWrite', DOFST=offset, DLEN=length)
                Hparams = config.MkMIcmdParams(Hset)
                Hparams.extend(data)
                # LOG.info('Hparams', Hparams)
                note = ' length:'+str(length)+' offset:'+str(offset)+' datalen:'+str(len(data))
                cmdAdd('vpdWrite', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':note})
                checklist = []

                if(len(config.gVar['cmdIdle']) > 6):
                    sleep(0.01)
                # sleep(0.01)
            if(config.gIOLcheck['status'] != 'pass'):
                break
        if(config.gIOLcheck['status'] != 'pass'):
            break



#  Test 4.9 - NVMe-MI Invalid Parameter Status
def NVMeMIInvalidParameterStatus(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Start with Endpoint discovery
    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Configuration Get TUsize command to slot 0 with Invalid Config id = 0x04
    # Ensure the invalid parameter status response shall be sent when command message contain invalid parameter
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
    Hset = dict(name='configurationGet', portID= 2, configID=0x04)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send NVMe-MI Read VPD with offset set to more than 256
    # Ensure the invalid parameter status response shall be sent when command message contain invalid parameter
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
    Hset = dict(name='vpdRead', DOFST= 260, DLEN=0x10)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


    # Send NVMe-MI Read VPD with offset set to more than 256
    # Ensure the invalid parameter status response shall be sent when command message contain invalid parameter
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
    Hset = dict(name='vpdRead', DOFST= 260, DLEN=0x10)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


    # Send NVMe-MI data structure command with invalid DTYP = 0x05
    # Ensure the invalid parameter status response shall be sent when command message contain invalid parameter
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
    Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x2, DTYP=0x05)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


# Test 4.10 - NVMe-MI Invalid Command Size - (Mandatory)
def NVMeMIInvalidCommandSize(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    # Start with Endpoint discovery
    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


    # Perform Configuration Get TUsize command to slot 0
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


    # Perform Configuration Get TUsize command to slot 0 with length = 12
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidCmdSize']))
    # cmdAdd('configurationGet', [0x03, 0x00, 0x00, 0x02], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    cmdAdd('configurationGet', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []



# ***********************************************************************
#                           GROUP 5
# ***********************************************************************
# Test5.1 - NVMe-MI Invalid Opcode - (mandatory)
def NVMeMIMessageType(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []

    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',  '', '',   'MsgType',   True,     0x04))
    cmdAdd('getState', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})

# Test5.2 - NVMe-MI Message IC - (Mandatory)
def NVMeMIMessageIC(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0x00))
    cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # step 4. Configuration get with IC = 0, params: configuraiton identifier=SMBus/i2c Frequency(0x01), Port identifier=0x02
    config.TimeOutDefault = 126
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=[], \
                  mctp_header=[], \
                  mi_header=[4|0<<7, 0|(config.NMIMT_MI<<3)|(0<<7), 0, 0], \
                  opCode=[0x04, 0x00, 0x00, 0x00], params=[0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00],\
                  MIC=[])
    cmdAdd('iolMISpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0x00))
    cmdAdd('configurationGet', [0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 5.3 - NVMe-MI CRC Check - (Mandatory)
def NVMeMICRCCheck(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Start with Endpoint discovery
    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Configuration Get - Transmission unit Size
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'MIC',      False,     0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send Control Primitive with Opcode = Replay
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'replay',         '', '',   'RR',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',             '', '',   'MIC',          False,     0))
    cmdAdd('replay', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Add replay message checking list
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',             '', '',   'MIC',          False,     0))
    config.gIOLcheck['CP_ChkList'] = {'Enable':True, 'list':checklist, 'note':''}
    checklist = []

# Test 5.4 - NVMe-MI Command Slot - (Mandatory)
def NVMeMICommandSlot(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Perform Get state Control primitive Request command slot 0
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_CP))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    cmdAdd('getState', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Get state Control primitive Request command slot 1
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_CP))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    cmdAdd('getState', [0x00, 0x00, 0x00], 0x1D, 0, 1, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Configuration Get MI Command(CFG ID 0x1) to the command slot 0
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'MIC',      False,     0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Configuration Get MI Command(CFG ID 0x1) to the command slot 1
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'MIC',      False,     0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 1, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 5.6 - NVMe-MI MCTP packet padding - (Mandatory)
def NVMeMIMCTPpacketPadding(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Ensure that the Get Endpoint ID command returns with successful completion during initializetion
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,     config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Get Transmission Unit size
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    # Ensure that Get Transmission Unit Size returns the default value 64
    # In debug bridge mode, linitation of PC, value = 0x18
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',                 'status',       True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'MIC',      False,     0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 1, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Excute NVMe-MI read with Data Offset = 0, and Data Length = 256
    # Ensure that the MCTP packet with EOM = 1 in the VPD Response Messge has the smallest size and that
    # the start packet and every other packet is bigger than the end packet
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',      True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'MIC',         False,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'PktSmallest', False,    -1))
    Hset = dict(name='vpdRead', DOFST= 0, DLEN=256)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 5.7 - NVMe-MI Message Integrity Check - (Mandatory)
def NVMeMIMessageIntegrityCheck(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Start with Endpoint discovery
    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Get Transmission Unit size
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    # Ensure that Get Transmission Unit Size returns the default value 64
    # In debug bridge mode, linitation of PC, value = 0x18
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',       True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'MIC',      False,     0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []


    # Send Configuration Get TUSize command to command Slot 0
    config.TimeOutDefault = 150
    checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=[], \
                  mctp_header=[], \
                  mi_header=config.msg_mi_header(0, config.NMIMT_MI), \
                  opCode=[0x04, 0x00, 0x00, 0x00], params=[config.NMI_ConfigGetID['MCTPTransmissionUnitSize'], 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00],\
                  MIC=[0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff])
    cmdAdd('iolMISpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Get Transmission Unit size
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    # Ensure that Get Transmission Unit Size returns the default value 64
    # In debug bridge mode, linitation of PC, value = 0x18
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',       True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '', '',   'MIC',      False,     0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 6.1 - NVMe-MI Reserved Fields - (Mandatory)
def NVMeMIReservedFields(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Perform Get State Control Primitive Request to the Management Endpoint Command Slot 0, wait for response
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'SSTA',         True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'CMNICS',       True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BMICE',        True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'WPTT',         True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UTUNT',        True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BHVS',         True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UDSTID',       True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'ITU',          True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UMEP',         True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'OSPSN',        True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BUEMP',        True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BPOPL',        True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'NSSRO',        True,     0x00))
    # checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'PFLG',         True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
    cmdAdd('getState', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Configuration Get MI Command(CFG ID 0x1) to the command slot 0
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '',           '',   'status',   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '',           '',   'MIC',      False,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',          'SMBusFreq',  '',   'reserved', True,      0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',          'SMBusFreq',  '',   'reserved0',True,      0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 6.2 - NVMe-MI Error Response Code - (Mandatory)
def NVMeMIErrorResponseCode(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Start with Endpoint discovery
    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform normal Configuration Get MI Command to the command slot 0
    # Ensure that for each command the CSI field in the response Message matchs the CSI field in the Request message
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '',           '',   'status',   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',                      '',           '',   'MIC',      False,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',          'SMBusFreq',  '',   'reserved', True,      0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',          'SMBusFreq',  '',   'reserved0',True,      0))
    Hset = dict(name='configurationGet', portID= 2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send NVMe-MI command with undefined opcode 0x08
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidCmdOpCode']))
    params = dict(isMICmd=True, \
                  isMICP=False, \
                  mctp_xf_header=[], \
                  mctp_header=[], \
                  mi_header=config.msg_mi_header(0, config.NMIMT_MI), \
                  opCode=[0x08, 0x00, 0x00, 0x00], params=[0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00],\
                 MIC=[])
    cmdAdd('iolMISpec', params, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send Configuration Get SMBusI2C Freq with length = 12, we use 16
    # Why not length = 16, for header(4)+ opcode+reserved(4) + DW0(4) + MIC(4)
    # Check that Generic Response with the proper code is returned for Invalid Command Opcode(0x03),
    # snd for Invalid Command Size (0x05) and Invalid Command Input Data Size (0x06)
    # Question :
    #   In iol spec list 2 command with error return only 2,
    # but, request 3 check list, make confuse
    # Test Intel SSD, order of precedence : 03h --> 05h --> 06h
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidCmdSize']))
    cmdAdd('configurationGet', [config.NMI_ConfigGetID['MCTPTransmissionUnitSize'], 0x00, 0x00, 0x02], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 7.1 - NVMe-MI Response Tag - (Mandatory)
def NVMeMIResponseTag(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Perform Get State Control Primitive Request to the Management Endpoint Command Slot 0, with tag value = 0x01
    # Ensure the tag value in response matches the one in request
    # We send value from 0~FF
    for tagk in range(0x100):
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     tagk))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
        cmdAdd('getState', [tagk, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

    # Repeat the above for Endpoint Command Slot 1
    for tagk in range(0x100):
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     tagk))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
        cmdAdd('getState', [tagk, 0x00, 0x00], 0x1D, 0, 1, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

# Test 7.2 - NVMe-MI Response Message - (Mandatory)
def NVMeMIResponseMessage(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Start with Endpoint discovery
    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send Control Primitive with Opcode = Pause
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'pause',          '', '',   'reserved',     True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'pause',          '', '',   'reserved1',    True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'pause',          '', '',   'PFSS0',        True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'pause',          '', '',   'PFSS1',        True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
    cmdAdd('pause', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send Control Primitive with Opcode = resume
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'resume',         '', '',   'reserved',     True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
    cmdAdd('resume', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send Control Primitive with Opcode = abort
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'abort',          '', '',   'CPAS',         True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'abort',          '', '',   'reserved',     True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'abort',          '', '',   'reserved0',    True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
    cmdAdd('abort', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test 7.3 - NVMe-MI Get State Primitive Response - (FYI)
def NVMeMIGetStatePrimitiveResponse(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Ensure that the Get Endpoint ID command returns with successful completion during initializetion
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,     config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send Get State Control Primitive Request with CESF = 1
    # Send a second Get State Control Primitive Request with CESF = 1
    for idx in range(2):
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
        if(idx ==1):
            # Ensure that the Get State Control Primitive Response sent in response to the second Get State Control
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'SSTA',         True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'CMNICS',       True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BMICE',        True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'WPTT',         True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UTUNT',        True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BHVS',         True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UDSTID',       True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'ITU',          True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UMEP',         True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'OSPSN',        True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BUEMP',        True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BPOPL',        True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'NSSRO',        True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'PFLG',         True,     0x00))
            checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
        Hset = dict(name='getState', CESF=1, tag=0)
        Hparams = config.MkMICtrlPrimitiveCmdParams(Hset)
        cmdAdd('getState', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

    #     Test Procedure:
    # 1. Perform MCTP initialization
    # 2. Execute Get EndPointID command
    # 3. Send Get State Control Primitive Request with CESF = 1
    # 4. Send a second Get State Control Primitive Request with CESF = 1
    # 5. Send Get EndPoint Id with a Bad Header Version
    # 6. Send Get State Control Primitive with CESF = 0
    # 7. Send Get State Control Primitive with CESF = 1
    # 8. Send Get State Control Primitive with CESF = 0
    # 9. Repeat the above with:
    # 10. Send Get EndPoint Id with EOM = 0 and SOM = 0 (Middle Packet)
    # 11. Send Get EndPoint Id with a Destination Endpoint ID = 0x11
    # 12. Send Get EndPoint Id with a Tag Owner = 01
    # 13. Send Configuration Get - MCTP Transmission Unit Size with CRC = 0x123AB
    # 14. Send Configuration Get - MCTP Transmission Unit Size with LCRC = 0xAB (Only for VDM)
    # Observable Results:
    # 1. Ensure that the Get State Control Primitive Response sent in response to the second Get State Control
    # Primitive Request has bytes 07:08 are all cleared.
    # 2. Ensure that Bit 7 is 1 for Bad Header Version.
    # 3. Ensure that Bit 10 is 1 for the Middle Packet.
    # 4. Ensure that Bit 8 is 1 for Unknown Destination ID.
    # 5. Ensure that Bit 12 is 1 for Bad Tag Owner.
    # 6. Ensure that Bit 4 is 1 for Bad CRC.
    # 7. Ensure that Bit 13 is 1 for Bad LCRC. (Only for VDM)
    # Note:
    #  This test looks like testing dropped Packets in DSP0236
    TestParams = [ # Get Endpoint with a Bad Header Version
                  {'name':'iolMCTPSpec',
                   'params': dict(isMICmd=False, isMICP=False, mctp_xf_header=[0x2, config.ssdEPID, config.srcEPID, (0<<0)|(1<<3)|(0<<4)|(1<<6)|(1<<7)],
                                  mctp_header=config.msg_mctp_header(0x02), mi_header=[], opCode=[0x02], params=[], MIC=[]),
                    'value':   [0,0,0,0,  0,0,0,1,  0,0,0,0,  0,0,0,0],
                    'note':'Get Endpoint with a Bad Header Version'},
                   # Get EndpointID with EOM = 0 and SOM=0 (Middle Packet)
                   # mctp_header(epid, som, eom, seq, to, tag)
                  {'name':'iolMCTPSpec',
                     'params': dict(isMICmd=False, isMICP=False, mctp_xf_header=config.mctp_header(config.ssdEPID,0, 0, 0, 1, 0),
                                    mctp_header=config.msg_mctp_header(0x02), mi_header=[], opCode=[0x02], params=[], MIC=[]),
                      'value':   [0,0,0,0,  0,0,0,0,  0,0,1,0,  0,0,0,0],
                      'note':'Get EndpointID with EOM = 0 and SOM=0 (Middle Packet)'},
                   # Get EndpointID with  a Destination Endpoint ID = 0x11
                   # mctp_header(epid, som, eom, seq, to, tag)
                  {'name':'iolMCTPSpec',
                     'params': dict(isMICmd=False, isMICP=False, mctp_xf_header=config.mctp_header(0x11,1, 1, 0, 1, 0),
                                    mctp_header=config.msg_mctp_header(0x02), mi_header=[], opCode=[0x02], params=[], MIC=[]),
                      'value':   [0,0,0,0,  0,0,0,0,  1,0,0,0,  0,0,0,0],
                      'note':'Get EndpointID with  a Destination Endpoint ID = 0x11'},
                    # Get Endpoint ID with a Tag Ower = 01
                    # mctp_header(epid, som, eom, seq, to, tag)
                    # I'm confused, in spec DSP0236 v1.2.1, TO bit =1b is correct for mctp request messages,
                    # but, in iol test spec, this cause an error, Why????
                    # In DSP0236 Dropped Packets, TO bit =0 is illegal,
                    # This test, TO bit should be 0
                  {'name':'iolMCTPSpec',
                     'params': dict(isMICmd=False, isMICP=False, mctp_xf_header=config.mctp_header(config.ssdEPID,1, 1, 0, 0, 0),
                                    mctp_header=config.msg_mctp_header(0x02), mi_header=[], opCode=[0x02], params=[], MIC=[]),
                      'value':   [0,0,0,0,  0,0,0,0,  0,0,0,0,  1,0,0,0],
                      'note':'Get Endpoint ID with a Tag Ower = 0'},
                    # send Configuration Get - MCTP Transmission Unit Size with CRC = 0x123AB
                  {'name':'iolMISpec',
                     'params': dict(isMICmd=True, isMICP=False, mctp_xf_header=[], mctp_header=[],
                                     mi_header=config.msg_mi_header(0, config.NMIMT_MI), opCode=[0x04, 0x00, 0x00, 0x00],
                                     params=[0x03, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00],
                                     MIC=[0xAB,0x23,0x01,0x00,0x00,0x00,0x00,0x00]),
                      'value':   [0,0,0,0,  1,0,0,0,  0,0,0,0,  0,0,0,0],
                      'note':'send Configuration Get - MCTP Transmission Unit Size with CRC = 0x123AB'},
                  ]

    config.TimeOutDefault = 126
    for SetPara in TestParams:
        checklist.append(mkMCTPctrlMsgCheck('f_packet',  'none',  '', '',   'PktDrop',   False,     0))
        cmdAdd(SetPara['name'], SetPara['params'], 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':SetPara['note']})
        checklist = []

        # Send Get State Control Primitive with CESF = 0
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
        # Ensure specific bit is set
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'SSTA',         True,     SetPara['value'][0]+SetPara['value'][1]<<1))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     SetPara['value'][2]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'CMNICS',       True,     SetPara['value'][3]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BMICE',        True,     SetPara['value'][4]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'WPTT',         True,     SetPara['value'][5]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UTUNT',        True,     SetPara['value'][6]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BHVS',         True,     SetPara['value'][7]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UDSTID',       True,     SetPara['value'][8]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'ITU',          True,     SetPara['value'][9]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UMEP',         True,     SetPara['value'][10]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'OSPSN',        True,     SetPara['value'][11]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BUEMP',        True,     SetPara['value'][12]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BPOPL',        True,     SetPara['value'][13]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'NSSRO',        True,     SetPara['value'][14]))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'PFLG',         True,     SetPara['value'][15]))
        checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,     0))
        Hset = dict(name='getState', CESF=0, tag=0)
        Hparams = config.MkMICtrlPrimitiveCmdParams(Hset)
        cmdAdd('getState', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':SetPara['note']})

        # Send Get State Control Primitive with CESF = 1
        Hset = dict(name='getState', CESF=1, tag=0)
        Hparams = config.MkMICtrlPrimitiveCmdParams(Hset)
        cmdAdd('getState', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'clear status'})
        checklist = []

        # Send Get State Control Primitive with CESF = 0
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
        # checklist , Ensure cleared
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'SSTA',         True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'reserved',     True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'CMNICS',       True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BMICE',        True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'WPTT',         True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UTUNT',        True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BHVS',         True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UDSTID',       True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'ITU',          True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'UMEP',         True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'OSPSN',        True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BUEMP',        True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'BPOPL',        True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'NSSRO',        True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'getState',       '', '',   'PFLG',         True,     0x00))
        checklist.append(mkMCTPctrlMsgCheck('f_packet',        'none',           '', '',   'MIC',          False,    0))
        Hset = dict(name='getState', CESF=0, tag=0)
        Hparams = config.MkMICtrlPrimitiveCmdParams(Hset)
        cmdAdd('getState', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'check status clear'})
        checklist = []

# Test 7.4 - NVMe-MI Response Message Replay - (Mandatory)
def NVMeMIResponseMessageReplay(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Ensure that the Get Endpoint ID command returns with successful completion during initializetion
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',     '', '',   'CompletionCode',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved0',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'reserved1',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b10))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointIDType',   False,    0b11))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_data',  'getEPID',  '', '',   'EndpointID',       True,     config.ssdEPID))
    cmdAdd('getEPID', [], 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Perform Configuration Set Command with configuration identifier 0x03 ( MCTP Transmission Unit Size : Size = 64 Byte)
    # In Bridge debug mode, transmision unit size is 0x18
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'status',                   True,     config.RespMsgSts['success']))
    Hset = dict(name='configurationSet', portID= 0x2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'], MCTPTransmissionUnitSize=config.packetSizeMax)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Send Control Primitive with Opcode = Replay
    # Ensure that the replay control rimitive returns with success
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'replay',         '', '',   'RR',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'replay',         '', '',   'reserved',     True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'replay',         '', '',   'reserved1',    True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',             '', '',   'MIC',          False,     0))
    cmdAdd('replay', [0x00, 0x00, 0x00], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Add replay message checking list
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'status',                   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',             '', '',   'MIC',          False,     0))
    config.gIOLcheck['CP_ChkList'] = {'Enable':True, 'list':checklist, 'note':''}
    checklist = []

# Test 7.5 - NVMe-MI Response Replay Offset (RRO) - (Mandatory)
def NVMeMIResponseReplayOffsetRRO(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Read VPD with data length set to 256 bytes and offset to 0 byte
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    Hset = dict(name='vpdRead', DOFST= 0, DLEN=256)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('vpdRead', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # endendendendendend

    # Send Control Primitive with Opcode = Replay with Response Replay Offset set to 2
    # Ensure that the replay control rimitive returns with success
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'status',       True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'ctrlprimitive',  '', '',   'Tag',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'replay',         '', '',   'RR',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'replay',         '', '',   'reserved',     True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_ctrl_prim',  'replay',         '', '',   'reserved1',    True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',             '', '',   'MIC',          False,     0))
    Hset = dict(name='replay', RRO=2, tag=0)
    Hparams = config.MkMICtrlPrimitiveCmdParams(Hset)
    cmdAdd('replay', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'check status clear'})
    checklist = []

    # Add replay message checking list
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'MsgType',      True,     config.MT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'IC',           True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'CSI',          True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'R',            True,     0x00))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'NVMeMIMsgType',True,     config.NMIMT_MI))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'ROR',          True,     0x01))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',     'none',           '', '',   'reserved',     True,     0x00))

    # checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',             '', '',   'MIC',          False,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'none',             '', '',   'ReplayRRO',    False,     0))
    config.gIOLcheck['CP_ChkList'] = {'Enable':True, 'list':checklist, 'note':''}
    checklist = []

# Test8.1 - NVMe-MI response Header - (Mandatory)
def NVMeMIResponseHeader(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Configuration Get Command requesting MCTP Transmission Unit Size
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',   'status',   True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',   'none',              '', '',   'R',        True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',   'none',              '', '',   'reserved', True,     0))
    Hset = dict(name='configurationGet', portID= 0x2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test8.2 - NVMe-MI Configuration Set - (Mandatory)
def NVMeMIConfigurationSet(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Perform Configuration Set Command with configuration identifier 0x03 ( MCTP Transmission Unit Size : Size = 64 Byte)
    # In Bridge debug mode, transmision unit size is 0x18
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'status',                   True,     config.RespMsgSts['success']))
    Hset = dict(name='configurationSet', portID= 0x2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'], MCTPTransmissionUnitSize=config.packetSizeMax)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    ConfigID = [0x00, 0x04, 0x56, 0xBF]

    for id in ConfigID:
        # Perform Configuration Set Command with configuration identifier set to 0x00
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'NVMeMICommandResponseMsg',  '', '',   'status',                   True,     config.RespMsgSts['InvalidParams']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',                      True,     config.MkParamsErrLocation(8, 0)))
        Hset = dict(name='configurationSet', portID= 0x2, configID=id)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('configurationSet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

# Test8.3 - NVMe-MI Config Get Response - (Mandatory)
def NVMeMIConfigGetResponse(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Configuration Get Command requesting MCTP Transmission Unit Size
    # Ensure :
    #   a. Bit23:16 of the NVMe Management Response field are reserved
    #   b. Bit15:0 return the default size of 0x40 (Bridge 0x18)
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '',               '',   'status',      True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'MCTPxfUnitSize', '',   'xfUnitSize',  True,     config.packetSizeMax))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'MCTPxfUnitSize', '',   'reserved0',   True,     0))
    Hset = dict(name='configurationGet', portID= 0x2, configID=config.NMI_ConfigGetID['MCTPTransmissionUnitSize'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Configuration Get Command requesting SMBus/I2C Frequency
    # Ensure :
    #   a. Bit23:4 of the NVMe Management Response field are reserved
    #   b. Bit3:0 return the valid frequency encoding

    # Perform Configuration Get to ensure SMBus is supported
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  '', '',           'status',                   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'SMBusFreq', '',  'SMBusFrequency',           True,     [1,3]))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'SMBusFreq', '',  'reserved',                 True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ConfigurationGet',  'SMBusFreq', '',  'reserved0',                True,     0))
    Hset = dict(name='configurationGet', portID= 0x2, configID=config.NMI_ConfigGetID['SMBusI2CFrequency'])
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('configurationGet', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

# Test8.4 - NVMe-MI Health Status Poll - (Mandatory)
def NVMeMIHealthStatusPoll(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Note:
    # In UNH-IOL Test plan for NVMe-MI Conformance Version 12.0
    # Test procedure let us to send Configuration Get Health Status Poll
    # But Observable result check for Read NVMe-MI Data Structure,
    # References for NVMe-MI Specification Section 5.4,
    # but in section 5.4 is NVM Subsystem Health Status Poll
    # This make me confused ....................

    # Send Read NVMe-MI Data structure
    #  Observable Results:
    #   1. Ensure that a proper response is returned with status set to Success
    #   2. Bits 23:16 of dw0 of the NVMe Management response are reserved for all responses
    #   3. Check Bits 15:00 of dw0 for response length for all responses
    #   4. Ensure that for the when DTYP is set to Subsystem Information (0x00)
    #   5. Check that the response length = 12 + 32 = 44 bytes
    #   6. BYTES 31:03 are reserved
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'status',         True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'RespDataLen',    True,     32))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'reserved',       True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'NvmSubSysInfo', '',    'reserved0',      True,     0))
    Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x00, DTYP=0x00)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x00'})
    checklist = []

    #   7. Ensure that for the when DTYP is set to Port Information (0x01)
    #   8. Check that the response length = 12 + 32 = 44 bytes
    #   9. BYTES 07:04 are reserved
    #   10. BYTE 9 bits 7:3 are reserved, but in NVMe-MI spec 1.1 valid value is 1~3
    #   11. BYTES 31-13 are reserved
    #   12. BYTE 01 is reserved
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'status',         True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'RespDataLen',    True,     32))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'reserved',       True,     0))
    # Ensure port type is 2h for SMBus
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'PortInfoData', '',            'PortType',       True,     2))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'PortInfoData', '',            'reserved0',      True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'PortInfoData', '',            'MaxMCTPxfUnit',  True,     config.packetSizeMax))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'PortInfoData', '',            'MangmentEPbuf',  True,     0))
    # Byte 08:31 Port type specific : SMBus
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'PortInfoData', 'PCIe',        'reserved1',      True,     0))
    # Note:
    #   IOL spec define reserved byte 13:31, is it means the SMBus specific data?
    #   MI spec 1.1, PCIe port specific data is reserved from byte 14:31, but SMBus specific data reserved from byte 13:31
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'PortInfoData', 'PCIe',        'reserved2',      True,     0))
    Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x02, DTYP=0x01)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x01'})
    checklist = []

    #   13. Ensure that for the when DTYP is set to Controller List (0x02)
    #   14. Check that the response length = 12 + 8 = 20 bytes (4 bytes per controller)
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'status',         True,     config.RespMsgSts['success']))
    #checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'RespDataLen',    True,     32))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'RespDataLen',    True,     4))
    Hset = dict(name='readMIDS', CTRLID=0x01, portID=0x00, DTYP=0x02)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x02'})
    checklist = []

    #   15. Ensure that for the when DTYP is set to Controller Information (0x03)
    #   16. Check that the response length = 12 + 32 = 44 bytes
    #   17. BYTES 7:1 are reserved
    #   What is checklist 17 means????????
    #   This area have data... why it must reserved
    #   18. BYTES 4-1 are reserved
    #   19. BYTE 5 bits 7:1 are reserved
    #   20. BYTES 31:16 are reserved
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'status',         True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'RespDataLen',    True,     32))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'CtrlInfo', '',                'reserved1',      True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'CtrlInfo', '',                'reserved2',      True,     0))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  'CtrlInfo', '',                'reserved3',      True,     0))
    Hset = dict(name='readMIDS', CTRLID=0x01, portID=0x00, DTYP=0x03)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x03'})
    checklist = []

    #   21. Ensure that for the when DTYP is set to optional Commands supported (0x04)
    #   22. Check that the response length = 12 + 6 = 18 bytes (CMD0 and CMD1)
    #   23. bits 2:0 and bit 7 of BYTE 00 are reserved for each entry in the list
    #   Why optional command support list is 2 ?????????????????????????????????????????????
    #   In MI spec, this field list the optional command for each NMIMT optional opcode
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'status',         True,     config.RespMsgSts['success']))
    #checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'RespDataLen',    True,     6))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                        'RespDataLen',    True,     10))
    Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x00, DTYP=0x04)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x04'})
    checklist = []

# Test 8.5 - NVMe-MI Controller Health Status Poll - (FYI)
def NVMeMIControllerHealthStatusPoll(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])
    checklist = []

    # Note : The IOL test plan seperate 2 case, but it looks the same
    #        Did not found different.....Why???

    # Case 1: NVMe-MI 1.0 ECN 003 or NVMe-MI 1.0a or higher Not Implemented (M)
    if(config.NVMeMI_ver == 'Revision 1.0a'):
        # 1. The following procedure is only applicable to a device implementing NVMe-MI 1.0 which has not
        #    implemented NVMe.MI 1.0 ECN003.

        # Perform Controller Health Status Poll Command with the following parameters:Report all set, Include PCI
        # Functions set, Controller Status Changes set,MAXRENT set to 0x01, all other parameters set to zero.Wait
        # for the Response message

        # Observable Results:
        # 1. Ensure that the proper response is returned, and status is set to Success
        # 2. Ensure that for the following bits are reserved in the response, and cleared to 0.
        # a. Bits 15:8 in DWORD 1
        # 3. Bits 31:24 in DWORD 2, Bits 31:5 in DWORD 4, Bits 31:0 in DWORD 5, Ensure that if a Controller Health
        # Data Structure is included in the response, that RENT (bits 23:16 in DWORD 1) use a 0 based value (i.e a
        # value of 0 indicated 1 Data Structure included).
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved1',True,     0))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved2',True,     0))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved3',True,     0))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved4',True,     0))
        Hset = dict(name='controllerHSP', SCTLID=0, MAXRENT=0x01, INCF=1, INCPF=0, INCVF=0, ALL=1,\
                                          CSTS=1, CTEMP=0, PDLU=0, SPARE=0, CWARN=0, CCF=0)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('controllerHSP', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []
    # Case 2: NVMe-MI 1.0 ECN 003 or NVMe-MI 1.0a or higher Implemented (M)
    else:
        # 1. The following procedure is only applicable to a device implementing NVMe.MI 1.0 which has implemented
        #    ECN003 and to devices will implement NVMe-MI 1.0a or higher.

        # Perform Controller Health Status Poll Command with the following parameters: Report all set, Include PCI
        # Functions set, Controller Status Changes set, MAXRENT set to 0x01, all other parameters set to zero.

        # Observable Results:
        # 1. Ensure that the proper response is returned, and status is set to Success
        # 2. Ensure that for the following bits are reserved in the response, and cleared to 0.
            # a. Bits 15:8 in DWORD 1,  note: from nvme-mi spec 1.1, controllerHSP response reserved is bit 00:15
            # b. Bits 31:24 in DWORD 2, note: this is in nvme-mi spec 1.1, figure 77 CSTS 08:15
            # c. Bits 31:5 in DWORD 4,  note: this is in nvme-mi spec 1.1, figure 77 CWARN 05:07
            # d. Bits 31:0 in DWORD 5   note: this is in nvme-mi spec 1.1, figure 77 Byte 09:15
        # 3.Ensure that if a Controller Health Data Structure is included in the response, that RENT (bits 23:16 in
        #   DWORD 1) is set to a non-zero value.
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved1',True,     0))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved2',True,     0))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved3',True,     0))
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ControllerHSP',             '', '',   'reserved4',True,     0))


        #print(checklist)
        #Hset = dict(name='controllerHSP', SCTLID=0, MAXRENT=0x01, INCF=1, INCPF=0, INCVF=0, ALL=1,\
        Hset = dict(name='controllerHSP', SCTLID=1, MAXRENT=0x01, INCF=1, INCPF=0, INCVF=0, ALL=1,\
                                          CSTS=1, CTEMP=0, PDLU=0, SPARE=0, CWARN=0, CCF=0)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('controllerHSP', Hparams, 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
        checklist = []

# Test 8.6 - NVMe-MI Read Data Structure - (Manadatory)
def NVMeMIReadDataStructure(params):

    LOG.info('Test code not ready')
    config.ioltestEn = 0
    threadctrl.trdCtrl('normal')

    # Note:
    #  The iol spec violate nvme-mi spec, do not known how to implement it

# Test 8.7 - NVMe-MI Data Length - (Mandatory)
def NVMeMIDataLength(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Ensure that the response to MCTP Command Prepare for Endpoint Discovery returns with successful Completion
    # Note : SMBus should return ERROR_UNSUPPORT_CMD as Completion Code
    checklist.append(mkMCTPctrlMsgCheck('f_mctp_head',  'none',              '', '',   'CompletionCode',   True,     config.mctpCtrlComp['ERROR_UNSUPPORTED_CMD']))
    cmdAdd('EPdiscovery', [], 0x1D, 0, 0, 0, {'Enable':True, 'list':checklist, 'note':''})
    checklist = []

    # Case 1: Verify NVMSSI Data Length (M)
    # Test Procedure:
    #   1. Perform Endpoint Discovery
    #   2. Send Configuration Read NVMe-MI Data Structure: with DTYP = 0x00
    # Observable Results:
    #   1. Verify the response length is 32
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'status',         True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'RespDataLen',    True,     32))
    Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x00, DTYP=0x00)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x00'})
    checklist = []

    # Case 2: Verify PortInfo Data Length (M)
    # Test Procedure:
    #   1. Perform Endpoint Discovery
    #   2. Send Configuration Read NVMe-MI Data Structure: with DTYP = 0x01
    # Observable Results:
    #   1. Ensure Response Data Length is 32
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'status',         True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'RespDataLen',    True,     32))
    Hset = dict(name='readMIDS', CTRLID=0x00, portID=0x02, DTYP=0x01)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x01'})
    checklist = []

    # Case 3: Verify CtrlrList Data Length (M)
    # Test Procedure:
    #   1. Perform MCTP Initialization
    #   2. -Perform Read NVMe-MI Data Structure with DTYP set to 0x02 (Controller List)
    #   3. -Wait for Response Message
    # Observable Results:
    #   1. Ensure that a proper response is returned with status set to Success
    #       a. Bits 23:16 of dw0 of the response are reserved for all responses
    #       b. Check Bits 15:00 of dw0 for response length for all responses
    #       c. Ensure that for the when DTYP is set to Controller List (0x02)
    #   2. Check that the response length = 12 + 8 = 20 bytes (4 bytes per controller)
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'status',         True,     config.RespMsgSts['success']))
    #checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'RespDataLen',    True,     20))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'RespDataLen',    True,     4))
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'ReadNVMeMIDataStructure',  '', '',                 'reserved',       True,     0))
    Hset = dict(name='readMIDS', CTRLID=0x01, portID=0x00, DTYP=0x02)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('readMIDS', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Read MIDS with DTYP=0x02'})
    checklist = []


# This is self test, for identify all case
def NVMeMIIdentifyAllCase(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # Reference : NVM Express revision 1.3
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    Hset = dict(name='Identify', NSID=0xffffffff, cmdflag=0x00, ctrlID=0x00, DataOffset=0x00, DataLength=0x1000, CNS=0x00, CNTID=0x00)
    Hparams = config.MkAdminCmdParams(Hset)
    cmdAdd('Identify', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':False, 'list':[], 'note':''})

def genRandomPattern(params):
    biff =[]
    for _ in range(params['length']):
        biff.append(int(params['range'][0] + random.random()*(params['range'][1]-params['range'][0])))

    return biff

def NVMeMIVpdReadWriteTest(params):
    # cmdAdd(name, params, sa, epid, slot, delay, respCheck):
    # mkMCTPctrlMsgCheck(type, cmd, op, subOP, name, equal, value):
    checklist = []
    MCTPinit([])

    # first read vpd data, save it in buffer "origVPDdata"
    checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
    checklist.append(mkMCTPctrlMsgCheck('f_packet',      'VPDread',  'saveData',          '',   'Vpdinit',  True,     [0,256]))
    Hset = dict(name='vpdRead', DOFST= 0, DLEN=256)
    Hparams = config.MkMIcmdParams(Hset)
    cmdAdd('vpdRead', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'Backup vpd data'})
    checklist = []

    tSet = [{'offset':1, 'length':5},
            {'offset':1, 'length':7},
            {'offset':1, 'length':9},
            {'offset':1, 'length':17},
            {'offset':5, 'length':5},
            {'offset':5, 'length':7},
            {'offset':5, 'length':9},
            {'offset':5, 'length':17},
            {'offset':1, 'length':165},
            {'offset':5, 'length':189},
            {'offset':17, 'length':87},
            {'offset':37, 'length':97},
           ]
    for idx, setting in enumerate(tSet):
        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
        checklist.append(mkMCTPctrlMsgCheck('f_packet',      'VPDread',  'compare',          '',    'VPDcomp',  True,     [setting['offset'],setting['length']]))
        Hset = dict(name='vpdRead', DOFST= setting['offset'], DLEN=setting['length'])
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('vpdRead', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':'VPD read compare offset :{} length:{}'.format(setting['offset'],setting['length'])})
        checklist = []

    # return 0
    # Thie test for not aligned length and offset,
    # check if the vpd read write get bug
    # Start test, use "testVPDpattern"
    idx =0
    while(idx < 100):
        idx = idx+1
        pattern = genRandomPattern(dict(length=2, range=[0x00,0xFF]))
        setting = dict(offset=pattern.pop(), length=pattern.pop())

        if(setting['offset']+setting['length']>0x100):
            if(setting['length'] > 0x100):
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0xC, 0)))
            elif(setting['offset'] > 0x100):
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['InvalidParams']))
                checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'PEL',      True,     config.MkParamsErrLocation(0x8, 0)))
        else:
            checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
            checklist.append(mkMCTPctrlMsgCheck('f_packet',      'VPDwrite',  'modData',          '',   'Vpdmodify',True,     [setting['offset'],setting['length']]))


        # generate test pattern
        Hset = dict(length= setting['length'], range=[0x00,0xff])
        testVPDpattern = genRandomPattern(Hset)

        Hset = dict(name='vpdWrite', DOFST=setting['offset'], DLEN=setting['length'])
        Hparams = config.MkMIcmdParams(Hset)
        Hparams = Hparams + testVPDpattern
        # LOG.info('Hparams', Hparams)
        note = 'idx:'+ str(idx) + ' length:'+str(setting['length'])+' offset:'+str(setting['offset'])+' datalen:'+str(len(testVPDpattern))
        cmdAdd('vpdWrite', Hparams, 0x1D, config.ssdEPID, 0, 0, {'Enable':True, 'list':checklist, 'note':note, 'data':testVPDpattern})
        checklist = []

        checklist.append(mkMCTPctrlMsgCheck('f_mi_cmd_set',  'MI_CMDInvalidParamsError',  '', '',   'status',   True,     config.RespMsgSts['success']))
        checklist.append(mkMCTPctrlMsgCheck('f_packet',      'VPDread',  'compareMOD',       '',    'VPDcomp',  True,     [0,256]))
        Hset = dict(name='vpdRead', DOFST= 0, DLEN=256)
        Hparams = config.MkMIcmdParams(Hset)
        cmdAdd('vpdRead', Hparams, 0x1D, config.ssdEPID, 0, 0,
               {'Enable':True, 'list':checklist, 'note':'VPD read compare offset :{} length:{}'.format(setting['offset'],setting['length'])+
                 '[' + ','.join('0x{:>02X}'.format(k) for k in testVPDpattern) + ']' })

        checklist = []
        if(len(config.gVar['cmdIdle']) > 4):
            sleep(0.01)
        # sleep(0.01)
        if(config.gIOLcheck['status'] != 'pass'):
            break





def funcNotReady(params):
    LOG.info('Test code not ready')
    config.ioltestEn = 0
    threadctrl.trdCtrl('normal')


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

# ---------------------------------
#
# def iol test job poll
# ---------------------------------
def jobIOL():
    #prevSlot = 1
    replay = 0
    lastCmd = [{},{}]
    while config.threadRun:
        if config.threadIOL:
            if ((config.gVar['issueCnt'] != config.gVar['cplCnt']) or len(config.gVar['cmdIdle']) > 0) and config.gIOLcheck['status'] == 'pass':

                # 1 Send Command Request
                if len(config.gVar['cmdIdle']) > 0:
                    if (config.gVar['issueCnt'] == config.gVar['cplCnt']) : # iol test enable -> cmd waitdone
                        tag = popTag()
                        if tag >= 0:                            

                            cmd = config.gVar['cmdIdle'].pop(0)

                            if cmd['isMICmd'] == True and cmd['isMICP'] == False:
                                config.gVar['miSlotMask'] = config.gVar['miSlotMask'] & ~(1<<cmd['slot'])
                                lastCmd[cmd['slot']] = cmd

                            # cmd['time'] = time.time()
                            # LOG.info('\'time cmd\': {}'.format( time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(cmd['time']))))
                            cmd['time'] = datetime.now()
                            cmd['tag'] = tag

                            config.gVar['cmdRun'].append(cmd)
                            config.gVar['issueCnt'] = config.gVar['issueCnt'] + 1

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
                                #  IOL test
                                if((cmd['name'] == 'iolMCTPSpec' or cmd['name'] == 'iolMISpec') and len(cmd['mctp_xf_header']) == 4 and config.ioltestEn == 1):
                                    mctpHdr = cmd['mctp_xf_header']
                                    # LOG.info ('specific mctp header :')
                                    # LOG.info [hex(x) for x in mctpHdr]
                                else: # default route
                                    mctpHdr = config.mctp_header(cmd['epid'],som, eom, psn%4, 1, tag)
                                    
                                # LOG.info(mctpHdr)

                                packet = []
                                packet = packet + [lenTmp+5, (config.SA_CB<<1)+1] + mctpHdr + cmd['reqMsg'][lenIdx:lenIdx+lenTmp]
                                lenIdx = lenIdx + lenTmp
                                psn = psn + 1

                                config.gIOLcheck['issuePacket'].append({'CmdName':cmd['name'], 'timeStamp': cmd['time'],'packet':packet})
                                config.gVar['reqPacket'].append(packet)

                                LOG.info("Req: cmd-%s slot-%d tag-%d" % (cmd['name'], cmd['slot'], cmd['tag']))
                                printMsg('packet', packet, 10, config.MsgDefault)
                            # printMsg(cmd['name'] + ' reqMsg', cmd['reqMsg'], 10, config.MsgDefault)
                                # LOG.info([hex(x) for x in packet])

                            # start transmit to EP
                            config.gIOLcheck['cmdRun'].append(cmd['name'])
                            config.gIOLcheck['timeStamp'].append(cmd['time'])
                            config.gIOLcheck['issueCnt'] = config.gIOLcheck['issueCnt'] + 1
                            config.gIOLcheck['issueCmd'].append(cmd)

                            config.gVar['transmit'] = True

                # 2 Check Command Request Timeout
                for i, cmd in enumerate(config.gVar['cmdRun']):
                    delta = datetime.now()-cmd['time']
                    if  (delta.total_seconds() *1000) > config.TimeOutDefault: # 126 milliseconds
                        # LOG.info('\'time now\': {}'.format( time.strftime('%Y-%m-%d %H:%M:%S', time.localtime(time.time()))))
                        LOG.error ("%s > %d timeout" % (cmd['name'], config.TimeOutDefault))
                        iolcmdTimeout(cmd)
                        pushTag(cmd['tag'])
                        config.gVar['miSlotMask'] = config.gVar['miSlotMask'] | (1<<cmd['slot'])
                        config.gVar['cmdRun'].pop(i)
                        config.gVar['cplCnt'] = config.gVar['cplCnt'] + 1
                        break

                # 3 Receive Command Response
                if config.gVar['issueCnt'] != config.gVar['cplCnt']:
                    # LOG.info('issue : %d cpl : %d' % (config.gVar['issueCnt'], config.gVar['cplCnt']))
                    sleep(0.5)
                    result = config.smb(config.SA_MI, 0x0F, 'read', [0])
                    if result[0] >= 0:
                        # Do not print get state

                        #LOG.info ('RAW:')
                        #LOG.info ([hex(x) for x in result[1]])
                        
                        epid = result[1][3]
                        som = (result[1][5]&0x80) >> 7
                        eom = (result[1][5]&0x40) >> 6
                        psn = (result[1][5]&0x30) >> 4
                        to  = (result[1][5]%0x08) >> 3
                        tag = (result[1][5]&0x07) >> 0
                        msg = result[1][6:]
                        if(config.ioltestEn):
                            config.gIOLcheck['cplpacket'].append({'CmdName':config.gIOLcheck['cmdRun'][-1], 'timeStamp':config.gIOLcheck['timeStamp'][-1],'packet':result[1]})
                            # config.gIOLcheck['cplpacket'].append({'CmdName':config.gIOLcheck['cmdRun'][-1], 'packet':packet})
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
                                    elif( config.ioltestEn == 1 and cmd['name'] == 'replayCmd'):
                                        msgValid = True
                                    else:
                                        LOG.error ("CRC Error HOST[{0:08X}]DEV[{1:08X}]".format(crc, struct.unpack("<I", bytearray(config.respMsgTbl[tag]['msg'][-4:]))[0]))
                                        # LOG.error ([hex(x) for x in config.respMsgTbl[tag]['msg']])
                                        printMsg('recMsg', config.respMsgTbl[tag]['msg'], 5, config.MsgDefault)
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

                # 4 Check Result
                if len(config.gVar['cmdDone']) > 0:
                    cmd = config.gVar['cmdDone'].pop(0)

                    # update cmd respMsg                    
                    config.gIOLcheck['issueCmd'].pop()

                    if(len(config.gIOLcheck['issueCmd'])>20):
                        del config.gIOLcheck['issueCmd'][0]                        
                    config.gIOLcheck['issueCmd'].append(cmd)

                    # Replay
                    if (cmd['name'] == 'replay' and cmd['respMsg'][6] == True):                        
                        cmdReplay = config.cmdDefault
                        cmdReplay['name'] = 'replayCmd'
                        cmdReplay['slot'] = cmd['slot']
                        cmdReplay['tag'] =  config.gIOLcheck['lastCmd'][cmd['slot']]['tag']
                        cmdReplay['respCheck'] = config.gIOLcheck['CP_ChkList']
                        cmdReplay['time'] = datetime.now()
                        cmdReplay['reqMsg'] = cmd['reqMsg']
                        config.gIOLcheck['cmdRun'].append(cmdReplay['name'])
                        config.gIOLcheck['timeStamp'].append(cmdReplay['time'])
                        config.gIOLcheck['cmdCnt'] = config.gIOLcheck['cmdCnt']+1
                        config.gIOLcheck['issueCnt'] = config.gIOLcheck['issueCnt'] + 1
                        config.gIOLcheck['issueCmd'].append(cmdReplay)
                        config.gVar['cmdRun'].append(cmdReplay)
                        config.gVar['issueCnt'] = config.gVar['issueCnt'] + 1
                        replay = 1

                    if (cmd['isMICmd'] == True) and (cmd['isMICP'] == False):
                        config.gIOLcheck['lastCmd'][cmd['slot']] = cmd
                        config.gVar['miSlotMask'] = config.gVar['miSlotMask'] | (1<<cmd['slot'])

                    # Not print get state poll message
                    LOG.info ("Cmd:%s Tag:%d OK" % (cmd['name'], cmd['tag']))
                    if(replay == 0):
                        pushTag(cmd['tag'])
                    else:
                        replay = 0

                    # LOG.info ('Response:')
                    # LOG.info ([hex(x) for x in cmd['respMsg']])
                    # LOG.info ("")
                    printMsg('respMsg', cmd['respMsg'], 10, config.MsgDefault)
                    iolResultCheck(cmd)
            else:
                sleep(0.1)
        else:
            sleep(0.1)

# ---------------------------------
# def functionExample(params):
#     cmdAdd(name, params, sa, epid, slot, delay):
#     checklist = []

# ------------ UNH-IOL -------------
# NVMe Testing Service
# Test Plan for NVMe-MI Conformance
# Version 12.0
# Target Specification: NVMe-MI 1.0a
# Technical Document
iolListTab = [# **************************************************** GROUP1 *****************************************************************
              {'index':[1,1],   'name':'MCTP Endpoint ID - (FYI)',                                  'func': MctpEndpointID},                                \
              {'index':[1,1,1], 'name':'MCTP Endpoint ID Response-Reserved Bits - (FYI)',           'func': MctpEndpointIDRsvdBits},                        \
              {'index':[1,2],   'name':'MCTP Packet Sequence Number - (FYI)',                       'func': MctpPacketSeqNumber},                           \
              {'index':[1,3],   'name':'MCTP Tag Owner and Message Tag Bits - (FYI)',               'func': MctpTagOwnerAndMsgTagBits},                     \
              {'index':[1,4,1], 'name':'MCTP Bad Packet 1 - (FYI)',                                 'func': MCTPBadPacket1},                                \
              {'index':[1,4,2], 'name':'MCTP Bad Packet 2 - (FYI)',                                 'func': MCTPBadPacket2},                                \
              {'index':[1,4,3], 'name':'MCTP Bad Packet 3 - (FYI)',                                 'func': MCTPBadPacket3},                                \
              {'index':[1,4,4], 'name':'MCTP Bad Packet 4 - (FYI)',                                 'func': MCTPBadPacket4},                                \
              {'index':[1,4,5], 'name':'MCTP Bad Packet 5 - (FYI)',                                 'func': MCTPBadPacket5},                                \
              # **************************************************** GROUP2 *****************************************************************
              {'index':[2,1],   'name':'MCTP Control Instance ID - (FYI)',                          'func': MCTPControlInstanceID},                         \
              # **************************************************** GROUP3 *****************************************************************
              {'index':[3,1],   'name':'MCTP Command Set Endpoint ID - (FYI)',                      'func': MCTPCommandSetEndpointID},                      \
              {'index':[3,2],   'name':'MCTP Command Get MCTP Version - (FYI)',                     'func': MCTPCommandGetMCTPVersion},                     \
              {'index':[3,3],   'name':'MCTP Command Get Message Type - (FYI)',                     'func': MCTPCommandGetMessageType},                     \
              {'index':[3,4],   'name':'MCTP Command Prepare for Endpoint Discovery - (FYI)',       'func': MCTPCommandPrepareforEndpointDiscovery},        \
              {'index':[3,5],   'name':'MCTP Command Endpoint Discovery - (FYI)',                   'func': MCTPCommandEndpointDiscovery},                  \
              {'index':[3,6],   'name':'MCTP Command Get Endpoint ID - (FYI)',                      'func': MCTPCommandGetEndpointID},                      \
              # **************************************************** GROUP4 *****************************************************************
              {'index':[4,1],   'name':'NVMe-MI Invalid Opcode - (Mandatory)',                      'func': NVMeMIInvalidOpcode},                           \
              {'index':[4,2],   'name':'NVMe-MI Reserved Identifier - (Mandatory)',                 'func': NVMeMIReservedIdentifier},                      \
              {'index':[4,3],   'name':'NVMe-MI Health Status Change - (Mandatory)',                'func': NVMeMIHealthStatusChange},                      \
              {'index':[4,4],   'name':'NVMe-MI Reserved Configuration identifier - (Mandatory)',   'func': NVMeMIReservedConfigurationIdentifier},         \
              {'index':[4,5],   'name':'NVMe-MI MAXRENT Error - (Mandatory)',                       'func': NVMeMIMAXRENTError},                            \
              {'index':[4,6],   'name':'NVMe-MI Reserved Data Structure Type - (Mandatory)',        'func': NVMeMIReservedDataStructureType},               \
              {'index':[4,7],   'name':'NVMe-MI Invalid VPD Read Size - (FYI)',                     'func': NVMeMIInvalidVPDReadSize},                      \
              {'index':[4,8],   'name':'NVMe-MI Invalid VPD Write Status - (Mandatory)',            'func': NVMeMIInvalidVPDWriteStatus},                   \
              {'index':[4,9],   'name':'NVMe-MI Invalid Parameter Status - (Mandatory)',            'func': NVMeMIInvalidParameterStatus},                  \
              {'index':[4,10],  'name':'NVMe-MI Invalid Command Size - (Mandatory)',                'func': NVMeMIInvalidCommandSize},                      \
              # **************************************************** GROUP5 *****************************************************************
              {'index':[5,1],   'name':'NVMe-MI Message Type - (Mandatory)',                        'func': NVMeMIMessageType},                             \
              {'index':[5,2],   'name':'NVMe-MI Message IC - (Mandatory)',                          'func': NVMeMIMessageIC},                               \
              {'index':[5,3],   'name':'NVMe-MI CRC Check - (Mandatory)',                           'func': NVMeMICRCCheck},                                \
              {'index':[5,4],   'name':'NVMe-MI Command Slot - (Mandatory)',                        'func': NVMeMICommandSlot},                             \
              {'index':[5,5],   'name':'NVMe-MI not ready - (Mandatory)',                           'func': funcNotReady},                                  \
              {'index':[5,6],   'name':'NVMe-MI MCTP packet padding - (Mandatory)',                 'func': NVMeMIMCTPpacketPadding},                       \
              {'index':[5,7],   'name':'NVMe-MI Message Integrity Check - (Mandatory)',             'func': NVMeMIMessageIntegrityCheck},                   \
              # **************************************************** GROUP6 *****************************************************************
              {'index':[6,1],   'name':'NVMe-MI Reserved Fields - (Mandatory)',                     'func': NVMeMIReservedFields},                          \
              {'index':[6,2],   'name':'NVMe-MI Error Response Code - (Mandatory)',                 'func': NVMeMIErrorResponseCode},                       \
              # **************************************************** GROUP7 *****************************************************************
              {'index':[7,1],   'name':'NVMe-MI Response Tag - (Mandatory)',                        'func': NVMeMIResponseTag},                             \
              {'index':[7,2],   'name':'NVMe-MI Response Message - (Mandatory)',                    'func': NVMeMIResponseMessage},                         \
              {'index':[7,3],   'name':'NVMe-MI Get State Primitive Response - (FYI)',              'func': NVMeMIGetStatePrimitiveResponse},               \
              {'index':[7,4],   'name':'NVMe-MI Response Message Replay - (Mandatory)',             'func': NVMeMIResponseMessageReplay},                   \
              {'index':[7,5],   'name':'NVMe-MI Response Replay Offset(RRO) - (Mandatory)',         'func': NVMeMIResponseReplayOffsetRRO},                 \
              # **************************************************** GROUP8 *****************************************************************
              {'index':[8,1],   'name':'NVMe-MI Response Header - (Mandatory)',                     'func': NVMeMIResponseHeader},                          \
              {'index':[8,2],   'name':'NVMe-MI Configuration Set - (Mandatory)',                   'func': NVMeMIConfigurationSet},                        \
              {'index':[8,3],   'name':'NVMe-MI Config Get Response - (Mandatory)',                 'func': NVMeMIConfigGetResponse},                       \
              {'index':[8,4],   'name':'NVMe-MI Health Status Poll - (Mandatory)',                  'func': NVMeMIHealthStatusPoll},                        \
              {'index':[8,5],   'name':'NVMe-MI Controller Health Status Poll - (FYI)',             'func': NVMeMIControllerHealthStatusPoll},              \
              {'index':[8,6],   'name':'NVMe-MI Read Data Structure - (Mandatory)',                 'func': NVMeMIReadDataStructure},                       \
              {'index':[8,7],   'name':'NVMe-MI Data Length - (Mandatory)',                         'func': NVMeMIDataLength},                              \
              # **************************************************** GROUP9 *****************************************************************
              {'index':[9,1],   'name':'NVMe-MI Mandaatory Admin Command - (In Progress)',          'func': funcNotReady},                                  \
              # **************************************************** GROUP10 ****************************************************************
              {'index':[10,1],  'name':'NVMe-MI Identify Structure ME Capabilities - (In Progress)','func': funcNotReady},                                  \
              {'index':[10,2],  'name':'NVMe-MI Identify Capabilities - (In Progress)'             ,'func': funcNotReady},                                  \
              {'index':[10,3],  'name':'NVMe-MI Namespace Metadata - (In Progress)'                ,'func': funcNotReady},                                  \
              # **************************************************** GROUP11 ****************************************************************
              {'index':[11,1],  'name':'NVMe-MI VPD Default Value - (FYI)'                         ,'func': funcNotReady},                                  \
              # **************************************************** GROUP12 ****************************************************************
              {'index':[12,1],  'name':'NVMe-MI PCIe Reset - (FYI)'                                ,'func': funcNotReady},                                  \
              # **************************************************** GROUP100 (Self definition) ****************************************************************
              {'index':[100,1],  'name':'NVMe-MI Identify all case - (In Progress)'                 ,'func': NVMeMIIdentifyAllCase},                         \
              {'index':[100,2],  'name':'NVMe-MI VPD Read Write Test - (FYI)'                       ,'func': NVMeMIVpdReadWriteTest},                        \
             ]




def reportAll(dir, fileName):
    # make a list of test result

    print('\n === Make iol test report ===')
    line = []
    wfilename = ''
    # remove report file
    rptfile = open(dir + "/report.dat", "w+")
    # os.system("rm -f " + dir + "/report.dat")
    # os.system("touch " + dir + "/report.dat")


    for table in iolListTab:
        wfilename = 'LOG/' + 'Test' + '.'.join('{}'.format(k) for k in table['index'])
        # search test log start/end line
        cmd = "cat " + dir + "/" + fileName + " | grep -n \"" + table['name'] + "\""
        #print (cmd)        
        proc = subprocess.Popen([cmd], stdout=subprocess.PIPE, shell=True)        
        (out, err) = proc.communicate()
        err = err
        out = out.decode('utf-8')
        #print ("out:\n", out)

        it = re.finditer(r"\d+:\[", out)
        for match in it:
            line.append(match.group().rstrip(":["))        

        # push log to specific file
        if(len(line) == 2):            
            print ("fond:", line)
        elif(len(line) == 1):
            cmd = "cat " + dir + "/" + fileName + " | grep -n \"Test code not ready\""
            proc = subprocess.Popen([cmd], stdout=subprocess.PIPE, shell=True)
            (out, err) = proc.communicate()
            out = out.decode('utf-8')
            it = re.finditer(r"\d+:\[", out)
            for match in it:
                if(int(match.group().rstrip(":["), 10) > int(line[0], 10)):
                    line.append(match.group().rstrip(":["))
                    break
            
            print("need another: %s" % table['name'])
        else:            
            #print("Not found: %s" % table['name'])
            line = []
            continue

        if(len(line) == 2):
            cmd = "sed -n " + line[0] + "," + line[1] + "p " + dir + "/" + fileName + " > " + wfilename
            print("copy line{} ===> {}".format(line, wfilename))
            os.system(cmd)
            # report to file
            cmd = "sed -n " + line[1] + "p " + dir + "/" + fileName
            proc = subprocess.Popen([cmd], stdout=subprocess.PIPE, shell=True)
            (out, err) = proc.communicate()
            out = out.decode('utf-8')
            it = re.sub(r"\[.+\]", 'Test' + '.'.join('{}'.format(k) for k in table['index']) + " -" , out, 1)
            rptfile.write(it)
        else:
            print("Error not found")

        line = []

    rptfile.close()
    print('report to file:')
    os.system('cat ' + dir + '/' + 'report.dat')

def job_all():
    while(threadctrl.trdState('threadRun')):
        if(threadctrl.trdState('threadIOLAll')):
            for table in iolListTab:
                LOG.info("\n")
                LOG.info('[iol] Test' + '.'.join('{}'.format(k) for k in table['index']) + ' - ' + table['name'])
                gIOLcheckInit([])
                # LOG.info('start', config.gIOLcheck, config.checkDefault)
                config.gIOLcheck['name'] = table['name']
                # Stop job all flag
                if(config.ioltestAllEn == False):
                    break
                else:
                    try:
                        config.ioltestEn = True
                        config.ioltestAllEn = True
                        threadctrl.trdCtrl('iolall')
                        table.get('func')(0)
                        while(config.ioltestEn):
                            sleep(0.05)
                    except Exception as e:
                        #    LOG.info(e)
                        error_class = e.__class__.__name__
                        detail = e.args[0]
                        #cl, exc, tb = sys.exc_info()
                        tb = sys.exc_info()
                        lastCallStack = traceback.extract_tb(tb)[-1]
                        fileName = lastCallStack[0]
                        lineNum = lastCallStack[1]
                        funcName = lastCallStack[2]
                        errMsg = "File \"{}\", line {}, in {}: [{}] {}".format(fileName, lineNum, funcName, error_class, detail)
                        LOG.error(errMsg)
                sleep(0.1)
            config.threadIOLAll = False
            os.system("cat " + LogSetting().dir + "/" + LogSetting().file + "> tmpdata.log")
            reportAll(LogSetting().dir ,LogSetting().file)
        else:
            sleep(0.01)



def gIOLcheckInit(params):
    config.gIOLcheck['name']        = 'Test name'
    config.gIOLcheck['status']      = 'pass'
    config.gIOLcheck['cmdRun']      = []
    config.gIOLcheck['timeStamp']   = []
    config.gIOLcheck['cmdCnt']      = 0
    config.gIOLcheck['cplCnt']      = 0
    config.gIOLcheck['issueCnt']    = 0
    config.gIOLcheck['issueCmd']    = []
    config.gIOLcheck['issuePacket'] = []
    config.gIOLcheck['cplpacket']   = []
    config.gIOLcheck['ErrorList']   = []
    config.gIOLcheck['lastCmd'] = [{},{}]


def cmd_iol_test(params):
    if len(params) < 1 or len(params) > 3:
        LOG.info ("[iol] Use: iol_test <group> <num> [arg...]")
        return -1
    else:
        # close other thread
        if(params == [777]):
            config.ioltestAllEn = True
            threadctrl.trdCtrl('iolall')
            return 0
        elif(params == [000]):
            config.ioltestAllEn = False
            threadctrl.trdCtrl('normal')
            #bgJoball.join(5)
            sleep(1)
            reportAll(LogSetting().dir ,LogSetting().file)
            return 0
        else:
            for table in iolListTab:
                if(params == table['index']):
                    LOG.info('[iol] Test' + '.'.join('{}'.format(k) for k in table['index']) + ' - ' + table['name'])
                    gIOLcheckInit([])
                    # LOG.info('start', config.gIOLcheck, config.checkDefault)
                    config.gIOLcheck['name'] = table['name']
                    threadctrl.trdCtrl('iol')
                    LOG.info("Run:{} Normal:{} IOL:{} IOLAll:{} Send:{}"\
                        .format(config.threadRun, config.threadNormal, config.threadIOL, config.threadIOLAll, config.threadSend))

                    try:
                        config.ioltestEn = True
                        table.get('func')(params)
                    except Exception as e:
                        #    LOG.info(e)
                        error_class = e.__class__.__name__
                        detail = e.args[0]
                        #cl, exc, tb = sys.exc_info()
                        tb = sys.exc_info()
                        lastCallStack = traceback.extract_tb(tb)[-1]
                        fileName = lastCallStack[0]
                        lineNum = lastCallStack[1]
                        funcName = lastCallStack[2]
                        errMsg = "File \"{}\" \nline {}\nin {}: [{}] {}".format(fileName, lineNum, funcName, error_class, detail)
                        LOG.error(errMsg)                        
                        return -1

                    #sleep(1)                    
                    #os.system("cat " + LogSetting().dir + "/" + LogSetting().file + "> tmpdata.log")
                    #reportAll(LogSetting().dir ,LogSetting().file)
                    return 0

            LOG.info("[iol] test case not found")
            return 0
        
        return -1
