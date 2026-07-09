#!/usr/bin/python
import sys
import os
import os.path
import ctypes
import traceback
from time import sleep
import time
import re
import config
import readline
from mylog import MyLog
from fcntl import ioctl
from nvmeMiStruct import *
import array
import struct
import atexit
import rlcompleter
import itertools
from crc32c import crc32c
from binascii import hexlify


# /tools/include/uapi/linux/fs.h
# /include/upai/asm-generic/ioctl.h
# /usr/include/i386-linux-gnu/bits/ioctls.h

########################################################
# Global variables
########################################################

gDiskIOInfo = DiskIOInfo_t()
device = "/dev/nvme0n1"
gFd = 0

# busnum = 0
# devnum = 1
#
# filename = "/dev/nvme{:d}n{:d}".format(busnum, devnum)

#########################################################
# Static variables
########################################################
_IOC_NRBITS   = 8
_IOC_TYPEBITS = 8
_IOC_SIZEBITS = 14

_IOC_NRSHIFT   = 0
_IOC_TYPESHIFT = (_IOC_NRSHIFT+_IOC_NRBITS)
_IOC_SIZESHIFT = (_IOC_TYPESHIFT+_IOC_TYPEBITS)
_IOC_DIRSHIFT  = (_IOC_SIZESHIFT+_IOC_SIZEBITS)

# _IOC_NONE      = 1
_IOC_NONE      = 0
_IOC_READ      = 1
_IOC_WRITE     = 2
#########################################################
#   2 bit       14 bit            8 bit         8 bit
# |-------|------------------|-------------|-----------|
#   dir         size              type         nr(number)
#
#   dir     - direction
#   size    - Size
#   type    - device type (see /Document/ioctl-number.txt record)
#   nr      - number, unsigned char(0~255)
#########################################################
def _IOC(dir, type, nr, size):
    return ( ((dir)<<_IOC_DIRSHIFT)  | ((size)<<_IOC_SIZESHIFT) | ((type)<<_IOC_TYPESHIFT) | ((nr)<<_IOC_NRSHIFT) )

def _IO(type, nr):
    return _IOC(_IOC_NONE, type, nr, 0)

def _IOR(type, nr, size):
    return _IOC(_IOC_READ, type, nr, size)

def _IOW(type, nr, size):
    return _IOC(_IOC_WRITE, type, nr, size)

def _IOWR(type, nr, size):
    return _IOC((_IOC_READ|_IOC_WRITE), type, nr, size)

# /tools/include/uapi/linux/fs.h

BLKGETSIZE  = _IO(0x12, 96)
BLKSECTGET  = _IO(0x12, 103)
BLKSSZGET   = _IO(0x12, 104)


NVME_IOCTL_ID           = _IO(ord('N'), 0x40)
NVME_IOCTL_ADMIN_CMD    = _IOWR(ord('N'), 0x41, ctypes.sizeof(nvme_admin_cmd))
NVME_IOCTL_SUBMIT_IO    = _IOW(ord('N'), 0x42,  ctypes.sizeof(nvme_user_io))
NVME_IOCTL_IO_CMD       = _IOWR(ord('N'), 0x43, ctypes.sizeof(nvme_passthru_cmd))
NVME_IOCTL_RESET        = _IO(ord('N'), 0x44)
NVME_IOCTL_SUBSYS_RESET = _IO(ord('N'), 0x45)
NVME_IOCTL_RESCAN       = _IO(ord('N'), 0x46)


def ioctl_read_uint32(fd, req):
    buf = array.array('B', [chr(0)] * 4)
    ioctl(fd, req, buf)
    return struct.unpack('I',buf)[0]

def ioctl_read_uint64(fd, req):
    if 0:
        buf = array.array('c', [chr(0)] * 8)
        ioctl(fd, req, buf)
        return struct.unpack('I',buf)[0]

    else:

        if 0:
            buf = array.array('h', [0, 0, 0, 0, 0, 0, 0, 0])    
            names = array.array('B')
            for _ in range (0, 8):
                names.append(0)

            buf = struct.pack('iL', 8, names.buffer_info()[0])
            ioctl(fd, req, buf)

            return struct.unpack('iL', buf)[0]
        else:
            #buf = array.array('b', [0, 0, 0, 0, 0, 0, 0, 0])
            buf = array.array('b', [0]*16)
            
            if ioctl(fd, req, buf) != 0:            
                print("fail ioctl")

            return struct.unpack('iL',buf)[0]



def NVMeIdentify(fd, cns, nsid, buf):
    IdentCmd = nvme_passthru_cmd()

    # buffer = (ctypes.c_uint8 *4096)()
    IdentCmd.opcode   = NVME_ADMIN['identify']
    IdentCmd.nsid     = nsid
    IdentCmd.data_len = 4096
    IdentCmd.cdw10    = cns
    # IdentCmd.addr     = ctypes.cast(buffer, ctypes.POINTER(ctypes.c_uint8))
    IdentCmd.addr     = buf


    try:
        ret = ioctl(fd, NVME_IOCTL_ADMIN_CMD, (IdentCmd), False)
        if (ret):
            return -1
        return 0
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
        LOG.error("identify error, fd:%s cns:%d nsid:%d" % (fd, cns, nsid))

def NVMeMiReceive(fd, nsid, dw10, dw11, dw12, dw13, len, buf):
    cmd = nvme_passthru_cmd()
    # buffer = (ctypes.c_uint8 *4096)()
    cmd.opcode   = NVME_ADMIN['nvme_mi_receive']
    cmd.nsid     = nsid
    cmd.data_len = len
    cmd.cdw10    = dw10
    cmd.cdw11    = dw11
    cmd.cdw12    = dw12
    cmd.cdw13    = dw13
    # IdentCmd.addr     = ctypes.cast(buffer, ctypes.POINTER(ctypes.c_uint8))
    cmd.addr     = buf

    try:
        ret = ioctl(fd, NVME_IOCTL_ADMIN_CMD, (cmd), True)
        if(ret):
            return -1

        return cmd.result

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
        LOG.error("cmd error, fd:%s nsid:%d dw10:%08x dw11:%08x dw12:%08x dw13:%08x len:%d" % (fd, nsid, dw10, dw11, dw12, dw13, len))
        return -1

def NVMeMiSend(fd, nsid, dw10, dw11, dw12, dw13, len, buf):
    cmd = nvme_passthru_cmd()
    # buffer = (ctypes.c_uint8 *4096)()
    cmd.opcode   = NVME_ADMIN['nvme_mi_send']
    cmd.nsid     = nsid
    cmd.data_len = len
    cmd.cdw10    = dw10
    cmd.cdw11    = dw11
    cmd.cdw12    = dw12
    cmd.cdw13    = dw13
    # IdentCmd.addr     = ctypes.cast(buffer, ctypes.POINTER(ctypes.c_uint8))
    cmd.addr     = buf

    try:
        ret = ioctl(fd, NVME_IOCTL_ADMIN_CMD, (cmd), True)
        if(ret):
            return -1

        return cmd.result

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
        LOG.error("cmd error, fd:%s nsid:%d dw10:%08x dw11:%08x dw12:%08x dw13:%08x len:%d" % (fd, nsid, dw10, dw11, dw12, dw13, len))
        return -1

def CheckNvmeMiSupport(ctrlident):

    MiSupport = 1
    # gDiskIOInfo.id_ctrl.d
    # nvme_identify_ctrl
    # nvme_identify_ctrl_b

    # print ("vid", nvme_identify_ctrl_b.vid.offset, ctrlident.vid
    # print ("ssvid", nvme_identify_ctrl_b.ssvid.offset, ctrlident.ssvid
    # print ("oacs", nvme_identify_ctrl_b.oacs.offset, ctrlident.oacs

    if((ctrlident.oacs & OptionalAdminCommandSupportBit["Security S/R"])):
        print ("Device support Security S/R")

    if((ctrlident.oacs & OptionalAdminCommandSupportBit["FormatNVM"])):
        print ("Device support FormatNVM")

    if((ctrlident.oacs & OptionalAdminCommandSupportBit["Firmware C/D"])):
        print ("Device support Firmware C/D")

    if((ctrlident.oacs & OptionalAdminCommandSupportBit["NamespaceManagementCap"])):
        print ("Device support NamespaceManagementCap")

    if((ctrlident.oacs & OptionalAdminCommandSupportBit["Device Self-Test"])):
        print ("Device support Device Self-Test")

    if((ctrlident.oacs & OptionalAdminCommandSupportBit["Directives"])):
        print ("Device support Directives")

    if((ctrlident.oacs & OptionalAdminCommandSupportBit["NVMe-MI S/R"])):
        print ("Device support NVMe-MI S/R")

    if(ctrlident.oacs & OptionalAdminCommandSupportBit["VirtualizationManagementCmd"]):
        print ("Device support VirtualizationManagementCmd")

    if(ctrlident.oacs & OptionalAdminCommandSupportBit["DoorbellBufferConfigCmd"]):
        print ("Device support DoorbellBufferConfigCmd")

    if(ctrlident.oacs & OptionalAdminCommandSupportBit["GetLBA Status capability"]):
        print ("Device support GetLBA Status capability")

    if(ctrlident.oacs > (OptionalAdminCommandSupportBit["reserved"] -1)):
        print ("Device OACS Reserved Bit Error")

    return MiSupport


def GetDiskInfo(dev):
    LOG.info("Device : %s" % dev)

    # gDiskIOInfo.nsid
    # sscang(dev, "/dev/nvme%dn%d", &gDiskIOInfo.slot, &gDiskIOInfo.nsid)
    match = re.match(r'/dev/nvme(\d+)n(\d+)', dev.rstrip())
    if match:
        gDiskIOInfo.slot = int(match.group(1), 10)
        gDiskIOInfo.nsid = int(match.group(2), 10)
        # LOG.info("slot %d nsid %d" % (gDiskIOInfo.slot, gDiskIOInfo.nsid))
    else:
        LOG.error("Parse slot or nsid fail")
        return -1

    try:
        fd = os.open(dev, os.O_RDONLY)

        if (fd != -1):
            gDiskIOInfo.sz_block = ioctl_read_uint64(fd, BLKSSZGET)
            gDiskIOInfo.nr_block = ioctl_read_uint64(fd, BLKGETSIZE)
            gDiskIOInfo.max_sector = ioctl_read_uint64(fd, BLKSECTGET)

            # LOG.info("sz_block: %d" % gDiskIOInfo.sz_block)
            # LOG.info("nr_block: %d" % gDiskIOInfo.nr_block)
            # LOG.info("max_sector: %d" % gDiskIOInfo.max_sector)

            if (gDiskIOInfo.max_sector > 2048):
                gDiskIOInfo.max_sector = 2048

            # ("id_ctrl",         nvme_identify_ctrl),
            # ("id_ns",           nvme_identify_ns),
            # NVMeIdentify(fd, 1, 0, ctypes.byref(gDiskIOInfo.id_ctrl.all[0]))
            NVMeIdentify(fd, 1, 0, ctypes.cast(gDiskIOInfo.id_ctrl.all, ctypes.POINTER(ctypes.c_uint64)))
            NVMeIdentify(fd, 0, gDiskIOInfo.nsid, ctypes.cast(gDiskIOInfo.id_ns.all, ctypes.POINTER(ctypes.c_uint64)))
            # LOG.info("vid %x ssvid %x" % (gDiskIOInfo.id_ctrl.d.vid, gDiskIOInfo.id_ctrl.d.ssvid))

            os.close(fd)

            #gDiskIOInfo.nr_block /= (gDiskIOInfo.sz_block / 512)

        return fd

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

        return -1

def DumpS(s, level = 0):

    # LOG.info("Start dump %s :" %s)
    if(level == 0):
        for field in s._fields_:
            LOG.info("%10s = %r" % (field[0], getattr(s, field[0])))
    elif(level == 0xFF):
        print_ctypes_obj(s)


def print_ctypes_obj(obj, level=0):

    delta_indent="    "
    indent=delta_indent*level

    # Assess wether the object is an array, a structure or an elementary type
    if issubclass(type(obj), ctypes.Array) :
        print('{}ARRAY {}'.format(indent, obj))
        for obj2 in obj:
            print_ctypes_obj(obj2, level+1)
    elif hasattr(obj, '_fields_'):
        print('{}STRUCTURE {}'.format(indent, obj))
        for fdesc in obj._fields_:
            # Get the next field descriptor
            fname = fdesc[0]
            ftype = fdesc[1]
            if len(fdesc)==3:
                fbitlen = fdesc[2]
            else:
                fbitlen = 8*ctypes.sizeof(ftype)
            obj2 = getattr(obj, fname)
            print('{}FIELD {} (type={}, bitlen={})'.format(indent+delta_indent, fname, ftype, fbitlen))
            print_ctypes_obj(obj2, level+2)

    else:
        print('{}VALUE = {:>04X} (type={})'.format(indent, obj, type(obj)))

def GetValue(obj, name):

    #indent="    "

    if issubclass(type(obj), ctypes.Array) :
        for obj2 in obj:
            GetValue(obj2, name)

    elif hasattr(obj, '_fields_'):
        for fdesc in obj._fields_:
            # Get the next field descriptor
            fname = fdesc[0]
            #ftype = fdesc[1]
            if fname == name:
                print("Find {} vale {}".format(fname, getattr(obj, fname)))
                break
            #elif len(fdesc)==3:
            #    fbitlen = fdesc[2]
            #else:
            #    fbitlen = 8*ctypes.sizeof(ftype)
            obj2 = getattr(obj, fname)
            GetValue(obj2, name)

def GetOffset(obj, name):

    #indent="    "

    if issubclass(type(obj), ctypes.Array) :
        for obj2 in obj:
            GetOffset(obj2, name)

    elif hasattr(obj, '_fields_'):
        for fdesc in obj._fields_:
            # Get the next field descriptor
            fname = fdesc[0]
            #ftype = fdesc[1]
            if fname == name:
                print (fdesc)
                print("Find {} offset {}".format(fname, getattr(obj, fname).offset))
                break
            #elif len(fdesc)==3:
            #    fbitlen = fdesc[2]
            #else:
            #    fbitlen = 8*ctypes.sizeof(ftype)
            obj2 = getattr(obj, fname)
            GetOffset(obj2, name)

def DumpCommandRow(name, offset, cmdPacket):

    #print(type(cmdPacket))
    byte_cmdPacket = bytes(cmdPacket)    
    length = len(byte_cmdPacket)

    string = ''
    LOG.info(''.center(offset,' ') + '%s[0x%04x]=>' % (name, length))
    LOG.info(''.center(offset,' ') + '{:>9}'.format('') + ' '.join('{:>02X}'.format(k) for k in range(16)))        

    idx = 0
    row_idx = 0
    while(idx < length):
        string = string + ' ' + format(byte_cmdPacket[idx], '02X')                
        idx = idx+1
        if (idx%16 == 0) or ((idx)==length)  :        
            string = "".center(offset,' ') + "0x{:>04x} :".format(row_idx) + string
            LOG.info(string)
            string = ''
            row_idx = row_idx + 1



def DumpCommandResponseDetail(OPC, offset, CMDobj, RespObj, RespData = 0):
    OPC = [ "Read NVMe-MI Data Structure",
            "NVM Subsystem Health Status Poll",
            "Controller Health Status Poll",
            "Configuration Set",
            "Configuration Get",
            "VPD Read",
            "VPD Write"]
    SmbusFrquency = ["SMBus is not support or is disabled",
                "100 kHz",
                "400 kHz",
                "1 MHz"]
    # Command_RespMsg_s()
    # Command_RespMsg_b
    # MI_HEADER_t
    if(RespObj.d.NMH.d.ROR == 0):
        LOG.error("Parameter RespObj not a response message")
        return -1
    # Command_ReqMsg_s
    # Command_ReqMsg_b
    # MI_HEADER_t
    if(CMDobj.d.NMH.d.ROR == 1):
        LOG.error("Parameter CMDobj not a response message")
        return -1

    tab = ''.center(offset,' ')

    LOG.info(tab + " Response ".center(55, "-"))
    LOG.info(tab + "|%-8s    |%-40s|" % ("Opcode", "Command"))
    LOG.info(tab + "|%02xh         |%-40s|" % (CMDobj.d.OPC, OPC[CMDobj.d.OPC]))
    LOG.info(tab + "".center(55, "-"))

    if(CMDobj.d.OPC == 0x00):    # Read NVMe-MI Data Structure
        # ReqNVMeMiDataStruct_b
        dtyp = ['NVM Subsystem Information',
                'Port Information',
                'Controller List',
                'Controller Information',
                'Optional Command Support',
                'Management Endpoint Buffer Command Support List']

        LOG.info(tab + "".center(55, "-"))
        LOG.info(tab + "|%-8s    |%-40s|" % ("DTYP", "Definition"))
        LOG.info(tab + "|%02xh         |%-40s|" % (CMDobj.d.reqDW.mids.DTYP, dtyp[CMDobj.d.reqDW.mids.DTYP]))
        LOG.info(tab + "".center(55, "-"))

        # Make Response Data Structure
        RespDt = nvmeMi_ReadNVMeMiDataStructure_Data_t()
        
        l1 = len(RespDt.all)
        l2 = len(RespData)

        if l1<l2:
            print("ERROR: copy dest buffer not enough !!!")
            print("%d %d" % (len(RespDt.all), len(RespData)))
            return -1        

        if(RespData):
            #RespDt.all[:] = RespData[:]
            RespDt.all[: len(RespData)] = RespData[:]

        if(CMDobj.d.reqDW.mids.DTYP == 0x00):       # NVM Subsystem Information
            # NVMeManagementResponse_t
            # RespNVMeMiDataStruct_b
            LOG.info(tab + "Data Length: %d"                            % RespObj.d.NMRESP.mids.datalen)
            # RNMDS_nvm_subsystem_info_s
            LOG.info(tab + "Number of Ports(NUMP): %d"                  % RespDt.nvmSubsysInfo.nump)
            LOG.info(tab + "NVMe-MI Major Version Number(MJR): %d"      % RespDt.nvmSubsysInfo.mjr)
            LOG.info(tab + "NVMe-MI Minor Version Number(MNR): %d"      % RespDt.nvmSubsysInfo.mnr)

        elif(CMDobj.d.reqDW.mids.DTYP == 0x01):     # Port Information
            LOG.info(tab + "Data Length: %d"                            % RespObj.d.NMRESP.mids.datalen)
            # RNMDS_port_info_s
            LOG.info(tab + "Port Type: %d"                              % RespDt.portInfo.porttype)
            LOG.info(tab + "Maximum MCTP Transmission Unit Size: %d"    % RespDt.portInfo.MaxMCTPxfUnit)
            if(RespDt.portInfo.porttype == 1): # PCIe Port Type
                # portInfo_s
                # pInfo_pcieSpc_b
                PcieMaxPayloadSize_Def = [  "128 bytes",
                                            "256 bytes",
                                            "512 bytes",
                                            "1 KiB",
                                            "2 Kib",
                                            "4 Kib"]
                PcieSupportLinkSpeedVector_Def = [  "2.5 GT/s",
                                                    "5.0 GT/s",
                                                    "8.0 GT/s",
                                                    "16.0 GT/s"]
                PcieSupVec = ""
                for idx in range(4):
                    if(RespDt.portInfo.ptypeSpc.pcieSpc.PCIeSupportLinkSpeedVector & (1 << idx)):
                        PcieSupVec = PcieSupVec + " " + PcieSupportLinkSpeedVector_Def[idx]
                PcieSupVec = "[" + PcieSupVec + "]"


                LOG.info(tab + "PCIe Maximum Payload Size: %xh - %s"        % (RespDt.portInfo.ptypeSpc.pcieSpc.PCIeMaxPaloadSize, PcieMaxPayloadSize_Def[RespDt.portInfo.ptypeSpc.pcieSpc.PCIeMaxPaloadSize]))
                LOG.info(tab + "PCIe Support Link Speeds Vector: %xh - %s"  % (RespDt.portInfo.ptypeSpc.pcieSpc.PCIeSupportLinkSpeedVector, PcieSupVec))
                LOG.info(tab + "PCIe Current Link Speeds: %xh - %s"         % (RespDt.portInfo.ptypeSpc.pcieSpc.PCIeCurrentLinkSpeed, PcieSupportLinkSpeedVector_Def[RespDt.portInfo.ptypeSpc.pcieSpc.PCIeCurrentLinkSpeed-1]))
                LOG.info(tab + "PCIe Maximum Link Width: %d - PCIe x%d"     % (RespDt.portInfo.ptypeSpc.pcieSpc.PCIeMaxLinkWidth, RespDt.portInfo.ptypeSpc.pcieSpc.PCIeMaxLinkWidth))
                LOG.info(tab + "PCIe Negotiated Link Width: %d - PCIe x%d"  % (RespDt.portInfo.ptypeSpc.pcieSpc.PCIeNegotiatedLinkWidth, RespDt.portInfo.ptypeSpc.pcieSpc.PCIeNegotiatedLinkWidth))
                LOG.info(tab + "PCIe Port Number: %d"                       % RespDt.portInfo.ptypeSpc.pcieSpc.PCIePortNumber)

            if(RespDt.portInfo.porttype == 2): # SMBus Port Type
                # portInfo_s
                # pInfo_smbSpc_b
                LOG.info(tab + "Current VPD SMBus/I2C Address: 0x%02X"                  % RespDt.portInfo.ptypeSpc.smbSpc.CurrentVpdSmbusI2cAddr)
                LOG.info(tab + "Maximum VPD Access SMBus/I2C Frequency: %xh - %s"   % (RespDt.portInfo.ptypeSpc.smbSpc.MaxVpdAccessSmbusI2cFrq, SmbusFrquency[RespDt.portInfo.ptypeSpc.smbSpc.MaxVpdAccessSmbusI2cFrq]))
                LOG.info(tab + "Current Management Endpoint SMBus/I2C Address: 0x%02X"  % RespDt.portInfo.ptypeSpc.smbSpc.CurrentMepSmbusI2cAddr)
                LOG.info(tab + "Maximum Management Endpoint SMBus/I2C Address: %xh - %s"  % (RespDt.portInfo.ptypeSpc.smbSpc.MaxMepSmbusI2cFreq, SmbusFrquency[RespDt.portInfo.ptypeSpc.smbSpc.MaxMepSmbusI2cFreq]))
                LOG.info(tab + "NVMe Basic Management: %d"                          % RespDt.portInfo.ptypeSpc.smbSpc.NvmeBasicManagement)

        elif(CMDobj.d.reqDW.mids.DTYP == 0x02):     # Controller List
            # nvmeMi_ReadNVMeMiDataStructure_Data_t
            LOG.info(tab + "Data Length: %d" % RespObj.d.NMRESP.mids.datalen)
            # nvmeMi_ReadNVMeMiDataStructure_Data_t
            # RNMDS_controller_list_s
            LOG.info(tab + "Number of Identifier: %d"                   % RespDt.ctrllist.NOD)
            for i in range(RespDt.ctrllist.NOD):
                LOG.info(tab + "Identifier[%d]: %d"                     % (i, RespDt.ctrllist.ID[i]))

        elif(CMDobj.d.reqDW.mids.DTYP == 0x03):     # Controller Information
            LOG.info(tab + "Data Length: %d" % RespObj.d.NMRESP.mids.datalen)
            # nvmeMi_ReadNVMeMiDataStructure_Data_t
            # RNMDS_controller_info_s
            LOG.info(tab + "Port Identifer: %x"                  % RespDt.ctrlinfo.PORTID)
            LOG.info(tab + "PCIe Routing ID Information: %x"     % RespDt.ctrlinfo.PRII)
            LOG.info(tab + "PCIe Routing ID: %x"                 % RespDt.ctrlinfo.PRI)
            LOG.info(tab + "PCIe Vendor ID: %x"                  % RespDt.ctrlinfo.PciVid)
            LOG.info(tab + "PCIe Device ID: %x"                  % RespDt.ctrlinfo.PciDid)
            LOG.info(tab + "PCIe Subsystem Vendor ID: %x"        % RespDt.ctrlinfo.PciSubVid)
            LOG.info(tab + "PCIe Subsystem Device ID: %x"        % RespDt.ctrlinfo.PciSubDid)

        elif(CMDobj.d.reqDW.mids.DTYP == 0x04):     # Optional Command Support
            LOG.info(tab + "Data Length: %d" % RespObj.d.NMRESP.mids.datalen)
            # nvmeMi_ReadNVMeMiDataStructure_Data_t
            # RNMDS_optional_command_support_s
            LOG.info(tab + "Number of Commands: %d"                         % RespDt.optCmdSup.NUMCMD)
            for i in range(RespDt.optCmdSup.NUMCMD):
                # OptionallySupportCommandDataStructure_b
                LOG.info(tab + "Command Type - NVMe-MI Message Type: %d"    % RespDt.optCmdSup.CMD[i].CT.NMIMT)
                LOG.info(tab + "Opcode: %02xh"                              % RespDt.optCmdSup.CMD[i].Opcode)

        elif(CMDobj.d.reqDW.mids.DTYP == 0x05):     # Management Endpoint Buffer Command Support List
            LOG.info(tab + "Data Length: %d" % RespObj.d.NMRESP.mids.datalen)
            # nvmeMi_ReadNVMeMiDataStructure_Data_t
            # RNMDS_management_ep_buffer_command_support_list_s
            LOG.info(tab + "Number of Commands: %d"                         % RespDt.mepBufspl.NUMCMD)
            for i in range(RespDt.optCmdSup.NUMCMD):
                # OptionallySupportCommandDataStructure_b
                LOG.info(tab + "Command Type - NVMe-MI Message Type: %d"    % RespDt.mepBufspl.CMD[i].CT.NMIMT)
                LOG.info(tab + "Opcode: %02xh"                              % RespDt.mepBufspl.CMD[i].Opcode)


    elif(CMDobj.d.OPC == 0x01):  # NVM Subsystem Health Status Poll
        RespDt = NvmSubsystemHealthDataStructure_Data_s()
        if(RespData):
            RespDt.all[:] = RespData[:]

        # NSHDS_nvm_subsystem_status_s
        LOG.info(tab + "NVM Subsystem Status:")
        LOG.info(tab + "  Drive Functional(DF): %d"                         % RespDt.d.NSS.DF)
        LOG.info(tab + "  Reset Not Required(RNR): %d"                      % RespDt.d.NSS.RNR)
        LOG.info(tab + "  Port 0 PCIe Link Active(P0LA): %d"                % RespDt.d.NSS.P0LA)
        LOG.info(tab + "  Port 1 PCIe Link Active(P1LA): %d"                % RespDt.d.NSS.P1LA)

        LOG.info(tab + "Smart Warning(SW): %02x"                           % RespDt.d.SW)
        LOG.info(tab + "Composite Temperature(CTEMP): %d"                % RespDt.d.CTEMP)
        LOG.info(tab + "Percentage Drive Life Used(PDLU): %d"            % RespDt.d.PDLU)
        # NSHDS_composite_controller_status_s
        LOG.info(tab + "Composite Controller Status (CCS):")
        LOG.info(tab + "    Ready(RDY): %d"                                   % RespDt.d.CCS.RDY)
        LOG.info(tab + "    Controller Fatal Status(CFS): %d"                 % RespDt.d.CCS.CFS)
        LOG.info(tab + "    Shutdown Status(SHST): %d"                        % RespDt.d.CCS.SHST)
        LOG.info(tab + "    NVM Subsystem Reset Occured(NSSRO): %d"           % RespDt.d.CCS.NSSRO)
        LOG.info(tab + "    Controller Enable Change Occured(CECO): %d"       % RespDt.d.CCS.CECO)
        LOG.info(tab + "    Namespace Attribute Changed(NAC): %d"             % RespDt.d.CCS.NAC)
        LOG.info(tab + "    Firmware Activated(FA): %d"                       % RespDt.d.CCS.FA)
        LOG.info(tab + "    Controller Status Change(CSTS): %d"               % RespDt.d.CCS.CSTS)
        LOG.info(tab + "    Controller Temperature(CTEMP): %d"                % RespDt.d.CCS.CTEMP)
        LOG.info(tab + "    Percentage Used(PDLU): %d"                        % RespDt.d.CCS.PDLU)
        LOG.info(tab + "    Available Spare(SPARE): %d"                       % RespDt.d.CCS.SPARE)
        LOG.info(tab + "    Critical Warning(CWARN): %d"                      % RespDt.d.CCS.CWARN)

    elif(CMDobj.d.OPC == 0x02):  # Controller Health Status Poll
        # Command_RespMsg_s()
        # Command_RespMsg_b
        # NVMeManagementResponse_t
        # RespControllerHealthStatusPoll_b

        rent = RespObj.d.NMRESP.CHSP.RENT

        LOG.info(tab + " Response Entries(RENT): %d" % rent)
        LOG.info(tab + "Dump not ready")
        LOG.info(tab + " End ".center(55, "-"))

        for i in range(rent):
            RespDt = ControllerHealthDataStructure_Data_s()
            if(RespData):
                RespDt.all[:] = RespData[(i*ctypes.sizeof(ControllerHealthDataStructure_Data_s)):((i+1)*ctypes.sizeof(ControllerHealthDataStructure_Data_s))]

            # DumpS(RespDt, 0xFF)
            LOG.info(tab + "Controller Status(CSTS)[%d]:" % i)
            LOG.info(tab + "Controller Identifier : %d"                       % RespDt.d.CTLID)
            LOG.info(tab + " Ready(RDY): %d"                                  % RespDt.d.CSTS.RDY)
            LOG.info(tab + " Controller Fatal Status(CFS): %d"                % RespDt.d.CSTS.CFS)
            LOG.info(tab + " Shutdown Status(SHST): %d"                       % RespDt.d.CSTS.SHST)
            LOG.info(tab + " NVM Subsystem Reset Occured(NSSRO): %d"          % RespDt.d.CSTS.NSSRO)
            LOG.info(tab + " Controller Enable Change Occured(CECO): %d"      % RespDt.d.CSTS.CECO)
            LOG.info(tab + " Namespace Attribute Changed(NAC): %d"            % RespDt.d.CSTS.NAC)
            LOG.info(tab + " Firmware Activated(FA): %d"                      % RespDt.d.CSTS.FA)

            LOG.info(tab + "Composite Temperature(CTEMP): %d k"               % RespDt.d.CTEMP)
            LOG.info(tab + "Percentage Used(PDLU): %d"                        % RespDt.d.PDLU)
            LOG.info(tab + "Available Spare(SPARE): %d"                       % RespDt.d.SPARE)
            # CHDS_CriticalWarn
            LOG.info(tab + "Critical Warning(CWARN):")
            LOG.info(tab + "  Spare Threshold(ST): %d"                            % RespDt.d.CWARN.ST)
            LOG.info(tab + "  Temperature Above or Under Threshold(TAUT): %d"     % RespDt.d.CWARN.TAUT)
            LOG.info(tab + "  Reliability Degraded(RD): %d"                       % RespDt.d.CWARN.RD)
            LOG.info(tab + "  Read Only(RO): %d"                                  % RespDt.d.CWARN.RO)
            LOG.info(tab + "  Volatile Memory Backup Failed(VMBF): %d"            % RespDt.d.CWARN.VMBF)

    elif(CMDobj.d.OPC == 0x04):  # Configuration Get
        # NVMeManagementReqDW_t
        if(CMDobj.d.reqDW.cfgGet.d.configurationId == 0x01):    # SMBus/I2C Frequency
            # Command_RespMsg_b
            LOG.info(tab + " SMBus/I2C Frquency: %xh - %s" % (RespObj.d.NMRESP.cfgGet.SMBusFrequency.value, SmbusFrquency[RespObj.d.NMRESP.cfgGet.SMBusFrequency.value]))
        elif(CMDobj.d.reqDW.cfgGet.d.configurationId == 0x03):  # MCTP Transmission Unit Size
            # RespConfigurationGet_t
            LOG.info(tab + " MCTP Transmission Unit Size: %04xh" % (RespObj.d.NMRESP.cfgGet.TransmissionUnitSize.size))

    elif(CMDobj.d.OPC == 0x05): # VPD Read
        VpdHdr = VitalProductData_Header_s()
        if(RespData):
            VpdHdr.all[:] = RespData[0:ctypes.sizeof(VitalProductData_Header_s)]
        
        #LOG.info( VpdHdr.all[1])
        #byte_RespData = bytes(RespData)
        
        #print (RespData)
        #print (byte_RespData)

        #for idx in range(8):
        #    LOG.info("VpdHdr[%x]: %x, %x", idx, VpdHdr.all[idx], byte_RespData[idx])

        LOG.info(tab + "Vital Product Data Header:")
        LOG.info(tab + "  IPMI Format Version Number(IPMIVER): 0x%02x" % VpdHdr.d.IPMIVER)
        LOG.info(tab + "  Internal Use Area Starting Offset(IUAOFF) : 0x%02x" % VpdHdr.d.IUAOFF)
        LOG.info(tab + "  Chassis Info Area Starting Offset(CIAOFF) : 0x%02x" % VpdHdr.d.CIAOFF)
        LOG.info(tab + "  Board Info Area Starting Offset(BIAOFF) : 0x%02x" % VpdHdr.d.BIAOFF)
        LOG.info(tab + "  Product Info Area Starting Offset(PIAOFF) : 0x%02x" % VpdHdr.d.PIAOFF)
        LOG.info(tab + "  MultiRecord Info Area Starting Offset(MRIOFF) : 0x%02x" % VpdHdr.d.MRIOFF)
        LOG.info(tab + "  Common Header Checksum(CHCHK) : 0x%02x" % VpdHdr.d.CHCHK)

        # Internal Use Area Starting Offset(IUAOFF)
        if(VpdHdr.d.IUAOFF):
            LOG.info("Area Dump Not Ready")
        # Chassis Info Area Starting Offset(CIAOFF)
        if(VpdHdr.d.CIAOFF):
            LOG.info("Area Dump Not Ready")
        # Board Info Area Starting Offset(BIAOFF)
        if(VpdHdr.d.BIAOFF):
            LOG.info("Area Dump Not Ready")

        # Product Info Area Starting Offset(PIAOFF)
        #if(VpdHdr.d.PIAOFF):
        #    pInfoName = [ "Manufacture Name(MNAME)",
        #            "Product Name(PNAME)",
        #            "Product Part/Model Number(PPMN)",
        #            "Product Version(PVER)",
        #            "Product Serial Number(PSN)",
        #            "Asset Tag(AT)",
        #            "FRU File ID(FFI)"]
        #    pInfoHdrVer = RespData[(VpdHdr.d.PIAOFF*8)]
        #    pInfoLength = RespData[((VpdHdr.d.PIAOFF*8)+1)]
        #    pInfoBuf = RespData[(VpdHdr.d.PIAOFF*8):((VpdHdr.d.PIAOFF*8)+pInfoLength)]

        #    LOG.info("IPMI Format Version Number(IPMIVER): 0x%02x", pInfoHdrVer)
        #    LOG.info("Product Info Area Length(PALEN)    : 0x%02x", pInfoLength)
        #    LOG.info("Language Code(LCODE)               : 0x%02x", pInfoBuf[2])
        #    for idx in range(3,pInfoLength):
        #        format = "\{:>10s\} : \{:>0{}s\}".format(pInfoBuf[idx])
        #        LOG.info(format.format(pInfoBuf[idx], ))

        #    LOG.info("Area Dump Not Ready")

        # MultiRecord Info Area Starting Offset(MRIOFF)
        if(VpdHdr.d.MRIOFF):
            LOG.info("Area Dump Not Ready")



    LOG.info(tab + " End ".center(55, "-"))


def CatchInput(selection, default):
    LOG.info(selection)
    while(1):
        string = input(">[%d]: " % default) or str(default)
        params = string.lower().split()
        if len(params) == 0:
            continue
        else:
            LOG.debug(string)
            LOG.debug(params)
            for i, element in enumerate(params):
                if element.isdigit():
                    params[i] = int(element,10)
                else:
                    try:
                        params[i] = int(element, 16)
                    except ValueError:
                        pass
            # print(params[0])
            return params[0]

def MiResponse_show_status(response):
    respData = InvalidParaErr_s()

    respData.all = response

    #LOG.info("Error : %d - %s" % (respData.d.status, ResponseMessageStatusValue.keys()[ResponseMessageStatusValue.values().index(respData.d.status)]))
    LOG.info("Error : %d - %s" % (respData.d.status, list(ResponseMessageStatusValue)[respData.d.status]))

    if(respData.d.status == ResponseMessageStatusValue["Invalid Parameter"]):
        LOG.info("Byte: %d Bit: %d" % (respData.d.PEL.ErrByte, respData.d.PEL.ErrBit))


################################################################################################################
#
#   NVMe Admin MI Command Table Function
#
################################################################################################################
def AdminMi_ReadNVMeMIDataStructure(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        # IdentCmd = nvme_passthru_cmd()
        selectString =  " [ReadMIDS] Data Structure Type(dtype):\n"         + \
                        "\t00h - NVM Subsystem Information\n"   + \
                        "\t01h - Port Information\n"            + \
                        "\t02h - Controller List\n"             + \
                        "\t03h - Controller Information\n"      + \
                        "\t04h - Optional Command Support\n"    + \
                        "\t05h - Management Endpoint Buffer Command Support List"
        dtyp = CatchInput(selectString, 0)

        if(dtyp > 5 or dtyp < 0):
            return -1

        selectString =  " [ReadMIDS] Port Identifier(PORTID):"
        portid = CatchInput(selectString, 0)

        if(portid < 0 or portid > 2):
            return -1

        selectString =  " [ReadMIDS] Controller Identifier(CTRLID):"
        ctrlid = CatchInput(selectString, 0)

        if(ctrlid < 0 or ctrlid > 1):
            return -1

        # Default Header
        Micmd.d.NMH.d.MT  = 0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = 0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x00

        # ReqNVMeMiDataStruct_b
        Micmd.d.reqDW.mids.DTYP     = dtyp
        Micmd.d.reqDW.mids.PORTID   = portid
        Micmd.d.reqDW.mids.CTRLID   = ctrlid

        if config.INOUTBANDFLAG == config.INBAND:
            print("OB PCIE send")

            DumpCommandRow("Micmd", 2, Micmd)

            resplength = 32
            MiResponse = Command_RespMsg_s()
            Databuffer = (ctypes.c_uint8 *resplength)()

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiReceive(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], resplength, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))

            DumpCommandRow("MiResp", 2, MiResponse)

            # Command_RespMsg_b
            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandRow("MiRespData", 2, Databuffer)
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, Databuffer)
        else:
            print("OB SMBUS send")

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            DumpCommandRow("Micmd", 2, Micmd)
            
            crc = crc32c(0xFFFFFFFF, bytes(Micmd))

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + config.crc2ic(crc)

            mctpData = [len(Micmd_List)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + Micmd_List

            result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
            
            # receive
            rx_msg = []            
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

            DumpCommandRow("MiRxRaw", 2, rx_msg)            

            MiResponse = Command_RespMsg_s()

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4])

    else:
        LOG.warning("Not ready for input command test")

    return 0

def AdminMi_NvmSubsystemHealthStatusPoll(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        # IdentCmd = nvme_passthru_cmd()
        selectString =  " [SubsystemHSP] Clear Status(CS):"

        cs = CatchInput(selectString, 0)

        if(cs > 1 or cs < 0):
            return -1

        # Default Header
        Micmd.d.NMH.d.MT  = 0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = 0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x01

        # ReqNVMeSubsystemHealthStatusPoll_b
        Micmd.d.reqDW.NVMSubHSP.CS = cs

        if config.INOUTBANDFLAG == config.INBAND:
            print("IB PCIE send")

            DumpCommandRow("Micmd", 2, Micmd)

            resplength = 8
            MiResponse = Command_RespMsg_s()
            Databuffer = (ctypes.c_uint8 *resplength)()

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiReceive(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], resplength, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))

            DumpCommandRow("MiResp", 2, MiResponse)
            # Command_RespMsg_b
            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandRow("MiRespData", 2, Databuffer)
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, Databuffer)
        else:
            print("OB SMBUS send")

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            DumpCommandRow("Micmd", 2, Micmd)
            
            crc = crc32c(0xFFFFFFFF, bytes(Micmd))

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + config.crc2ic(crc)

            mctpData = [len(Micmd_List)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + Micmd_List

            result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
            
            # receive
            rx_msg = []            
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

            DumpCommandRow("MiRxRaw", 2, rx_msg)            

            MiResponse = Command_RespMsg_s()

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4])

    else:
        LOG.warning("Not ready for input command test")

    return 0

def AdminMi_ControllerHealthStatusPoll(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        # IdentCmd = nvme_passthru_cmd()

        if 0:
            selectString =  " [ContrllerHSP] Report All(ALL):"
            all = CatchInput(selectString, 1)
            if(all > 1 or all < 0):
                return -1

            selectString =  " [ContrllerHSP] Include SR-IOV Virtual Function(INCVF):"
            incvf = CatchInput(selectString, 0)
            if(incvf > 1 or incvf < 0):
                return -1

            selectString =  " [ContrllerHSP] Include SR-IOV Physical Function(INCPF):"
            incpf = CatchInput(selectString, 0)
            if(incpf > 1 or incpf < 0):
                return -1

            selectString =  " [ContrllerHSP] Include PCI Function(INCF):"
            incf = CatchInput(selectString, 0)
            if(incf > 1 or incf < 0):
                return -1

            selectString =  " [ContrllerHSP] Maximum Response Entries(MAXRENT):"
            maxrent = CatchInput(selectString, 254)
            if(maxrent > 255 or maxrent < 0):
                return -1

            selectString =  " [ContrllerHSP] Starting Controller ID(SCTLID):"
            sctlid = CatchInput(selectString, 0)
            if(sctlid > 3 or sctlid < 0):
                return -1

            selectString =  " [ContrllerHSP] Clear Changed Flags(CCF):"
            ccf = CatchInput(selectString, 0)
            if(ccf > 1 or ccf < 0):
                return -1

            selectString =  " [ContrllerHSP] Critical Warning(CWARN):"
            cwarn = CatchInput(selectString, 0)
            if(cwarn > 1 or cwarn < 0):
                return -1

            selectString =  " [ContrllerHSP] Available Spare(SPARE):"
            spare = CatchInput(selectString, 0)
            if(spare > 1 or spare < 0):
                return -1

            selectString =  " [ContrllerHSP] Percentage Used(PDLU):"
            pdlu = CatchInput(selectString, 0)
            if(pdlu > 1 or pdlu < 0):
                return -1

            selectString =  " [ContrllerHSP] Composite Temperature Changes(CTEMP):"
            ctemp = CatchInput(selectString, 0)
            if(ctemp > 1 or ctemp < 0):
                return -1

            selectString =  " [ContrllerHSP] Controller Status Changes(CSTS):"
            csts = CatchInput(selectString, 0)
            if(csts > 1 or csts < 0):
                return -1

        else:
            all     = 1
            incvf   = 0
            incpf   = 0
            incf    = 1
            maxrent = 1
            sctlid  = 1
            ccf     = 1
            cwarn   = 1
            spare   = 1
            pdlu    = 1
            ctemp   = 1
            csts    = 1
            
        # Default Header
        Micmd.d.NMH.d.MT  = 0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = 0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x02

        # ReqControllerHealthStatusPoll_b
        Micmd.d.reqDW.CHSP.ALL     = all
        Micmd.d.reqDW.CHSP.INCVF   = incvf
        Micmd.d.reqDW.CHSP.INCPF   = incpf
        Micmd.d.reqDW.CHSP.INCF    = incf
        Micmd.d.reqDW.CHSP.MAXRENT = maxrent
        Micmd.d.reqDW.CHSP.SCTLID  = sctlid

        Micmd.d.reqDW.CHSP.CCF     = ccf
        Micmd.d.reqDW.CHSP.CWARN   = cwarn
        Micmd.d.reqDW.CHSP.SPARE   = spare
        Micmd.d.reqDW.CHSP.PDLU    = pdlu
        Micmd.d.reqDW.CHSP.CTEMP   = ctemp
        Micmd.d.reqDW.CHSP.CSTS    = csts

        if config.INOUTBANDFLAG == config.INBAND:        
            LOG.info("IB PCIE send")

            DumpCommandRow("Micmd", 2, Micmd)

            resplength = 16
            MiResponse = Command_RespMsg_s()
            Databuffer = (ctypes.c_uint8 *resplength)()

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiReceive(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], resplength, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))

            DumpCommandRow("MiResp", 2, MiResponse)

            # Command_RespMsg_b
            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandRow("MiRespData", 2, Databuffer)
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, Databuffer)

        else:
            print("OB SMBUS send")

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            DumpCommandRow("Micmd", 2, Micmd)
            
            crc = crc32c(0xFFFFFFFF, bytes(Micmd))

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + config.crc2ic(crc)

            mctpData = [len(Micmd_List)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + Micmd_List

            result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
            
            # receive
            rx_msg = []            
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

            DumpCommandRow("MiRxRaw", 2, rx_msg)

            MiResponse = Command_RespMsg_s()            

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:                
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4])                

    else:
        LOG.warning("Not ready for input command test")

    return 0

def AdminMi_ConfigurationSet(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        # IdentCmd = nvme_passthru_cmd()
        selectString =  " [ConfigurationSet] Configuration Identifier:\n" +\
                        "\t00h - Reserved\n"   + \
                        "\t01h - SMBus/I2C Frequency\n"            + \
                        "\t02h - Health Status Change\n"             + \
                        "\t03h - MCTP Transmission Unit Size\n"      + \
                        "\t04h to BFh - Reserved\n"    + \
                        "\tC0h to FFh - Vendor Specific"
        cid = CatchInput(selectString, 1)

        if(cid > 0xFF or cid < 0):
            return -1

        if(cid == config.NMI_ConfigGetID['SMBusI2CFrequency']):
            selectString =  " [ConfigurationSet] Port Identifier:"
            portid = CatchInput(selectString, 2)
            #if(portid != 2):
            #    return -1

            selectString =  " [ConfigurationSet] SMBus/I2C Frequency:"
            smbfreq = CatchInput(selectString, 1)
            #if(smbfreq > 3 or smbfreq < 1):
            #    return -1

        elif(cid == config.NMI_ConfigGetID['HealthStatusChange']):

            #selectString =  " [ConfigurationSet] Critical Warning(CWARN):"
            #cwarn = CatchInput(selectString, 0)
            #if(cwarn > 1 or cwarn < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Available Spare(SPARE):"
            #spare = CatchInput(selectString, 0)
            #if(spare > 1 or spare < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Percentage Used(PDLU):"
            #pdlu = CatchInput(selectString, 0)
            #if(pdlu > 1 or pdlu < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Composite Temperature(CTEMP):"
            #ctemp = CatchInput(selectString, 0)
            #if(ctemp > 1 or ctemp < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Controller Status Change(CSCHNG):"
            #cschng = CatchInput(selectString, 0)
            #if(cschng > 1 or cschng < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Firmware Activated(FA):"
            #fa = CatchInput(selectString, 0)
            #if(fa > 1 or fa < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Namespace Attribute(NA):"
            #nac = CatchInput(selectString, 0)
            #if(nac > 1 or nac < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Controller Enable Change Occurred(CECO):"
            #ceco = CatchInput(selectString, 0)
            #if(ceco > 1 or ceco < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] NVM Subsystem Reset Occurred(NSSRO):"
            #nssro = CatchInput(selectString, 0)
            #if(nssro > 1 or nssro < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Shutdown Status(SHST):"
            #shst = CatchInput(selectString, 0)
            #if(shst > 1 or shst < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Controller Fatal Status(CFS):"
            #cfs = CatchInput(selectString, 0)
            #if(cfs > 1 or cfs < 0):
            #    return -1
#
            #selectString =  " [ConfigurationSet] Ready(RDY):"
            #rdy = CatchInput(selectString, 0)
            #if(rdy > 1 or rdy < 0):
            #    return -1

            cwarn   = 1
            spare   = 1
            shst    = 1
            ctemp   = 1
            cschng  = 1
            fa      = 1
            nac     = 1
            ceco    = 1
            nssro   = 1
            shst    = 1
            cfs     = 1
            rdy     = 1


        elif(cid == config.NMI_ConfigGetID['MCTPTransmissionUnitSize']):
            selectString =  " [ConfigurationSet] Port Identifier:"
            portid = CatchInput(selectString, 2)
            if(portid != 2):
                return -1

            selectString =  " [ConfigurationSet] MCTP Transmission Unit Size:"
            unitsize = CatchInput(selectString, 2)
            if(unitsize > 256 or unitsize < 0):
                return -1


        # Default Header
        Micmd.d.NMH.d.MT  = 0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = 0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x03

        # NVMeManagementReqDW_t
        if(cid == config.NMI_ConfigGetID['SMBusI2CFrequency']):
            # ReqConfigurationSet_t
            # ConfigSet_SMBusFreq_b
            Micmd.d.reqDW.cfgSet.SMBusFrequency.configurationId = cid
            Micmd.d.reqDW.cfgSet.SMBusFrequency.frequency       = smbfreq
            Micmd.d.reqDW.cfgSet.SMBusFrequency.portId          = portid
        elif(cid == config.NMI_ConfigGetID['HealthStatusChange']):
            # ReqConfigurationSet_t
            # ConfigSet_HealthStatusChange_b
            # HealthStautsChange_b
            Micmd.d.reqDW.cfgSet.HealthStatusChange.configurationId     = cid
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.CWARN       = cwarn
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.SPARE       = spare
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.PDLU        = shst
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.CTEMP       = ctemp
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.CSCHNG      = cschng
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.FA          = fa
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.NAC         = nac
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.CECO        = ceco
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.NSSRO       = nssro
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.SHST        = shst
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.CFS         = cfs
            Micmd.d.reqDW.cfgSet.HealthStatusChange.MIHSC_s.RDY         = rdy
        elif(cid == config.NMI_ConfigGetID['MCTPTransmissionUnitSize']):
            # ReqConfigurationSet_t
            # ConfigSet_TransmissionUnitSize_b
            Micmd.d.reqDW.cfgSet.TransmissionUnitSize.configurationId = cid
            Micmd.d.reqDW.cfgSet.TransmissionUnitSize.size            = unitsize
            Micmd.d.reqDW.cfgSet.TransmissionUnitSize.portId          = portid

        if config.INOUTBANDFLAG == config.INBAND:        
            LOG.info("IB PCIE send")            

            DumpCommandRow("Micmd", 2, Micmd)
            reqDataLen = 0
            MiResponse = Command_RespMsg_s()
            Databuffer = (ctypes.c_uint8 *reqDataLen)()

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiSend(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], reqDataLen, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))
            DumpCommandRow("MiResp", 2, MiResponse)

            # Command_RespMsg_b
            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse)                
        else:
            print("OB SMBUS send")

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            DumpCommandRow("Micmd", 2, Micmd)
            
            crc = crc32c(0xFFFFFFFF, bytes(Micmd))

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + config.crc2ic(crc)

            mctpData = [len(Micmd_List)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + Micmd_List

            result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
            
            # receive
            rx_msg = []            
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

            DumpCommandRow("MiRxRaw", 2, rx_msg)            

            MiResponse = Command_RespMsg_s()

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:                
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4])   

    else:
        LOG.warning("Not ready for input command test")

    return 0

def AdminMi_ConfigurationGet(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        # IdentCmd = nvme_passthru_cmd()
        selectString =  " [ConfigurationGet] Configuration Identifier:\n" +\
                        "\t00h - Reserved\n"   + \
                        "\t01h - SMBus/I2C Frequency\n"            + \
                        "\t02h - Health Status Change\n"             + \
                        "\t03h - MCTP Transmission Unit Size\n"      + \
                        "\t04h to BFh - Reserved\n"    + \
                        "\tC0h to FFh - Vendor Specific"
        cid = CatchInput(selectString, 1)

        if(cid > 0xFF or cid < 0):
            return -1

        if(cid == config.NMI_ConfigGetID['SMBusI2CFrequency']):
            selectString =  " [ConfigurationGet] Port Identifier:"
            portid = CatchInput(selectString, 2)

        elif(cid == config.NMI_ConfigGetID['HealthStatusChange']):
            #LOG.error("A Requester should not use Configuration Get for this Configuration Identifier")
            #return -1
            LOG.info("HealthStatusChange")

        elif(cid == config.NMI_ConfigGetID['MCTPTransmissionUnitSize']):
            selectString =  " [ConfigurationGet] Port Identifier:"
            portid = CatchInput(selectString, 2)

        # Default Header
        Micmd.d.NMH.d.MT  = config.MT_MI      #0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = config.NMIMT_MI #0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x04

        # NVMeManagementReqDW_t
        if(cid == config.NMI_ConfigGetID['SMBusI2CFrequency']):
            # ReqConfigurationGet_t
            # ConfigGet_SMBusFreq_b
            Micmd.d.reqDW.cfgGet.SMBusFrequency.configurationId = cid
            Micmd.d.reqDW.cfgGet.SMBusFrequency.portId          = portid
        elif(cid == config.NMI_ConfigGetID['MCTPTransmissionUnitSize']):
            # ReqConfigurationGet_t
            # ConfigGet_TransmissionUnitSize_b
            Micmd.d.reqDW.cfgGet.TransmissionUnitSize.configurationId = cid
            Micmd.d.reqDW.cfgGet.TransmissionUnitSize.portId          = portid
        else:
            # ReqConfigurationGet_t
            # ConfigGet_b
            Micmd.d.reqDW.cfgGet.d.configurationId = cid
            Micmd.d.reqDW.cfgGet.d.CIS0 = 0x0
            Micmd.d.reqDW.cfgGet.d.CIS1 = 0x0                    

        #print(config.INOUTBANDFLAG)

        if config.INOUTBANDFLAG == config.INBAND:
            LOG.info("IB PCIE send")

            DumpCommandRow("Micmd", 2, Micmd)

            resplength = 0
            MiResponse = Command_RespMsg_s()
            Databuffer = (ctypes.c_uint8 *resplength)()

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiReceive(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], resplength, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))

            DumpCommandRow("MiResp", 2, MiResponse)

            # Command_RespMsg_b
            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse)
        else:
            print("OB SMBUS send")

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            DumpCommandRow("Micmd", 2, Micmd)
            
            crc = crc32c(0xFFFFFFFF, bytes(Micmd))

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + config.crc2ic(crc)

            mctpData = [len(Micmd_List)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + Micmd_List

            result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
            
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
                #print("%d" % rx_tried)
                if rx_tried == 5:
                    #break
                    return 0

            DumpCommandRow("MiRxRaw", 2, rx_msg)            

            MiResponse = Command_RespMsg_s()

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:                
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4])
    else:
        LOG.warning("Not ready for input command test")

    return 0


def AdminMi_VpdRead(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        # IdentCmd = nvme_passthru_cmd()
        selectString =  " [VpdRead] Data Offset(DOFST):"
        dofst = CatchInput(selectString, 0)

        if(dofst > 0x100 or dofst < 0):
            return -1

        selectString =  " [VpdRead] Data Length(DLEN):"
        dlen = CatchInput(selectString, 256)

        if(dlen > 0x100 or dlen < 0):
            return -1

        if((dofst + dlen) > 0x100):
            LOG.error("Data out of Range: 0x%x" % (dofst + dlen))
            return -1

        # Default Header
        Micmd.d.NMH.d.MT  = 0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = 0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x05

        # NVMeManagementReqDW_t
        # ReqVpdRead_b
        Micmd.d.reqDW.vpdRead.DOFST = dofst
        Micmd.d.reqDW.vpdRead.DLEN  = dlen

        if config.INOUTBANDFLAG == config.INBAND:
            print("IB PCIE send")

            DumpCommandRow("Micmd", 2, Micmd)

            replength = dlen
            MiResponse = Command_RespMsg_s()
            Databuffer = (ctypes.c_uint8 *replength)()

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiReceive(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], replength, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))

            DumpCommandRow("MiResp", 2, MiResponse)

            # Command_RespMsg_b
            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:
                DumpCommandRow("MiRespData", 2, Databuffer)
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, Databuffer)
        else:
            print("OB SMBUS send")

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            DumpCommandRow("Micmd", 2, Micmd)
            
            crc = crc32c(0xFFFFFFFF, bytes(Micmd))

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + config.crc2ic(crc)

            mctpData = [len(Micmd_List)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + Micmd_List

            result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
            
            # receive
            rx_msg = []            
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

            DumpCommandRow("MiRxRaw", 2, rx_msg)            

            MiResponse = Command_RespMsg_s()

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:                
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4])            

    else:
        LOG.warning("Not ready for input command test")

    return 0


def AdminMi_VpdWrite(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        # IdentCmd = nvme_passthru_cmd()
        selectString =  " [VpdWrite] Data Offset(DOFST):"
        dofst = CatchInput(selectString, 0)

        if(dofst > 0x100 or dofst < 0):
            return -1

        selectString =  " [VpdWrite] Data Length(DLEN):"
        dlen = CatchInput(selectString, 256)

        if(dlen > 0x100 or dlen < 0):
            return -1

        if((dofst + dlen) > 0x100):
            LOG.error("Data out of Range: 0x%x" % (dofst + dlen))
            return -1

        selectString =  " [VpdWrite] Select Write Pattern:\n"   + \
                        "\t0 - Select Binary file\n"            + \
                        "\t1 - 0x012345678...255\n"             + \
                        "\t2 - 0xABCDEF\n"                      + \
                        "\t3 - 0x004B435546\n"                  + \
                        "\t4 - 0x00"

        pattern = CatchInput(selectString, 0)

        if(pattern > 4 or pattern < 0):
            LOG.error("Unknown pattern\n")
            return -1

        # Make buffer to fill pattern
        reqlength  = dlen
        MiResponse = Command_RespMsg_s()
        Databuffer = (ctypes.c_uint8 *reqlength)()

        # Read from Binary file
        if(pattern == 0):
            file_t = input("> ")

            if os.path.isfile(file_t):
                try:
                    f_handle = open(file_t, 'rb')
                    f_handle.readinto(Databuffer)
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
                    return -1
            else:
                LOG.error("Unknown file name: %s" % file_t)
        # 0x012345678...255
        elif(pattern == 1):
            for i in range(reqlength):
                Databuffer[i] = i
        # 0xABCDEF
        elif(pattern == 2):
            a = [0xAB, 0xCD, 0xEF]
            for i in range(reqlength):
                Databuffer[i] = a[i%3]
        # 0x004B435546
        elif(pattern == 3):
            # Databuffer[:] = itertools.repeat(0x004B435546, reqlength)
            a = [0x4B, 0x43, 0x55, 0x46]
            for i in range(reqlength):
                Databuffer[i] = a[i%3]        # 0x00
        elif(pattern == 4):
            Databuffer[:] = bytearray(reqlength)

        # Default Header
        Micmd.d.NMH.d.MT  = 0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = 0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x06

        # NVMeManagementReqDW_t
        # ReqVpdWrite_b
        Micmd.d.reqDW.vpdWrite.DOFST = dofst
        Micmd.d.reqDW.vpdWrite.DLEN  = dlen

        if config.INOUTBANDFLAG == config.INBAND:
            print("IB PCIE send")

            DumpCommandRow("VpdData", 2, Databuffer)

            DumpCommandRow("Micmd", 2, Micmd)

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiSend(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], reqlength, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))

            DumpCommandRow("MiResp", 2, MiResponse)

            # Command_RespMsg_b
            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
        else:
            print("OB SMBUS send")            

            DumpCommandRow("VpdData", 2, Databuffer)

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            
            DumpCommandRow("Micmd", 2, Micmd)

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + [x for x in bytes(Databuffer)]

            #DumpCommandRow("Micmd", 2, Micmd_List)
            
            crc = crc32c(0xFFFFFFFF, Micmd_List)
            Micmd_List = Micmd_List + config.crc2ic(crc)

            MicmdListLen = len(Micmd_List)
            #print("MiCmdListLen: %d" % MicmdListLen)  #24

            #DumpCommandRow("Micmd", 2, Micmd_List)
            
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

                        mctpData = [0x1D, (config.SA_CB<<1)+1] + config.mctp_header(0,som,eom,seq,1,0) + Micmd_List[txIdx:txIdx+24]
                        result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)                    

                        som = 0
                        seq = seq + 1
                        txIdx = txIdx + config.packetSizeMax

                        if seq == 4:
                            seq = 0
                    else:
                        eom = 1
                        mctpData = [len(Micmd_List)+5-txIdx, (config.SA_CB<<1)+1] + config.mctp_header(0,som,eom,seq,1,0) + Micmd_List[txIdx:]
                        result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
                        break            

            # receive
            rx_msg = []            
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

            DumpCommandRow("MiRxRaw", 2, rx_msg)            

            MiResponse = Command_RespMsg_s()

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:                
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4])               

    else:
        LOG.warning("Not ready for input command test")

    return 0

def AdminMi_Reset(RequestMessage = 0):
    if(RequestMessage == 0):
        Micmd = Command_ReqMsg_s()

        selectString =  " [Reset] Reset Type:\n"   + \
                        "\t0 - Reset NVM Subsystem"

        resettype = CatchInput(selectString, 0)

        if(resettype != 0):
            LOG.error("Unknown reset type\n")
            return -1

        # Default Header
        Micmd.d.NMH.d.MT  = 0x04
        Micmd.d.NMH.d.IC  = 0
        Micmd.d.NMH.d.CSI = 0
        Micmd.d.NMH.d.NMIMT = 0x01
        Micmd.d.NMH.d.ROR = 0
        Micmd.d.NMH.d.MEB = 0

        # Command_ReqMsg_b
        Micmd.d.OPC = 0x07

        # NVMeManagementReqDW_t
        # ReqReset_b
        Micmd.d.reqDW.reset.resetType = resettype

        if config.INOUTBANDFLAG == config.INBAND:
            print("IB PCIE send")

            resplength = 0
            MiResponse = Command_RespMsg_s()
            Databuffer = (ctypes.c_uint8 *resplength)()

            DumpCommandRow("Micmd", 2, Micmd)

            # send command
            MiResponse.dw[0] = Micmd.dw[0]
            MiResponse.d.NMH.d.ROR = 1
            MiResponse.dw[1] = NVMeMiSend(gFd, 0, Micmd.dw[0], Micmd.dw[1], Micmd.dw[2], Micmd.dw[3], resplength, ctypes.cast(Databuffer, ctypes.POINTER(ctypes.c_uint64)))

            # DumpCommandRow("MiResp", 2, buffer(MiResponse))

            # Command_RespMsg_b
            # if(MiResponse.d.status):
            #     MiResponse_show_status(MiResponse.dw[1])
        else:

            print("OB SMBUS send")

            Micmd.d.NMH.d.IC  = 1   # outband must set IC, except MI-control cmd
            DumpCommandRow("Micmd", 2, Micmd)
            
            crc = crc32c(0xFFFFFFFF, bytes(Micmd))

            Micmd_List = [x for x in bytes(Micmd)]
            Micmd_List = Micmd_List + config.crc2ic(crc)

            mctpData = [len(Micmd_List)+5, (config.SA_CB<<1)+1] + config.mctp_header(0,1,1,0,1,0) + Micmd_List

            result = config.smb(config.SA_MI, 0x0F, 'write', mctpData)
            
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
                #print("%d" % rx_tried)
                if rx_tried == 5:
                    #break
                    return 0

            DumpCommandRow("MiRxRaw", 2, rx_msg)            

            MiResponse = Command_RespMsg_s()

            # Don't how to do from list to object typecast
            MiResponse.dw[0] = int(rx_msg[3 ])<<24 | int(rx_msg[2 ]<<16) | int(rx_msg[1 ] <<8) | int(rx_msg[0 ])
            MiResponse.dw[1] = int(rx_msg[7 ])<<24 | int(rx_msg[6 ]<<16) | int(rx_msg[5 ] <<8) | int(rx_msg[4 ])

            if(MiResponse.d.status):
                MiResponse_show_status(MiResponse.dw[1])
            else:                
                DumpCommandResponseDetail(Micmd.d.OPC, 2, Micmd, MiResponse, rx_msg[8:-4]) 

    else:
        LOG.warning("Not ready for input command test")

    return 0

def AdminMi_InOutband(RequestMessage = 0):
    if(RequestMessage == 0):
        cid = CatchInput("0 - Outband\n1 - Inband", 1)

        if cid == config.INBAND:        
            config.INOUTBANDFLAG = config.INBAND
        elif cid == config.OUTBAND:
            config.INOUTBANDFLAG = config.OUTBAND
        else:
            LOG.warning("must be 0 or 1 setting")    
        
        print(config.INOUTBANDFLAG)
    else:
        LOG.warning("Not ready for input command test")

    return 0

################################################################################################################
#
#   NVMe Admin MI Command Table
#
################################################################################################################
AdminMiCmdListTable = [ {'Name':'Read NVMe-MI Data Structure',      'Func':AdminMi_ReadNVMeMIDataStructure,},
                        {'Name':'NVM Subsystem Health Status Poll', 'Func':AdminMi_NvmSubsystemHealthStatusPoll},
                        {'Name':'Controller Health Status Poll',    'Func':AdminMi_ControllerHealthStatusPoll},
                        {'Name':'Configuration Set',                'Func':AdminMi_ConfigurationSet},
                        {'Name':'Configuration Get',                'Func':AdminMi_ConfigurationGet},
                        {'Name':'Vpd Read',                         'Func':AdminMi_VpdRead},
                        {'Name':'Vpd Write',                        'Func':AdminMi_VpdWrite},
                        {'Name':'Reset',                            'Func':AdminMi_Reset},
                        {'Name':'Outband/Inband',                   'Func':AdminMi_InOutband},

]

################################################################################################################
#
#   Dump Function
#
################################################################################################################

def DumpSupportCmd():
    print("Sel:")
    for i, item in enumerate(AdminMiCmdListTable):
        print (i, item['Name'])

def DumpStructSize():
    print("Command_ReqMsg_s", ctypes.sizeof(Command_ReqMsg_s))
    print("Command_ReqMsg_b", ctypes.sizeof(Command_ReqMsg_b))
    print("MI_HEADER_t", ctypes.sizeof(MI_HEADER_t))
    print("NVMeManagementReqDW_t", ctypes.sizeof(NVMeManagementReqDW_t))

    print("")
    print("ReqNVMeMiDataStruct_b", ctypes.sizeof(ReqNVMeMiDataStruct_b))
    print("ReqNVMeSubsystemHealthStatusPoll_b", ctypes.sizeof(ReqNVMeSubsystemHealthStatusPoll_b))
    print("ReqControllerHealthStatusPoll_b", ctypes.sizeof(ReqControllerHealthStatusPoll_b))

    print("")
    print("ReqConfigurationSet_t", ctypes.sizeof(ReqConfigurationSet_t))
    print(" ConfigSet_b", ctypes.sizeof(ConfigSet_b))
    print(" ConfigSet_SMBusFreq_b", ctypes.sizeof(ConfigSet_SMBusFreq_b))
    print(" ConfigSet_HealthStatusChange_b", ctypes.sizeof(ConfigSet_HealthStatusChange_b))
    print(" ConfigSet_TransmissionUnitSize_b", ctypes.sizeof(ConfigSet_TransmissionUnitSize_b))

    print("")
    print("ReqConfigurationGet_t", ctypes.sizeof(ReqConfigurationGet_t))
    print(" ConfigGet_b", ctypes.sizeof(ConfigGet_b))
    print(" ConfigGet_SMBusFreq_b", ctypes.sizeof(ConfigGet_SMBusFreq_b))
    print(" ConfigGet_TransmissionUnitSize_b", ctypes.sizeof(ConfigGet_TransmissionUnitSize_b))

    print("")
    print("ReqVpdRead_b", ctypes.sizeof(ReqVpdRead_b))
    print("ReqVpdWrite_b", ctypes.sizeof(ReqVpdWrite_b))
    print("ReqReset_b", ctypes.sizeof(ReqReset_b))

#####################################################################################
#
#   Main
#
#####################################################################################
LOG=MyLog('AdminMi')

if __name__ == "__main__":

    if 0:
        if os.path.exists(config.historyPath):
            readline.read_history_file(config.historyPath)
        atexit.register(config.save_history)

        if (GetDiskInfo(device) == -1):
            print("Device : %s not found!\n" % device)
            exit()
            # DumpS(gDiskIOInfo.id_ctrl.d, 0xFF)
            # nvme_identify_ctrl_b
            #if gDiskIOInfo.id_ctrl.d.vid == GetValue(gDiskIOInfo.id_ctrl.d, 'vid'):
            #    print("Get value correct vid[%x]", gDiskIOInfo.id_ctrl.d.vid)
            # GetOffset(nvme_identify_ctrl_b, 'vid')
            # GetValue(gDiskIOInfo.id_ctrl.d, 'rab')
            # GetOffset(nvme_identify_ctrl_b, 'rab')
            # GetValue(gDiskIOInfo.id_ctrl.d, 'exit_lat')
            # GetOffset(nvme_identify_ctrl_b, 'psd')
            # GetOffset(nvme_id_power_state_b, 'exit_lat')
            #
            # print nvme_identify_ctrl_b.psd.offset , nvme_id_power_state_b.exit_lat.offset
            # print nvme_identify_ctrl_b.psd.size , nvme_id_power_state_b.exit_lat.size
        if (CheckNvmeMiSupport(gDiskIOInfo.id_ctrl.d) == 0):
            print("Device : %s not support MI\n" % device)
            exit()

            # DumpStructSize()

        gFd = os.open(device, os.O_SYNC | os.O_RDWR)
            # gFd = open(device, "wb")

        if(gFd == -1):
            LOG.error("Can not open : %s" % device)
            exit()
            
        DumpSupportCmd()

    while(1):
        string = input("Cmd> ")
        params = string.lower().split()
        if len(params) == 0:
            DumpSupportCmd()
            continue

        if params[0] == 'q' or params[0] == 'Q' or params[0] == 'exit':
            os.close(gFd)
            # close(gFd);
            config.save_history()
            break
        else:
            for i, element in enumerate(params):
                if element.isdigit():
                    params[i] = int(element,10)
                else:
                    try:
                        params[i] = int(element, 16)
                    except ValueError:
                        pass

            if(params[0] >= len(AdminMiCmdListTable)):
                LOG.warning("Over max index 0 ~ %d" % (len(AdminMiCmdListTable)-1))
                continue

            if AdminMiCmdListTable[params[0]].get('Func')() < 0:
                LOG.warning("NG")
            else:
                LOG.info("Pass")
