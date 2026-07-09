import os, sys, binascii
import fnmatch
import platform
import re
import shutil
import multiprocessing
import datetime
import subprocess
import signal
import webbrowser
import struct
import time
# import secrets
import filecmp

from operator import itemgetter
from struct import *
sys.path.append('Build')
#sys.path.append('Build/SecureBoot')

#import SignFunc as Signing
#-----------------------------------------------------------------------------
#  Build Firmware
#-----------------------------------------------------------------------------
#  > python build.py option
#
#    OPTION: please refer to Usage()
#
#-----------------------------------------------------------------------------
class BuildFirmwareClass():
    def __init__(self, parent = None):
        self.model_label      = ""
        self.bin_prefix       = ""
        self.bin_postfix      = ""
        self.ssdBinSize       =   96
        self.maxBootCodeSize  =   90 * 1024
        self.maxMainCodeSize  = 1024 * 1024
        self.bootCodeSize     = 0x20000
        self.mainCodeSize     = self.maxMainCodeSize
        self.mainCodeTagSize  = 32
        self.opRomCodeSize    = 64 * 1024
        self.mainHeadSize     = 4  * 1024
        self.ManagerSize      = 4  * 1024
        self.bootCodeOffset   = 0
        self.mainCodeOffset   = self.bootCodeOffset  + self.bootCodeSize
        self.opRomCodeOffset  = self.mainCodeOffset  + self.mainCodeSize
        self.HeadOffset       = self.opRomCodeOffset + self.opRomCodeSize
        self.ManagerOffset    = 0
        self.UartCpuId        = '0'
        self.revision         = '000000'
        self.hidden_option    = None
        self.compileAll       = False
        self.releaseCompile   = False
        self.loaderVerCHK     = False
        self.binDirList       = []
        self.binFileList      = []
        self.FW_ReleaseVer    = ''
        self.FW_InternalVer   = ''

        self.securityVersion  = '0'
        self.LoadfwReferPY    = False
        self.otfVersion       = '0'
        self.znsVersion       = '0'

        self.selectGen        = None
        self.selectModel      = None
        self.dwpd             = 0
        self.modelType        = 0
        self.defaultOption    = "NO" # NO / EN
        self.defaultValue     = {'generation':2, 'model':4, 'dat':0, 'NameRule': "0", 'Board_Type' : 0, 'OP_RATIO' : 0, 'dwpd' : 0, 'Model_Type' : 0, 'TCG_Type' : 0}
        self.Major_XD8g       = '4'
        #self.model_hash_EVB  =  [
        #                            {'Target':'Ramdrive' , 'Check':True , 'Customer':'Standard' , 'DrvCapacity':'4TB' , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'LPDDR4' , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Flash_Vendor':'TSB' , 'Nand':'TSB_BICS5_CTLC_512G' ,  'PLP':'NONE', 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'1RZA', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D'},
        #                            {'Target':'E2e_SEMI' , 'Check':True , 'Customer':'Standard' , 'DrvCapacity':'4TB' , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'LPDDR4' , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Flash_Vendor':'TSB' , 'Nand':'TSB_BICS5_CTLC_512G' ,  'PLP':'NONE', 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'1RZA', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D'},
        #                            {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'DrvCapacity':'4TB' , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'LPDDR4' , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Flash_Vendor':'TSB' , 'Nand':'TSB_BICS5_CTLC_512G' ,  'PLP':'NONE', 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'1RZA', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D'}
        #                        ]

        self.model_hash_VAIL  = [
                                    [
                                       [{'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS1'     , 'DrvCapacity':'4TB_8TB'  , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQZ', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W3840P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQP', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W7680P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD1'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQS', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W15360P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQS', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W15360P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQZ', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W3840P'}],

                                       [{'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQ2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'2W3200P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQ2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'2W6400P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQ2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'2W12800P'}]
                                    ],
                                    [
                                       [{'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS1'     , 'DrvCapacity':'4TB_8TB'  , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGZ', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW3840P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGP', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW7680P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD1'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGS', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW15360P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGS', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW15360P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGZ', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW3840P'}],

                                       [{'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GG2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'WW3200P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GG2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'WW6400P'},
                                        {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GG2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'WW12800P'}]
                                    ]
                                ]

        # 1 is for DWPD1
        self.model_hash_VAIL_RLS_PD1 = [
                                            [
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQZ', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W3840P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQP', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W7680P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQS', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'2W15360P'}
                                            ],
                                            [
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGZ', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW3840P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGP', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW7680P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GGS', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD1','Model_Name':'WW15360P'}
                                            ]
                                       ]
        # 3 is for DWPD3
        self.model_hash_VAIL_RLS_PD3 = [
                                            [
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQ2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'2W3200P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQ2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'2W6400P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'FQ2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'2W12800P'}
                                            ],
                                            [
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'4TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'4PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GG2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'WW3200P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PS2'     , 'DrvCapacity':'8TB'      , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GG2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'WW6400P'},
                                                {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'Board_Type':'PD2'     , 'DrvCapacity':'16TB'     , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'32768', 'TCG':'OPAL' , 'Nand':'TSB_BICS5_ETLC_512G' , 'NAND_TYPE':'2PL' , 'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'GG2', 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D','DWPD':'DWPD3','Model_Name':'WW12800P'}
                                            ]
                                       ]

        #self.model_hash_E1L   = [
        #                            {'Target':'Ramdrive' , 'Check':True , 'Customer':'Standard' , 'DrvCapacity':'4TB' , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Flash_Vendor':'TSB' , 'Nand':'TSB_BICS4_ETLC_512G' ,  'PLP':'NONE', 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'1RZA' , 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D'},
        #                            {'Target':'E2e_SEMI' , 'Check':True , 'Customer':'Standard' , 'DrvCapacity':'4TB' , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Flash_Vendor':'TSB' , 'Nand':'TSB_BICS4_ETLC_512G' ,  'PLP':'NONE', 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'1RZA' , 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D'},
        #                            {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'DrvCapacity':'4TB' , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Flash_Vendor':'TSB' , 'Nand':'TSB_BICS4_ETLC_512G' ,  'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'1RZA' , 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D'},
        #                            {'Target':'E2e_NAND' , 'Check':True , 'Customer':'Standard' , 'DrvCapacity':'4TB' , 'DRAM_Vender':'UNKNOWN' , 'DRAM_Type':'DDR4'   , 'DRAM_SIZE':'8192' , 'TCG':'OPAL' , 'Flash_Vendor':'TSB' , 'Nand':'TSB_BICS4_ETLC_256G' ,  'PLP':'INT' , 'FWType':'FW_NORMAL' ,  'FWSign':'NONE' , 'SignPolicy':'Development' , 'FWName':'1RZA' , 'Data_structure':'0000','customize':'F04D','Hardware_Info':'002D'}
        #                        ]

        #SOC Rev NOT USING
        # self.generation_hash  = [{'Label':'VAIL_EVB', 'ModelList':self.model_hash_EVB , 'CodeName':'Vail',  'SoC':'1333', 'Rev':'0x00A0', 'SoCBase':'Vail', 'R8CpuNum':'8', 'M7CpuNum':'2', 'RevStr':'A0'},
        #                          {'Label':'VAIL_A0' , 'ModelList':self.model_hash_VAIL, 'CodeName':'Vail',  'SoC':'1333', 'Rev':'0x00A0', 'SoCBase':'Vail', 'R8CpuNum':'8', 'M7CpuNum':'2', 'RevStr':'A0'},
        #                          {'Label':'VAIL_A1' , 'ModelList':self.model_hash_VAIL, 'CodeName':'Vail',  'SoC':'1333', 'Rev':'0x00A1', 'SoCBase':'Vail', 'R8CpuNum':'8', 'M7CpuNum':'2', 'RevStr':'A1'},
        #                          {'Label':'VAIL_B0' , 'ModelList':self.model_hash_VAIL, 'CodeName':'Vail',  'SoC':'1333', 'Rev':'0x00B0', 'SoCBase':'Vail', 'R8CpuNum':'8', 'M7CpuNum':'2', 'RevStr':'B0'},
        #                          {'Label':'VAIL_E1L', 'ModelList':self.model_hash_E1L , 'CodeName':'Vail',  'SoC':'1333', 'Rev':'0x00A0', 'SoCBase':'Vail', 'R8CpuNum':'8', 'M7CpuNum':'2', 'RevStr':'A0'}]

        self.generation_hash  = [{'Label':'VAIL_B0' , 'ModelList':self.model_hash_VAIL, 'CodeName':'Vail',  'SoC':'1333', 'Rev':'0x00B0', 'SoCBase':'Vail', 'R8CpuNum':'8', 'M7CpuNum':'2', 'RevStr':'B0'}]

        self.BuildOption_hash = [{'BuildOption':'None'      , 'BuildType':'Standard'},
                                 {'BuildOption':'release'   , 'BuildType':'Release' },
                                 {'BuildOption':'uart'      , 'BuildType':'Uart'    },
                                 {'BuildOption':'pcie'      , 'BuildType':'Pcie'    }]

        self.cpu_setting_hash = [[{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }],

                                 [{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }],

                                 [{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }],

                                 [{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }],

                                 [{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }],

                                 [{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }],

                                 [{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }],

                                 [{'Target':'E2e_NAND' , 'CpuId' : 0, 'Id2Cluster' : 0 , 'Id2Core' : 0 , 'func' : 'HOST_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 1, 'Id2Cluster' : 0 , 'Id2Core' : 1 , 'func' : 'DATA0_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 2, 'Id2Cluster' : 0 , 'Id2Core' : 2 , 'func' : 'BUFF_MAIN'   , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 3, 'Id2Cluster' : 0 , 'Id2Core' : 3 , 'func' : 'DATA1_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 4, 'Id2Cluster' : 1 , 'Id2Core' : 0 , 'func' : 'MEDIA_MAIN'  , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 5, 'Id2Cluster' : 1 , 'Id2Core' : 1 , 'func' : 'MEDIA_PARA0' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 6, 'Id2Cluster' : 1 , 'Id2Core' : 2 , 'func' : 'LUT_MAIN'    , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 7, 'Id2Cluster' : 1 , 'Id2Core' : 3 , 'func' : 'MEDIA_PARA1' , 'CpuType' : 'R8' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 8, 'Id2Cluster' : 2 , 'Id2Core' : 0 , 'func' : 'ADMIN_MAIN'  , 'CpuType' : 'M7' , 'enable' : True },
                                  {'Target':'E2e_NAND' , 'CpuId' : 9, 'Id2Cluster' : 2 , 'Id2Core' : 1 , 'func' : 'EXTRA_MAIN'  , 'CpuType' : 'M7' , 'enable' : True }]]

        self.DAT_CONFIG       =  [{'Type' : 'DAT3', 'ELS': 'FALSE'},
                                #   {'Type' : 'DAT2', 'ELS': 'FALSE'}
                                 ]

        self.OP_RATIO         =  ['DEFAULT' , '13%']
        self.OP_RATIO_DEFINE  =  ['FALSE' , 'ENABLE']
        self.OP_RATIO_NAME    =  ['' , '_13OP']
        self.Board_Type       =  ['PS1', 'PS2', 'PD1', 'PD2', 'PS2']

        self.imageFile        = []
        self.rule             = ''
        self.buildName        = ''
        self.out_dir          = '_out'
        self.bin_dir          = 'Bin'
        self.buildImageDir    = ''
        self.oprom_dir        = 'Bin/OPROM/'

        self.backAdapter      = None
        self.licMacAddr       = '00:d8:61:78:94:ab' # default License MAC address

        self.costumer_hash    = [
                                    {'Costumer':'Baidu'     , 'CostumerID':'RD' , 'ExtFWName':'FQZ'},
                                    {'Costumer':'Nettrix'   , 'CostumerID':'76' , 'ExtFWName':'FQZ'},
                                    {'Costumer':'Cloudnine' , 'CostumerID':'76' , 'ExtFWName':'FQZ'},
                                    {'Costumer':'Xfusion'   , 'CostumerID':'N6' , 'ExtFWName':'FQ2'},
                                    {'Costumer':'TSMC'      , 'CostumerID':'35' , 'ExtFWName':'FQZ'},
                                    {'Costumer':'STD'       , 'CostumerID':'01' , 'ExtFWName':'FQZ'}
                                ]

        self.TCG_hash         = ["TCG_NONE", "TCG_OPAL", "TCG_EDRV", "TCG_PYRITE"]

        os.environ["_OUT_BASE_"    ]  = self.out_dir
        os.environ["_BIN_BASE_"    ]  = self.bin_dir
        os.environ["_BUILD_"       ]  = "DEBUG"
        os.environ["_MUTE_"        ]  = "DISABLE"
        os.environ["_DRAM_"        ]  = "DISABLE"
        os.environ["_SHARE_"       ]  = "RTOS"
        os.environ["_SHARED_ARCH_" ]  = "FALSE"
        os.environ["_BCM_TYPE_"    ]  = "NONE"
        os.environ["_SECURITY_"    ]  = "NONE"

        self.socRev = ''

        '''
        os.environ["C_CORE"  ]  = "--cpu=cortex-r8" #or m7
        '''

        signal.signal(signal.SIGINT, self.SigCtrlCHandler)

    def ReleaseBuild(self):
        BuildFirmwareObj.CheckHostId('modify')

        if self.hidden_option == "quick" and os.path.isdir(self.out_dir) and os.path.isfile(self.out_dir+'/config'):
            with open(self.out_dir + '/config', 'r') as file:
                gen_index          = int(file.readline())
                model_index        = int(file.readline())
                self.dat           = int(file.readline())
                self.OpRatioIdx    = int(file.readline())
                name_rule          = file.readline().strip()
                self.hidden_option = file.readline().strip()

            self.selectGen   = gen_index
            self.selectModel = model_index

            generation = self.generation_hash[gen_index]
            model      = generation['ModelList'][self.modelType][self.dwpd][model_index]
            self.SelectNaming_Rule(model, name_rule)

            self.socRev = generation['Label']

            self.BuildFirmware(model)
            # BuildFirmwareObj.CheckHostId('restore')
        elif self.compileAll == True:
            self.CleanAll(True)
            os.environ["_DEFAULT_"] = "TRUE"
            os.environ["_MUTE_"]    = "ENABLE"
            os.environ["_MODEL_TYPE_"] = "0"
            fwUsage = ['Normal', 'Aging', 'Manufacture']
            for usageIdx, usage in enumerate(fwUsage):
                if usage != 'Normal':
                    self.hidden_option = usage
                generation      = self.SelectGeneration(self.generation_hash)
                self.socRev     = generation['Label']
                self.dat        = 0
                self.OpRatioIdx = 0
                for TcgType in range(2):
                    os.environ["_TCG_"] = str(TcgType)
                    for modelType in range(2):
                        self.modelType = modelType
                        for mdlIdx, model in enumerate(self.model_hash_VAIL_RLS_PD1[modelType]):
                            self.dwpd = 0
                            self.SelectNaming_Rule(model, 0)
                            self.Board_Type = model['Board_Type']
                            self.BuildFirmware(model)
                        for mdlIdx, model in enumerate(self.model_hash_VAIL_RLS_PD3[modelType]):
                            self.dwpd = 1
                            self.SelectNaming_Rule(model, 0)
                            self.Board_Type = model['Board_Type']
                            self.BuildFirmware(model)
                # BuildFirmwareObj.CheckHostId('restore')
        # elif self.hidden_option == 'release':
        elif self.releaseCompile == True:
            self.CleanAll(True)
            self.modelType = self.SelectModelType()
            self.SelectDWPD()
            self.SelectTCG()
            generation  = self.SelectGeneration(self.generation_hash)
            # name_rule = self.SelectNaming_Rule_Release()
            # name_rule = self.SelectNaming_Rule(self.model_hash_VAIL_RLS_PD1, None)
            self.OpRatioIdx = 0
            self.socRev     = generation['Label']
            self.dat        = 0
            name_rule       = "0"
            if self.dwpd == 0:
                releaseModel = self.model_hash_VAIL_RLS_PD1[self.modelType]
            else:
                releaseModel = self.model_hash_VAIL_RLS_PD3[self.modelType]

            for mdlIdx, model in enumerate(releaseModel):
                if mdlIdx == 0:
                    name_rule = self.SelectNaming_Rule(model, None)
                    self.FwCtrlVerCheck()
                # ==== choose FW Version ====
                if name_rule == "0":
                    self.SelectNaming_Rule(model, 0)
                if name_rule == "1":
                    os.environ["_FW_REV_"]       = model['FWName'] + self.FW_ReleaseVer.upper()
                    os.environ["_INTER_FW_REV_"] = model['FWName'] + self.FW_InternalVer.upper()
                    # Color.prLightPurple("\nExternal FW Revision: " + os.environ["_FW_REV_"])
                    # Color.prLightPurple("Internal FW Revision: " + os.environ["_INTER_FW_REV_"])
                    os.environ["_MODEL_NAME_"] = 'EJ5-' + model['Model_Name']
                # ==== ================= ====
                self.Board_Type = model['Board_Type']
                self.BuildFirmware(model)
                # BuildFirmwareObj.CheckHostId('restore')
            self.CombineToOneBin()
        else:
            self.CleanAll(True)
            os.mkdir(self.out_dir)
            if self.defaultOption == "NO" :
                generation = self.SelectGeneration(self.generation_hash)
                self.modelType = self.SelectModelType()
                DWPDIdx    = self.SelectDWPD()
                TCGIdx     = self.SelectTCG()
                model      = self.SelectModel(generation['ModelList'][self.modelType][DWPDIdx])
                self.dat   = self.SelectDAT(model)
                self.Board_Type = model['Board_Type']
                # self.OpRatioIdx    = self.SelectOpRatio()
                self.OpRatioIdx    = 0
                name_rule  = self.SelectNaming_Rule(model, None)
            else:
                generation       = self.generation_hash[self.defaultValue["generation"]]
                self.selectGen   = self.defaultValue["generation"]
                self.modelType   = self.defaultValue['Model_Type']
                DWPDIdx          = self.defaultValue["dwpd"]
                TCGIdx           = self.defaultValue["TCG_Type"]
                model            = generation['ModelList'][self.modelType][DWPDIdx][self.defaultValue["model"]]
                self.selectModel = self.defaultValue["model"]
                self.dat         = self.defaultValue["dat"]
                self.Board_Type  = self.defaultValue["Board_Type"]
                self.OpRatioIdx  = self.defaultValue["OP_RATIO"]
                os.environ["_MODEL_TYPE_"] = "0"
                name_rule  = self.SelectNaming_Rule(model, self.defaultValue["NameRule"])
                print("Generation|{:}\nModel|{:}\nDat|{:}\nNameRule|{:}\n".format(generation['Label'], model, self.dat, name_rule))
            self.socRev = generation['Label']
            self.FwCtrlVerCheck()
            with open(self.out_dir+'/config', 'w+') as file:
                file.write('%d\n' % self.generation_hash.index(generation))
                file.write('%d\n' % generation['ModelList'][self.modelType][DWPDIdx].index(model))
                file.write('%d\n' % self.dat)
                file.write('%d\n' % self.OpRatioIdx)
                file.write('%s\n' % name_rule)
                file.write('%s\n' % self.hidden_option)
                file.write('%s\n' % model['Target'])
            self.BuildFirmware(model)
        BuildFirmwareObj.CheckHostId('restore')

    def SelectTCG(self):
        print('=================== Choose TCG Type===================')
        print('0)    NONE')
        print('1)    OPAL')
        print('2)    EDRV')
        print('3)    PYRITE')
        if (sys.version_info < (3, 0)):
            TCGType = raw_input('>[0]') or "0"
        else:
            TCGType = input('>[0]') or "0"

        if TCGType.isdigit() == False or int(TCGType) >= 4:
            self.BuildFail(ErrorCode.EcGenerationError)

        # os.environ["_TCG_"] = self.TCG_hash[int(TCGType)]
        os.environ["_TCG_"] = TCGType
        return int(TCGType)

    def SelectModelType(self):
        print('=================== Choose Model Type===================')
        print('0)    U.2')
        print('1)    E3.S')
        if (sys.version_info < (3, 0)):
            model_type = raw_input('>[0]') or "0"
        else:
            model_type = input('>[0]') or "0"
        if model_type.isdigit() == False or int(model_type) >= 2:
            self.BuildFail(ErrorCode.EcGenerationError)

        if int(model_type) == 0:
            os.environ["_MODEL_TYPE_"] = "0"
        else:
            os.environ["_MODEL_TYPE_"] = "1"
        return int(model_type)

    def SelectDWPD(self):
        print('=================== Choose DWPD Model ===================')
        print('0)    DWPD1')
        print('1)    DWPD3')
        if (sys.version_info < (3, 0)):
            dwpd_local = raw_input('>[0]') or "0"
        else:
            dwpd_local = input('>[0]') or "0"
        if dwpd_local.isdigit() == False or int(dwpd_local) >= 2:
            self.BuildFail(ErrorCode.EcGenerationError)
        self.dwpd = int(dwpd_local)
        return int(dwpd_local)

    def SelectNaming_Rule_Release(self):
        print('=================== Choose Revision mode ===================')
        print('0)    DEFAULT')
        print('1)    MANUAL' )
        if (sys.version_info < (3, 0)):
            index = raw_input('>[0]') or "0"
        else:
            index = input('>[0]') or "0"

        if index.isdigit() == False or int(index) >= 2:
            self.BuildFail(ErrorCode.EcGenerationError)

        return index

    def SelectNaming_Rule(self, model, defualt):
        if defualt is None:
            print('=================== Choose Revision mode ===================')
            print('0)    DEFAULT')
            print('1)    MANUAL' )
            if (sys.version_info < (3, 0)):
                index = raw_input('>[0]') or "0"
            else:
                index = input('>[0]') or "0"

            if index.isdigit() == False or int(index) >= 2:
                self.BuildFail(ErrorCode.EcGenerationError)
        else:
            index = defualt

        if index == "0":
            os.environ["_DEFAULT_"] = "TRUE"
            External_Version = model['FWName'] + "DQ" + "00" + "0"
            os.environ["_RLS_FW_NAME_"]  = model['FWName'] + "DQ00"
            os.environ["_FW_REV_"]       = External_Version.upper()
            os.environ["_INTER_FW_REV_"] = External_Version.upper()
        elif index == "1":
            os.environ["_DEFAULT_"] = "FALSE"

          # Step 1. Input External FW Revision:
            print("\n///////////// Input External FW Revision /////////////\n")
            print('=================== Costumer List ===================')
            print('Index  %-12s %-12s %-12s' % ('Costumer', 'CustomerID', 'ExtFWName'))
            print('--------------------------------------------------')
            for idx, costumer in enumerate(self.costumer_hash):
                print ('%2d)    %-12s %-12s %-12s' % (idx, costumer['Costumer'], costumer['CostumerID'], costumer['ExtFWName']))
            if (sys.version_info < (3, 0)):
                index_Costumer = raw_input('>[0]') or "0"
            else:
                index_Costumer = input('>[0]') or "0"
            index_Costumer = int(index_Costumer)

            if int(index_Costumer) > len(self.costumer_hash):
                print('unsupported costumer ID!')
                self.BuildFail(ErrorCode.EcGenerationError)
            
            # costumerFwName = self.costumer_hash[index_Costumer]['ExtFWName']
            if self.releaseCompile:
                costumerFwName = self.costumer_hash[index_Costumer]['ExtFWName']
            else:
                costumerFwName = model['FWName']

            costumerIDStr  = self.costumer_hash[index_Costumer]['CostumerID']
            
            print("=======Please Input [External Water Code] for External FW Version [0-F][0-F]=======")
            if (sys.version_info < (3, 0)):
                ext_Water_Code = raw_input('>[0]') or "0"
            else:
                ext_Water_Code = input('>[0]') or "0"

            if len(ext_Water_Code) != 2:
                print('Please input right format of External Water Code : [0-F][0-F]')
                self.BuildFail(ErrorCode.EcGenerationError)

            print("=======Please Input [External Dash Code] for External FW Version [0-F]=======")
            if (sys.version_info < (3, 0)):
                ext_Dash_code = raw_input('>[0]') or "0"
            else:
                ext_Dash_code = input('>[0]') or "0"

            if len(ext_Dash_code) > 1 :
                self.BuildFail(ErrorCode.EcGenerationError)
                
            os.environ["_RLS_FW_NAME_"] = (costumerFwName + costumerIDStr + ext_Water_Code).upper()
            
            External_Version   = (costumerFwName + costumerIDStr + ext_Water_Code + ext_Dash_code).upper()
            self.FW_ReleaseVer = (costumerIDStr + ext_Water_Code + ext_Dash_code).upper()
            os.environ["_FW_REV_"] = External_Version.upper()
            Color.prLightPurple("\nExternal FW Revision: " + os.environ["_FW_REV_"])

          # Step 2. Input Internal FW Revision:
            print("\n///////////// Input Internal FW Revision /////////////\n")
            print("=======Please Input [Internal Water Code] for External FW Version [0-F][0-F]=======")
            if (sys.version_info < (3, 0)):
                inter_Water_Code = raw_input('>[0]') or "0"
            else:
                inter_Water_Code = input('>[0]') or "0"

            if len(inter_Water_Code) != 2:
                print('Please input right format of Internal Water Code : [0-ZF][0-F]')
                self.BuildFail(ErrorCode.EcGenerationError)

            print("=======Please Input [Internal Dash Code] for External FW Version [0-F]=======")
            if (sys.version_info < (3, 0)):
                inter_Dash_code = raw_input('>[0]') or "0"
            else:
                inter_Dash_code = input('>[0]') or "0"

            if len(ext_Dash_code) >1 :
                self.BuildFail(ErrorCode.EcGenerationError)

            Internal_Version    = model['FWName'] + costumerIDStr + inter_Water_Code + inter_Dash_code
            self.FW_InternalVer = (costumerIDStr + inter_Water_Code + inter_Dash_code).upper()
            os.environ["_INTER_FW_REV_"] = Internal_Version.upper()
            Color.prLightPurple("\nInternal FW Revision: " + os.environ["_INTER_FW_REV_"])

            #############################################################################################
            # Step 2. Input External FW Revision:
            # print("===================Please Input Major version for Firmware ID [0-f][0-f][0-f][0-f]")
            # if (sys.version_info < (3, 0)):
            #     index_Major_version = raw_input('>[0]') or "0"
            # else:
            #     index_Major_version = input('>[0]') or "0"

            # if len(index_Major_version) != 4 :
            #     self.BuildFail(ErrorCode.EcGenerationError)

            # print("===================Please Input Minor version for Firmware ID [0-f][0-f][0-f][0-f].")
            # if (sys.version_info < (3, 0)):
            #     index_Minor_version = raw_input('>[0]') or "0"
            # else:
            #     index_Minor_version = input('>[0]') or "0"

            # if len(index_Minor_version) != 4 :
            #     self.BuildFail(ErrorCode.EcGenerationError)
            
            index_Major_version = "0000"
            index_Minor_version = "0000"
            os.environ["_MAJOR_VERSION_"] = index_Major_version.upper()
            os.environ["_MINOR_VERSION_"] = index_Minor_version.upper()

            os.environ["_STRUCT_INFO_"] = model['Data_structure'].upper()
            os.environ["_COSTOMIZE_"] = model['customize'].upper()
            os.environ["_HARDWARE_"] = model['Hardware_Info'].upper()
            '''
            FWID = "0x" + model['Data_structure'] + '_' + model['customize'] + '_' +  model['Hardware_Info'] +\
            index_Major_version + '_' + index_Minor_version + "0000_0000_0000"

            FWID_H1 = "0x" + model['Data_structure'] + model['customize']
            FWID_H2 = "0x" + model['Hardware_Info'] + index_Major_version
            FWID_L1 = "0x" + index_Minor_version + "0000"

            FWID_H1_int = int(FWID_H1.upper(),16)
            FWID_H2_int = int(FWID_H2.upper(),16)
            FWID_L1_int = int(FWID_L1.upper(),16)

            os.environ["_FWID_H1_"] = hex(FWID_H1_int)
            os.environ["_FWID_H2_"] = hex(FWID_H2_int)
            os.environ["_FWID_L1_"] = hex(FWID_L1_int)

            print(hex(FWID_H2_int))
            print("Check Firmware ID (16 Byte): " + FWID.upper())
            '''
        # if(model['DrvCapacity'] == '4TB_8TB'): #4TB_8TB case need to remove
        #     os.environ["_MODEL_NAME_"] = 'EJ5-2W3840P'
        # elif(model['DrvCapacity'] == '4TB'):
        #     os.environ["_MODEL_NAME_"] = 'EJ5-2W3840P'
        # elif(model['DrvCapacity'] == '8TB'):
        #     os.environ["_MODEL_NAME_"] = 'EJ5-2W7680P'
        # elif(model['DrvCapacity'] == '16TB'):
        #     os.environ["_MODEL_NAME_"] = 'EJ5-2W15360P'
        # elif(model['DrvCapacity'] == '32TB'):
        #     os.environ["_MODEL_NAME_"] = 'EJ5-2W30720P'
        os.environ["_MODEL_NAME_"] = 'EJ5-' + model['Model_Name']
        return index


    def TestBuild(self):
        BuildFirmwareObj.CheckHostId('modify')

        os.environ["_MUTE_"] = "ENABLE"

        for generation in self.generation_hash:

            self.selectGen = self.generation_hash.index(generation)

            for model in generation['ModelList']:
            #for option in self.BuildOption_hash:
                option = self.BuildOption_hash[0]
                if model['Check']:
                    # Build Experiment FW
                    self.CleanAll(True)
                    os.mkdir(self.out_dir)

                    print('==========================================================================')
                    Color.prCyan('= Test %s Build Model: %s' % ( option['BuildType'], model['Target']))
                    print('==========================================================================')

                    #self.hidden_option = option['BuildOption'];

                    self.selectModel = generation['ModelList'].index(model)
                    self.BuildFirmware(model)

        BuildFirmwareObj.CheckHostId('restore')

    # security
    def Sign(self, file, key, keyID):
        print("python3 Build/PSTS/sign.py -in_file " + self.bin_dir + "/" + file + " -in_key Build/" + key + " -format timv4_nt -ds_alg pkcs2p2 -token_length 8 -token 0x5a5a5a5a5a5a5a5a -hash sha256 -tim_version 0x00000100 -key_id " + keyID + " -working " + self.bin_dir + " -out_file " + file)
        os.system("python3 Build/PSTS/sign.py -in_file " + self.bin_dir + "/" + file + " -in_key Build/" + key + " -format timv4_nt -ds_alg pkcs2p2 -token_length 8 -token 0x5a5a5a5a5a5a5a5a -hash sha256 -tim_version 0x00000100 -key_id " + keyID + " -working " + self.bin_dir + " -out_file " + file)
        os.remove(self.bin_dir + "/tempsignature.bin")
        os.remove(self.bin_dir + "/tempfiletosign.bin")

    def Padding(self, inputFile, outputFile):
        inputFileLength = os.path.getsize(self.bin_dir + "/" +inputFile)
        paddingLength = inputFileLength % 16

        if paddingLength != 0:
            pad = b'\x00'* (16 - paddingLength)

            with open('padding.bin', "wb") as thefile:
                thefile.write(pad)

            print("python3 Build/MvCopy.py " + self.bin_dir + "/" + inputFile + " padding.bin " + self.bin_dir + "/" + outputFile)
            os.system("python3 Build/MvCopy.py " + self.bin_dir + "/" + inputFile + " padding.bin " + self.bin_dir + "/" + outputFile)
            os.remove("padding.bin")
            os.remove(self.bin_dir + "/" + inputFile)
        else:
            os.rename(self.bin_dir + "/" + inputFile, self.bin_dir + "/" + outputFile)

    def Encrypt(self, inputFile, outputFile, key, keyID, isKek):
        with open('randomIV.bin', "wb") as thefile:
            thefile.write(secrets.token_bytes(12))

        if isKek:
            print("python3 Build/PSTS/encrypt.py -in_file " + self.bin_dir + "/" + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key Build/" + key + " -key_id " + keyID + " -is_l0kek -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + self.bin_dir)
            os.system("python3 Build/PSTS/encrypt.py -in_file " + self.bin_dir + "/" + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key Build/" + key + " -key_id " + keyID + " -is_l0kek -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + self.bin_dir)
        else:
            print("python3 Build/PSTS/encrypt.py -in_file " + self.bin_dir + "/" + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key Build/" + key + " -key_id " + keyID + " -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + self.bin_dir)
            os.system("python3 Build/PSTS/encrypt.py -in_file " + self.bin_dir + "/" + inputFile + " -out_file " + outputFile + " -mode gcm -header -in_key Build/" + key + " -key_id " + keyID + " -in_iv randomIV.bin -in_aad AAD.bin -token_length 8 -token 0x5a5a5a5a5a5a5a5a -working " + self.bin_dir)

        os.remove("randomIV.bin")
        os.remove(self.bin_dir + "/" + inputFile)

    def CombineToOneBin(self):
        if self.dwpd == 0:
            releaseModel = self.model_hash_VAIL_RLS_PD1[self.modelType]
        else:
            releaseModel = self.model_hash_VAIL_RLS_PD3[self.modelType]
        for modelIdx, model in enumerate(releaseModel):
            os.system('cp Bin/' + self.binDirList[modelIdx] + '/' + self.binDirList[modelIdx] + '.bin ' + 'Bin')
            self.binFileList.append('Bin/' + self.binDirList[modelIdx] + '.bin')
        print('oneBin.Bin include model :')
        for fileIdx, file in enumerate(self.binFileList):
            os.environ["_BINFILE" + str(fileIdx) + "_"] = file
            print(os.environ["_BINFILE" + str(fileIdx) + "_"])
        os.system('python3 Build/GenOneBinHeader.py')


    def BuildFirmware(self, model):

        generation = self.generation_hash[self.selectGen]

        os.environ["_SOC_"]          = generation['SoC']
        os.environ["_SOC_REV_"]      = generation['Rev']
        os.environ["_GENERATION_"]   = generation['Label']
        os.environ["_SOC_NAME_"]     = generation['SoCBase']
        os.environ["_R8_CPU_NUM_"]   = generation['R8CpuNum']
        os.environ["_M7_CPU_NUM_"]   = generation['M7CpuNum']
        os.environ["_DRV_Capacity_"] = model['DrvCapacity']

        os.environ["_TARGET_"]       = model['Target']
        os.environ["_CUSTOMER_"]     = model['Customer']
        os.environ["_DRAM_VEND_"]    = model['DRAM_Vender']
        os.environ["_DRAM_TYPE_"]    = 'DRAM_' + model['DRAM_Type']
        os.environ["_DRAM_SIZE_"]    = model['DRAM_SIZE']
        os.environ["_NAND_VENDOR_"]  = 'TSB'
        os.environ["_NAND_"]         = model['Nand']
        os.environ["_NAND_TYPE_"]    = 'NAND_3DTLC_' + '4PL'
        os.environ["_NAND_HEADER_"]  = model['Nand']
        os.environ["_PLP_"]          = model['PLP']
        # os.environ["_TCG_"]          = model['TCG']
        os.environ["_DAT_"]          = self.DAT_CONFIG[self.dat]['ELS']
        os.environ["_DWPD_"]         = model['DWPD']
        if self.hidden_option   == "Aging":
            os.environ["_FW_TYPE_"]      = 'FW_AGING'
        elif self.hidden_option == "Manufacture":
            os.environ["_FW_TYPE_"]      = 'FW_MAF'
        else:
            os.environ["_FW_TYPE_"]      = model['FWType']
        os.environ["_FW_SIGN_"]      = model['FWSign']
        os.environ["_SOC_REV_STR_"]  = generation['RevStr']
        os.environ["_BOARD_TYPE_"]   = model['Board_Type']

        os.environ["_RAW_SIZE_13_OP_"]    = self.OP_RATIO_DEFINE[self.OpRatioIdx]

        CapName = '_' + model['Board_Type'] + '_' + model['DrvCapacity']

        if os.environ["_NAND_"] == 'TSB_BICS6_CTLC_1024G':
            outGeneralName     = self.socRev + '_BICS6_' + os.environ["_FW_TYPE_"] + CapName
        elif os.environ["_NAND_"] == 'TSB_BICS5_ETLC_512G':
            os.environ["_NAND_TYPE_"]    = 'NAND_3DTLC_' + model['NAND_TYPE']
            os.environ["_NAND_HEADER_"]  = model['Nand'] +'_' + model['NAND_TYPE']
            # outGeneralName     = self.socRev + '_BICS5_' + model['NAND_TYPE'] + '_' + os.environ["_FW_TYPE_"] + CapName + self.OP_RATIO_NAME[self.OpRatioIdx]
            # outGeneralName     = self.socRev + '_' + model['Board_Type'] + '_' + model['DrvCapacity'] + '_' + model['NAND_TYPE']
            if self.modelType == 0:
                outGeneralName     = self.socRev + '_' + model['DWPD'] + '_' + 'U2' + '_' + model['DrvCapacity'] + '_' + 'TCG' + os.environ["_TCG_"]
            else:
                outGeneralName     = self.socRev + '_' + model['DWPD'] + '_' + 'E3S' + '_' + model['DrvCapacity'] + '_' + 'TCG' + os.environ["_TCG_"]
            self.binDirList.append(outGeneralName)
        else:
            outGeneralName     = 'Vail'

        # Bin & _out path setting for compile all case
        if self.compileAll == True or self.releaseCompile == True:
            if self.hidden_option != None:
                os.environ["_BIN_BASE_"] = 'Bin/' + outGeneralName + '_' +self.hidden_option
                os.environ["_OUT_BASE_"] = '_out/' + outGeneralName + '_' + self.hidden_option
            else:
                os.environ["_BIN_BASE_"] = 'Bin/' + outGeneralName
                os.environ["_OUT_BASE_"] = '_out/' + outGeneralName
            self.bin_dir = os.environ["_BIN_BASE_"]
            self.out_dir = os.environ["_OUT_BASE_"]
            os.system('mkdir -p ' + self.bin_dir)
            os.system('mkdir -p ' + self.out_dir)
        else:
            os.system('mkdir Bin')

        #self.model_label             = model['Label']
        self.bin_postfix             = ''
        self.bin_prefix              = generation['CodeName']
        self.buildName               = generation['SoC'] + '_' + model['Customer'] + '_' + model['Target']
        self.buildImageDir           = self.out_dir

        # Sysinfo Map Generate
        retValue = os.system('python Build/SiMap/GenSIMap.py')
        if retValue != 0: self.BuildFail(ErrorCode.EcMakeError)

        StartTime = time.time()
        #modifyTime = lambda file: os.path.getmtime(file) if os.path.exists(file) else 0
        #if modifyTime('Share/Debug/Print.h') < max(modifyTime('Share/Debug/Debug.h'), modifyTime('Share/Debug/Print.py')):
        print("------------------------------Update Print.h------------------------------")
        os.system('python3 Share/Debug/Print.py')

        # if (os.path.exists("Bin") == False) :
        #     os.system('mkdir Bin')
        # else:
        #     if (os.path.isdir("Bin") == True):
        #         os.system('rm Bin/*')

        # if os.environ["_NAND_"] == "QLCG4":
        #     os.environ["_NAND_TYPE_"] = "QLC"
        # elif os.environ["_NAND_"] != "MLC":
        #     os.environ["_NAND_TYPE_"] = "3DTLC"
        # else:
        #     os.environ["_NAND_TYPE_"] = os.environ["_NAND_"]

        cpu_setting = self.cpu_setting_hash[self.generation_hash[self.selectGen]['ModelList'][self.modelType][self.dwpd].index(model)]

        self.CalculateCpuNum(model, generation, cpu_setting)

        '''file = open('Build/'+os.environ["_SOC_"]+'/scf_inc.h', 'w+')
        if os.environ["_FW_TYPE_"] == "FW_DNLD":
            file.writelines('#define SCF_LINEAR_REGION\n\n')
            self.maxMainCodeSize = 96 * 1024;
        else:
            file.writelines('\n\n')
            self.maxMainCodeSize = 1024 * 1024;
        file.close()
        '''

        self.QuerySourceRevision()
        #self.model_hash_VAIL.index(model)

        retValue = self.FindBootCodeAddress()
        if retValue == None: self.BuildFail(ErrorCode.EcBootCodeAddrNotFound)

        retValue = self.CompileAndLink(model)
        if retValue != 0:    self.BuildFail(ErrorCode.EcCompileError)

        retValue = self.MakeImage(model, cpu_setting)
        if retValue != 0:    self.BuildFail(ErrorCode.EcCodeSizeOverflow)

        outFolderPath    = self.out_dir
        outLoaderBinPath = 'Loader/bin/IceLoader.hex'

        if os.environ["_FW_SIGN_"] == 'AES':
            os.system("python3 Build/CreateSecureLoaderTim.py PSTS/ " + outFolderPath + '/' + outLoaderBinPath + " AES") #   Secure + Encrypted Boot
        elif os.environ["_FW_SIGN_"] == 'RSA3':
            os.system("python3 Build/CreateSecureLoaderTim.py PSTS/ " + outFolderPath + '/' + outLoaderBinPath + " RSA3") #   Secure Boot
        else:
            # os.system("python3 Build/CreateLoaderTim.py PSTS/ " + outFolderPath + '/' + outLoaderBinPath)
            # if self.hidden_option == None or self.compileAll == True:
            if self.hidden_option == None:
                fwType = "normal"
            else:
                fwType = self.hidden_option
            # os.system("python3 Build/CreateLoaderTim.py PSTS/ " + outFolderPath + '/' + outLoaderBinPath)
            os.system("python3 Build/CreateLoaderTim.py PSTS/ " + outFolderPath +'/'+ outLoaderBinPath +' '+ fwType +' '+ model['DrvCapacity'])

        # SBL need sign???
        # outFolderPath    = self.out_dir
        # outLoaderBinPath = 'Loader/bin/SBL.hex'
        # os.system("python3 Build/CreateLoaderTim.py PSTS/ " + outFolderPath + '/' + outLoaderBinPath)

        outIceLoaderName   = os.environ["_SOC_"] + '_' + os.environ["_CUSTOMER_"] + '_' + os.environ["_TARGET_"] + '_IceLoader'
        outSblName         = os.environ["_SOC_"] + '_' + os.environ["_CUSTOMER_"] + '_' + os.environ["_TARGET_"] + '_SBL'
        outMbistLoaderName = os.environ["_SOC_"] + '_' + os.environ["_CUSTOMER_"] + '_' + os.environ["_TARGET_"] + '_MbistLoader'
        outDfwName         = os.environ["_SOC_"] + '_' + os.environ["_CUSTOMER_"] + '_' + os.environ["_TARGET_"] + '_Main'
        outFwBinName       = os.environ["_SOC_"] + '_' + os.environ["_CUSTOMER_"] + '_' + os.environ["_TARGET_"] + '_Fw'
        # outMfBinName       = os.environ["_SOC_"] + '_' + os.environ["_CUSTOMER_"] + '_' + os.environ["_TARGET_"] + '_Mf'
        # if os.environ["_NAND_"] == 'TSB_BICS6_CTLC_1024G':
        #     outGeneralName     = 'Vail' +'_' + os.environ["_SOC_REV_STR_"] + '_' + 'BiCS6' + '_' + self.DAT_CONFIG[self.dat]['Type']
        # elif os.environ["_NAND_"] == 'TSB_BICS5_ETLC_512G':
        #     outGeneralName     = 'Vail' +'_' + os.environ["_SOC_REV_STR_"] + '_' + 'BiCS5'
        # else:
        #     outGeneralName     = 'Vail'

        if os.environ["_FW_SIGN_"] == 'RSA3':
            # SBL, FCL, Main FW signing
            self.Sign("SBL.dfw", "rsa3072_three.pem", "0x00000003")
            self.Sign("FclBin", "rsa3072_three.pem", "0x00000003")
            self.Sign("Main.dfw", "rsa3072_three.pem", "0x00000003")
        elif os.environ["_FW_SIGN_"] == 'AES':
            # SBL, FCL, Main FW signing
            self.Sign("SBL.dfw", "rsa3072_three.pem", "0x00000003")
            self.Sign("FclBin", "rsa3072_three.pem", "0x00000003")
            self.Sign("Main.dfw", "rsa3072_three.pem", "0x00000003")

            # create AAD
            AAD = b'\x4B\x49\x43\x46\x58\x31\x76\x30'
            with open('AAD.bin', 'wb') as file:
                file.write(AAD)

            # SBL, FCL, Main FW Encryption
            self.Padding("SBL.dfw", "tempSBL.dfw")
            self.Encrypt("tempSBL.dfw", "SBL.dfw", "TIM1_AES_Key_256.base64", "0x000003", False)

            self.Padding("FclBin", "tempFclBin")
            self.Encrypt("tempFclBin", "FclBin", "TIM1_AES_Key_256.base64", "0x000003", False)

            self.Padding("Main.dfw", "tempMain.dfw")
            self.Encrypt("tempMain.dfw", "Main.dfw", "TIM1_AES_Key_256.base64", "0x000003", False)

            os.remove("AAD.bin")

        if self.hidden_option == "Manufacture":
            flist = ['IceLoader.tim', 'SBL.dfw', 'FclBin']
            vlist = [os.path.isfile(self.bin_dir + '/' + f) for f in flist]
            if all(vlist) == False: self.BuildFail(ErrorCode.EcMakeError)
            os.system('tar -C ' + self.bin_dir + ' -cvf ' + self.bin_dir + '/' + outFwBinName + '.tar ' + 'IceLoader.tim SBL.dfw FclBin')
        elif os.environ["_TARGET_"] == "E2e_NAND":
            flist = ['IceLoader.tim', 'SBL.dfw', 'Main.dfw', 'FclBin']
            vlist = [os.path.isfile(self.bin_dir + '/' + f) for f in flist]
            if all(vlist) == False: self.BuildFail(ErrorCode.EcMakeError)
            os.system('tar -C ' + self.bin_dir + ' -cvf ' + self.bin_dir + '/' + outFwBinName + '.tar ' + 'IceLoader.tim SBL.dfw Main.dfw FclBin')
        else:
            flist = ['IceLoader.tim', 'SBL.dfw', 'Main.dfw']
            vlist = [os.path.isfile(self.bin_dir + '/' + f) for f in flist]
            if all(vlist) == False: self.BuildFail(ErrorCode.EcMakeError)
            os.system('tar -C ' + self.bin_dir + ' -cvf ' + self.bin_dir + '/' + outFwBinName + '.tar ' + 'IceLoader.tim SBL.dfw Main.dfw')
        # Append Crc32 checking
        os.system('python Build/crc32/Crc32.py ' + self.bin_dir + '/' + outFwBinName + '.tar ' + self.bin_dir + '/' + outFwBinName + '.bin')
        os.system('rm ' + self.bin_dir + '/' + outFwBinName + '.tar')

        os.system('mv ' + self.bin_dir + '/IceLoader.tim'   + ' ' + self.bin_dir + '/' + outIceLoaderName   + '.tim')
        os.system('mv ' + self.bin_dir + '/IceLoader.dfw'   + ' ' + self.bin_dir + '/' + outIceLoaderName   + '.dfw')
        os.system('mv ' + self.bin_dir + '/SBL.dfw'         + ' ' + self.bin_dir + '/' + outSblName         + '.dfw')
        os.system('mv ' + self.bin_dir + '/MbistLoader.dfw' + ' ' + self.bin_dir + '/' + outMbistLoaderName + '.dfw')
        # os.system('cp ' + self.bin_dir + '/Main.dfw'        + ' ' + self.bin_dir + '/' + outDfwName         + '.dfw')

        os.system('mv ' + self.bin_dir + '/' + outFwBinName   + '.bin' + ' ' + self.bin_dir + '/' + outGeneralName + '.bin')
        os.system('cp ' + self.bin_dir + '/' + outGeneralName + '.bin' + ' ' + self.bin_dir + '/' + outDfwName     + '.dfw')

        if self.hidden_option != "Manufacture":
            retValue = self.CheckFWSize(model)
            if retValue != 0:    self.BuildFail(ErrorCode.EcFWSizeOverLimit)

        retValue = self.CheckAES_IceLoaderSize(model)
        if retValue != 0:    self.BuildFail(ErrorCode.EcAesSizeOverLimit)

        if os.environ["_FW_SIGN_"] == 'AES' or os.environ["_FW_SIGN_"] == 'RSA3':
            # Sign Vail.bin with RSA3K + SHA384
            print("python3 Build/PSTS/sign.py -in_file " + self.bin_dir + "/" + outGeneralName + ".bin -in_key Build/rsa3072_three.pem -format timv4_nt -ds_alg pkcs2p2 -token_length 8 -token 0x5a5a5a5a5a5a5a5a -hash sha384 -tim_version 0x00000100 -key_id 0x00000003 -align 4096 -working " + self.bin_dir + " -out_file "  + outGeneralName + ".bin")
            os.system("python3 Build/PSTS/sign.py -in_file " + self.bin_dir + "/" + outGeneralName + ".bin -in_key Build/rsa3072_three.pem -format timv4_nt -ds_alg pkcs2p2 -token_length 8 -token 0x5a5a5a5a5a5a5a5a -hash sha384 -tim_version 0x00000100 -key_id 0x00000003 -align 4096 -working " + self.bin_dir + " -out_file " + outGeneralName + ".bin")
            os.remove(self.bin_dir + "/tempsignature.bin")
            os.remove(self.bin_dir + "/tempfiletosign.bin")

        print('--------------------------------------------------------------------------')
        print('Stack Overflow Risk!')
        print('--------------------------------------------------------------------------')

        if self.compileAll == False:
            Color.prRed ("stack over limit risk in one function")
            Color.prYellow ("stack over limit risk in function call chain")

            # checkLimit = [func stk limit, main task stk size, mon task stk size, SYS mode stk size]
            LoaderItem = [{'Name' : 'IceLoader', 'checkLimit' : [512, 16384, 16384, 16384]},
                          {'Name' : 'SBL',       'checkLimit' : [512, 16384, 16384, 16384]}]

            # for compile all to check stack, out put folder must be classified
            if self.compileAll:
                    self.buildImageDir = self.out_dir

            for i in range(len(LoaderItem)):
                htmFile   = self.buildImageDir + '/Loader/bin/' + LoaderItem[i]['Name'] + '.htm'
                stackFile = self.buildImageDir + '/Loader/bin/' + LoaderItem[i]['Name'] + '.stack'
                txtFile   = self.buildImageDir + '/Loader/bin/' + LoaderItem[i]['Name'] + '.txt'
                lstFile   = self.buildImageDir + '/Loader/bin/' + LoaderItem[i]['Name'] + '.lst'
                os.system("python3 Build/genCallGraph.py " + htmFile +" "+ stackFile +" "+ str(LoaderItem[i]['checkLimit'][0]) +" "+ str(LoaderItem[i]['checkLimit'][1]) +" "+ str(LoaderItem[i]['checkLimit'][2]) +" "+ str(LoaderItem[i]['checkLimit'][3]) +" "+ txtFile +" "+ lstFile)

            if self.hidden_option != "Manufacture":
                for list in cpu_setting:
                    if list['enable'] == True:
                        htmFile   = self.buildImageDir + '/Cluster' + str(list['Id2Cluster']) + '/bin/' + 'Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.htm'
                        stackFile = self.buildImageDir + '/Cluster' + str(list['Id2Cluster']) + '/bin/' + 'Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.stack'
                        txtFile   = self.buildImageDir + '/Cluster' + str(list['Id2Cluster']) + '/bin/' + 'Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.txt'
                        lstFile   = self.buildImageDir + '/Cluster' + str(list['Id2Cluster']) + '/bin/' + 'Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.lst'
                        if str(list['Id2Cluster']) == '0':
                            checkLimit = [256, 3072, 1024, 1024] # checkLimit = [func stk limit, main task stk size, mon task stk size, SYS mode stk size]
                            os.system("python3 Build/genCallGraph.py " + htmFile +" "+ stackFile +" "+ str(checkLimit[0]) +" "+ str(checkLimit[1]) +" "+ str(checkLimit[2]) +" "+ str(checkLimit[3]) +" "+ txtFile +" "+ lstFile)
                        elif str(list['Id2Cluster']) == '1':
                            checkLimit = [256, 4096, 1024, 1024] # checkLimit = [func stk limit, main task stk size, mon task stk size, SYS mode stk size]
                            os.system("python3 Build/genCallGraph.py " + htmFile +" "+ stackFile +" "+ str(checkLimit[0]) +" "+ str(checkLimit[1]) +" "+ str(checkLimit[2]) +" "+ str(checkLimit[3]) +" "+ txtFile +" "+ lstFile)
                        elif  str(list['Id2Cluster']) == '2':
                            checkLimit = [256, 512, 512, 512] # checkLimit = [func stk limit, main task stk size, mon task stk size, SYS mode stk size]
                            os.system("python3 Build/genCallGraph.py " + htmFile +" "+ stackFile +" "+ str(checkLimit[0]) +" "+ str(checkLimit[1]) +" "+ str(checkLimit[2]) +" "+ str(checkLimit[3]) +" "+ txtFile +" "+ lstFile)
                        else:
                            print('cluster error when check stack')

        print('==========================================================================')
        print('--------------------------------------------------------------------------')
        print('Access RW data before __main risk!')
        print('--------------------------------------------------------------------------')

        for list in cpu_setting:
            if list['enable'] == True:
                lstFile = self.buildImageDir + '/Cluster' + str(list['Id2Cluster']) + '/bin/' + self.buildName + '_Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.lst'
                self.CheckObjectRef(lstFile)

        print('--------------------------------------------------------------------------')
        print('Loader version check')
        print('--------------------------------------------------------------------------')

        if (self.compileAll == True) or (self.releaseCompile == True) or (self.hidden_option == None) or (self.hidden_option == "Aging") or (self.hidden_option == "Manufacture"):
            if self.loaderVerCHK == True:
                self.LoadersSymCompare(generation, model)
        else:
            Color.prRed("Unexpect compile option, pass Loader Version Check.")

        print('--------------------------------------------------------------------------')
        print('Summary [%s %s] [%s]' % (model["Target"], model['FWName'], os.environ["_BUILD_"]))
        print('--------------------------------------------------------------------------')

        for list in cpu_setting:
            image = self.imageFile[int(list['CpuId'])]

            if list['enable'] == True:
                self.PrintSummary(str(image['LST']))

        print ((" %.2f Seconds ".center(72,'-')) % (time.time() - StartTime))

    def CompileAndLink(self, model):
        self.UartCpuId = '0'
        path = os.environ["PATH"]
        os.environ["PATH"]  = '/usr/local/ARMCompiler6.12/bin:'
        os.environ["PATH"] += path

        print('--------------------------------------------------------------------------')
        print('Build FCL Binary')
        print('--------------------------------------------------------------------------')

        retValue = os.system('make build_FclLib _CUSTOMER_='  + os.environ["_CUSTOMER_"] + \
                                  ' _TARGET_='    + os.environ["_TARGET_"]   + \
                                  ' SOC='         + os.environ["_SOC_"]      + \
                                  ' _SOC_NAME_='  + os.environ["_SOC_NAME_"] + \
                                  ' -f Build/Makefile.mak -j'+str(multiprocessing.cpu_count()))
        if retValue != 0:   return -1

        fcl_size = os.path.getsize(self.bin_dir + '/FclBin')
        fcl_size_limit = 128 * 1024
        if (fcl_size > fcl_size_limit):
            Color.prRed('----------FclBin size %d is over %d bytes----------' % (fcl_size, fcl_size_limit))
            self.BuildFail(ErrorCode.EcFclSizeOverLimit)

        print('--------------------------------------------------------------------------')
        print('Compile HAL Code')
        print('--------------------------------------------------------------------------')

        cpu_setting = self.cpu_setting_hash[self.generation_hash[self.selectGen]['ModelList'][self.modelType][self.dwpd].index(model)]
        list = cpu_setting[0]

        os.environ["_CPU_ID_"]      = str(list['CpuId'])
        os.environ["_ID2CLUSTER_"]  = str(list['Id2Cluster'])
        os.environ["_ID2CORE_"]     = str(list['Id2Core'])
        os.environ["_CPU_FUNC_"]    = str(list['func'])
        os.environ["_CPU_TYPE_"]    = str(list['CpuType'])

        retValue = os.system('make hal_lib _CUSTOMER_='  + os.environ["_CUSTOMER_"] + \
                                          ' _TARGET_='    + os.environ["_TARGET_"]   + \
                                          ' SOC='         + os.environ["_SOC_"]      + \
                                          ' _SOC_NAME_='  + os.environ["_SOC_NAME_"] + \
                                          #' _CPU_TYPE_='  + os.environ["_CPU_TYPE_"] + \

                                          ' -f Build/Makefile.mak -j'+str(multiprocessing.cpu_count()))
        if retValue != 0:   return -1

        print('--------------------------------------------------------------------------')
        print('Compile LOADER Firmware')
        print('--------------------------------------------------------------------------')

        retValue = os.system('make build_loader _CUSTOMER_='  + os.environ["_CUSTOMER_"]    + \
                                             ' _TARGET_='    + os.environ["_TARGET_"]      + \
                                             ' SOC='         + os.environ["_SOC_"]         + \
                                             ' _SOC_NAME_='  + os.environ["_SOC_NAME_"]    + \
                                             ' _CPU_FUNC_='   + os.environ["_CPU_FUNC_"]   + \
                                             ' _CPU_TYPE_='   + os.environ["_CPU_TYPE_"]   + \
                                             ' _FW_TYPE_='    + os.environ["_FW_TYPE_"]    + \
                                             ' -f Build/Makefile.mak -j'+str(multiprocessing.cpu_count()))
        if retValue != 0:   return -1

        if self.hidden_option == "Manufacture":
            return 0

        cpu_setting = self.cpu_setting_hash[self.generation_hash[self.selectGen]['ModelList'][self.modelType][self.dwpd].index(model)]

        loader_size = os.path.getsize(self.bin_dir + '/IceLoader.dfw')
        loader_size_limit = 128 * 1024
        if (loader_size > loader_size_limit):
            Color.prRed('----------Loader size %d is over %d bytes----------' % (loader_size, loader_size_limit))
            self.BuildFail(ErrorCode.EcLoaderSizeOverLimit)

        sbl_size = os.path.getsize(self.bin_dir + '/SBL.dfw')
        sbl_size_limit = 512 * 1024
        if (sbl_size > sbl_size_limit):
            Color.prRed('----------SBL size %d is over %d bytes----------' % (sbl_size, sbl_size_limit))
            self.BuildFail(ErrorCode.EcSBLSizeOverLimit)

        for list in cpu_setting:

            if list['enable'] == True:
                os.environ["_CPU_ID_"]      = str(list['CpuId'])
                os.environ["_ID2CLUSTER_"]  = str(list['Id2Cluster'])
                os.environ["_ID2CORE_"]     = str(list['Id2Core'])
                os.environ["_CPU_FUNC_"]    = str(list['func'])
                os.environ["_CPU_TYPE_"]    = str(list['CpuType'])

                print('--------------------------------------------------------------------------')
                print('Compile FUNC|%s CPU|%2d(C%1dC%1d) Firmware' % (str(list['func']), list['CpuId'], list['Id2Cluster'], list['Id2Core']))
                print('--------------------------------------------------------------------------')

                retValue = os.system('make build_one_Cpu _CUSTOMER_='    + os.environ["_CUSTOMER_"]   + \
                                                    ' _TARGET_='     + os.environ["_TARGET_"]     + \
                                                    ' SOC='          + os.environ["_SOC_"]        + \
                                                    ' _SOC_NAME_='   + os.environ["_SOC_NAME_"]   + \
                                                    ' _CPUID_='      + os.environ["_CPU_ID_"]     + \
                                                    ' _ID2CLUSTER_=' + os.environ["_ID2CLUSTER_"] + \
                                                    ' _ID2CORE_='    + os.environ["_ID2CORE_"]    + \
                                                    ' _CPU_FUNC_='   + os.environ["_CPU_FUNC_"]   + \
                                                    ' _CPU_TYPE_='   + os.environ["_CPU_TYPE_"]   + \

                                                    ' -f Build/Makefile.mak -j'+str(multiprocessing.cpu_count()))
                if retValue != 0:   return -1

        for list in cpu_setting:

            if list['enable'] == True:
                os.environ["_CPU_ID_"]      = str(list['CpuId'])
                os.environ["_ID2CLUSTER_"]  = str(list['Id2Cluster'])
                os.environ["_ID2CORE_"]     = str(list['Id2Core'])
                os.environ["_CPU_FUNC_"]    = str(list['func'])
                os.environ["_CPU_TYPE_"]    = str(list['CpuType'])

                print('--------------------------------------------------------------------------')
                print('Link FUNC|%s CPU|%2d(C%1dC%1d) Firmware' % (str(list['func']), list['CpuId'], list['Id2Cluster'], list['Id2Core']))
                print('--------------------------------------------------------------------------')

                retValue = os.system('make link_one_Cpu _CUSTOMER_='    + os.environ["_CUSTOMER_"]   + \
                                                   ' _TARGET_='     + os.environ["_TARGET_"]     + \
                                                   ' SOC='          + os.environ["_SOC_"]        + \
                                                   ' _SOC_NAME_='   + os.environ["_SOC_NAME_"]   + \
                                                   ' _CPUID_='      + os.environ["_CPU_ID_"]     + \
                                                   ' _ID2CLUSTER_=' + os.environ["_ID2CLUSTER_"] + \
                                                   ' _ID2CORE_='    + os.environ["_ID2CORE_"]    + \
                                                   ' _CPU_FUNC_='   + os.environ["_CPU_FUNC_"]   + \
                                                   ' _CPU_TYPE_='   + os.environ["_CPU_TYPE_"]   + \

                                                   ' -f Build/Makefile.mak -j'+str(multiprocessing.cpu_count()))
                if retValue != 0:   return -1
        return 0

    def CheckFWSize(self, model):
        FW_size_limit = 4 * 1024 * 1024
        FW_size = os.path.getsize(self.bin_dir + '/Main.dfw')
        if (FW_size > FW_size_limit):
            Color.prRed('----------FW size %d is over %d bytes----------' % (FW_size, FW_size_limit))
            return -1
        return 0

    def CheckAES_IceLoaderSize(self, model):
        AES_IceLoader_size_limit = 128 * 1024
        AES_IceLoader_size = os.path.getsize(self.bin_dir + '/1333_Standard_E2e_NAND_IceLoader.tim')
        if (AES_IceLoader_size > AES_IceLoader_size_limit):
            Color.prRed('----------AES IceLoader size %d is over %d bytes----------' % (AES_IceLoader_size, AES_IceLoader_size_limit))
            return -1
        return 0

    def SearchKeywordInFile(self, file, keyword):

        for line in open(file):
            if keyword in line:
                #print(line)
                return (line)

    def GetSubString(self, line, position, length):

        #print(line[position:position + length])
        subString = line[position:position + length]

        return subString

    def MakeImage(self, model, cpuSetting):

        if self.hidden_option == "Manufacture":
            return 0

        '''
        retValue = os.system('make MakeBinary _CUSTOMER_='  + os.environ["_CUSTOMER_"] + \
                                            ' _TARGET_='    + os.environ["_TARGET_"]   + \
                                            ' SOC='         + os.environ["_SOC_"]      + \
                                            ' _SOC_NAME_='  + os.environ["_SOC_NAME_"] + \

                                            ' -f Build/Makefile.mak')
        if retValue != 0:   return -1
        '''

        dfwStr = ''
        hexStr = ''

        for list in cpuSetting:
            image  = self.imageFile[list['CpuId']]
            dfwStr = dfwStr + ' ' + image['DFW']
            hexStr = hexStr + ' ' + image['HEX']

        image      = self.imageFile[0]
        searchFile = image['LST']
        fwInfoHex  = self.buildImageDir + '/Cluster0/bin/Cluster0_Core0/FW_INFO_DATA'
        searchStr  = self.SearchKeywordInFile(searchFile, "Image Entry point")
        exeAddr    = self.GetSubString(searchStr, 22, 10)
        throwAddr  = str(0xFF000000)
        mainFwDir  = self.bin_dir +'/Main.dfw'
        soc        = str(self.generation_hash[self.selectGen]['SoC'])
        SocRev     = str(os.environ["_SOC_REV_STR_"])

        if soc == '1333':
            platformID = 29
        elif soc == '1331':
            platformID = 28

        os.system('python Build/MvTool.py' + \
                  ' -c0'                   + \
                  ' -i2'                   + \
                  ' -a512'                 + \
                  ' -s32'                  + \
                  ' -t' + throwAddr        + \
                  ' -q'                    + \
                  ' -e' + str(exeAddr)     + \
                  ' '   + hexStr           + \
                  ' '   + fwInfoHex        + \
                  ' '   + str(platformID)  + \
                  ' '   + mainFwDir        + \
                  ' '   + soc              + \
                  ' '   + SocRev)

        '''
        Add FW Sign Feature
        os.system('python Build/sign_tool/MvSign.py ${_MVSIGN_DBG_} ${_MVSIGN_DBL_L_} -w${MVSIGN_WRK_DIR} -m${_MVSIGN_FORMAT_} -t${_CRYPTO_TOKEN_} -a512 $@ $(_PRIVATE_KEY_)')
        '''

        '''
        # Make Binary
        print('--------------------------------------------------------------------------')
        print('Create BOOT and MAIN Firmware')
        print('--------------------------------------------------------------------------')

        if (self.hidden_option == "uart" or self.hidden_option == "pcie"):
            if os.path.isfile(self.out_dir+'/bin/CPU_HOST.hex'):
                if (self.hidden_option == "uart"):
                    os.system('python Build/mvtool.py -c'+self.UartCpuId+' -a32 -b1 -s32 _out/bin/CPU_HOST.hex _out/bin/CPU_HOST.dfw')
                elif (self.hidden_option == "pcie"):
                    os.system('python Build/mvtool.py -c'+self.UartCpuId+' -a512 -b1 -s32 _out/bin/CPU_HOST.hex _out/bin/CPU_HOST.dfw')
        else:
            os.system('python Build/mvtool.py -c0 -a4096 -b1 -s32 -d'+self.bootCodeAddr+' -e'+self.bootCodeAddr+' _out/bin/CPU_BOOT.hex _out/bin/CPU_BOOT.dfw')
            retValue = self.CheckBinarySize(self.out_dir+'/bin/CPU_BOOT.dfw', self.maxBootCodeSize, "Boot Code")
            if retValue != 0:   return -1

            if os.path.isfile(self.out_dir+'/bin/'+os.environ["_CPUID0_TO_CPUNAME_"]+'.hex'):
                os.system('python Build/mvtool.py -c0 -a32 -b0 -s32 _out/bin/'+os.environ["_CPUID0_TO_CPUNAME_"]+'.hex _out/bin/'+os.environ["_CPUID0_TO_CPUNAME_"]+'.dfw')

            if os.path.isfile(self.out_dir+'/bin/'+os.environ["_CPUID1_TO_CPUNAME_"]+'.hex'):
               os.system('python Build/mvtool.py -c1 -a32 -b0 -s32 _out/bin/'+os.environ["_CPUID1_TO_CPUNAME_"]+'.hex _out/bin/'+os.environ["_CPUID1_TO_CPUNAME_"]+'.dfw')

            if os.path.isfile(self.out_dir+'/bin/'+os.environ["_CPUID2_TO_CPUNAME_"]+'.hex'):
                os.system('python Build/mvtool.py -c2 -a32 -b0 -s32 _out/bin/'+os.environ["_CPUID2_TO_CPUNAME_"]+'.hex _out/bin/'+os.environ["_CPUID2_TO_CPUNAME_"]+'.dfw')

            if os.path.isfile(self.out_dir+'/bin/'+os.environ["_CPUID3_TO_CPUNAME_"]+'.hex'):
                os.system('python Build/mvtool.py -c3 -a32 -b0 -s32 _out/bin/'+os.environ["_CPUID3_TO_CPUNAME_"]+'.hex _out/bin/'+os.environ["_CPUID3_TO_CPUNAME_"]+'.dfw')

        os.system('python Build/mvcopy.py _out/bin/CPU_HOST.dfw _out/bin/CPU_CORE.dfw _out/bin/CPU_MEDIA.dfw _out/bin/CPU_EXTRA.dfw _out/bin/firmware.dfw')
        '''

        '''
        retValue = self.CheckBinarySize(self.out_dir+'/bin/firmware.dfw', self.maxMainCodeSize, "Main Code")
        if retValue != 0:   return -1

        if (self.hidden_option == "uart" or self.hidden_option == "pcie"):
            os.system('python Build/mvcopy.py _out/bin/firmware.dfw _out/bin/FW_IMG.dfw')
        else:
            if (model['FWSign'] == 'RSA2'): #SecureBoot
                if (sys.version_info < (3, 0)):
                    import bootsign_py27 as bootsign
                else:
                    import bootsign_py36 as bootsign
                bootsign.Sign(self.out_dir+'/bin/CPU_BOOT.dfw', self.out_dir+'/bin/secboot.dfw', 0x00, 1)

                retValue = self.CheckBinarySize(self.out_dir+'/bin/secboot.dfw', self.maxBootCodeSize, "Boot Code")
                if retValue != 0:   return -1

                os.system('python Build/mvcopy.py _out/bin/secboot.dfw _out/bin/firmware.dfw _out/bin/FW_IMG.dfw')
            else:
                os.system('python Build/mvcopy.py _out/bin/CPU_BOOT.dfw _out/bin/firmware.dfw _out/bin/FW_IMG.dfw')

            self.AppendSsdBin(self.out_dir+'/bin/FW_IMG.dfw', model)

            if (model['OPROM'] != 'NONE'):
                self.CheckBinarySize(self.oprom_dir + os.environ["_GENERATION_"] +'_OPROM.bin', self.maxMainCodeSize, "OPROM Code")
                self.DataPadding(self.out_dir+'/bin/FW_IMG.dfw', self.out_dir+'/bin/FW_IMG.dfw', 0, 0, "OPROM")

            self.AppendFirmwareHeader(self.out_dir+'/bin/FW_IMG.dfw', model)
            self.DataPadding(self.out_dir+'/bin/FW_IMG.dfw', self.out_dir+'/bin/FW_IMG.dfw', 4096, (self.maxBootCodeSize + self.maxMainCodeSize) - 4, "CRC")

            if (model['FWSign'] != 'NONE'):
                if (sys.version_info < (3, 0)):
                    import FwSign_py27 as FwSign
                else:
                    import FwSign_py36 as FwSign
                FwSign.Sign(self.out_dir+'/bin/FW_IMG.dfw', self.out_dir+'/bin/FW_IMG.dfw', model['FWSign'], 1)

        os.system('python Build/mvcopy.py _out/bin/FW_IMG.dfw Bin/'+self.bin_prefix+'.bin')
        os.system('python Build/mvcopy.py _out/bin/FW_IMG.dfw Bin/'+self.bin_prefix+'_'+self.model_label+'_'+self.bin_postfix+'.bin')
        '''

        return 0

    def SelectGeneration(self, generation_hash):
        print('==== Generation List ============')
        print('Index  Generation  CodeName')
        print('---------------------------------')

        for list in generation_hash:
            print ('%2d)    %-10s  %-12s' % (generation_hash.index(list), list['Label'], list['CodeName']))

        if len(generation_hash) > 1:
            if (sys.version_info < (3, 0)):
                index = raw_input('>[0]') or "0"
            else:
                index = input('>[0]') or "0"

            if index.isdigit() == False or int(index) >= len(generation_hash):
                self.BuildFail(ErrorCode.EcGenerationError)

            self.selectGen = int(index)
            return generation_hash[int(index)]
        else:
            self.selectGen = 0
            return generation_hash[0]

    def SelectModel(self, model_hash):
        print('=================== Model List ===================')
        print('Index  %-12s %-12s %-12s %-12s %-12s %-12s %-8s %-20s %-12s %-12s %-12s %-12s %-12s' % (   \
                                                'Target',                               \
                                                'Customer',                             \
                                                'DrvCapacity',                          \
                                                'Board_Type',                           \
                                                'DRAM_Vender',                          \
                                                'DRAM_Type',                            \
                                                'TCG',                                  \
                                                'Nand',                                 \
                                                'NAND_TYPE',                            \
                                                'FWType',                               \
                                                'FWName',                               \
                                                'DWPD',                                 \
                                                'Model_Name'))
        print('--------------------------------------------------')

        for list in model_hash:
            print ('%2d)    %-12s %-12s %-12s %-12s %7s      %-12s %-8s %-20s %-12s %-12s %-12s %-12s %-12s' % (  \
                                                      model_hash.index(list),                   \
                                                      list['Target'],                           \
                                                      list['Customer'],                         \
                                                      list['DrvCapacity'],                      \
                                                      list['Board_Type'],                       \
                                                      list['DRAM_Vender'],                      \
                                                      list['DRAM_Type'],                        \
                                                      list['TCG'],                              \
                                                      list['Nand'],                             \
                                                      list['NAND_TYPE'],                        \
                                                      list['FWType'],                           \
                                                      list['FWName'],                           \
                                                      list['DWPD'],                             \
                                                      list['Model_Name']))


        if (sys.version_info < (3, 0)):
            index = raw_input('>[0]') or "0"
        else:
            index = input('>[0]') or "0"

        if index.isdigit() == False or int(index) >= len(model_hash):
            self.BuildFail(ErrorCode.EcModelError)

        self.selectModel = int(index)

        return model_hash[int(index)]

    def SelectDAT(self, model):
        if len(self.DAT_CONFIG) > 1 and (model['Nand'] == "TSB_BICS6_CTLC_1024G" or model['Nand'] == "TSB_BICS5_ETLC_512G"):
            print('=================== DAT Config ===================')
            print('Index  %-12s ' % ('Placement Mode'))

            for i, dat in enumerate(self.DAT_CONFIG):
                print("%d)     %s -->  %s" % (i, dat['Type'], dat['Mode']))

            if (sys.version_info < (3, 0)):
                index_DAT = raw_input('>[0]') or "0"
            else:
                index_DAT = input('>[0]') or "0"

            if index_DAT.isdigit() == False or int(index_DAT) >= len(self.DAT_CONFIG):
                self.BuildFail(ErrorCode.EcModelError)
        else:
            index_DAT = 0
        return int(index_DAT)

    def SelectOpRatio(self):
        print('=================== SSD OVER PROVISION RATIO ===================')
        print('Index  %-12s ' % ('OP RATIO'))
        for idx, type in enumerate(self.OP_RATIO):
            print("%d)     %s" % (idx, type))
        if (sys.version_info < (3, 0)):
            index = raw_input('>[0]') or "0"
        else:
            index = input('>[0]') or "0"
        if index.isdigit() == False or int(index) >= len(self.OP_RATIO):
            self.BuildFail(ErrorCode.EcModelError)
        return int(index)

    def SelectCompany(self, model):
        if model.find(ModelName.Prefix['SSSTC']) != -1:
            return ModelName.Prefix['SSSTC']
        elif model.find(ModelName.Prefix['KIOXIA']) != -1:
            return ModelName.Prefix['KIOXIA']
        elif model.find(ModelName.Prefix['LITEON']) != -1:
            return ModelName.Prefix['LITEON']
        #elif model.find(ModelName.Prefix['MARVEL']) != -1:
        #    return ModelName.Prefix['MARVEL']
        else:
            self.BuildFail(ErrorCode.EcCompanyError)

    def QuerySourceRevision(self):
        if os.path.isdir('./.git'):
            if platform.system() == 'Windows':
                file = open('.git/HEAD', 'r')
                line = file.readline().rstrip('\n')
                match = re.split('ref: refs/heads/', line)
                file.close()

                file = open('.git/refs/heads/'+match[1], 'r')
                self.revision = file.read(8).upper()
                file.close()

            elif platform.system() == 'Linux':
                self.revision = (subprocess.check_output( 'git rev-parse HEAD', shell = True ).rstrip())[0:6].decode("utf-8")

        print ('Source Revision:' + str(self.revision))

        os.environ['_SRC_REV_'] = str(self.revision)

    def sectionReplace(self, filePath, sectionName, replaceStr):
        replaceEn  = False
        content = ''
        with open(filePath, 'r') as f:
            for line in f:
                section = re.match('\/\*\s+BuildCommon section start:\s+(\w+)\s+', line)
                if section:
                    if sectionName == section.group(1):
                        replaceEn = True
                        content = content + line
                section = re.match('\/\*\s+BuildCommon section end:\s+(\w+)\s+', line)
                if section:
                    if sectionName == section.group(1):
                        replaceEn = False
                        content = content + replaceStr

                if replaceEn == False:
                    content = content + line
        with open(filePath, 'w') as f:
            f.write(content)


    def CalculateCpuNum(self, model, generation, cpuSetting):

        cpuNumID    = 0
        cpuNumFe    = 0
        cpuNumBe    = 0
        cpuNumEx    = 0

        cpuNumR8    = 0
        cpuNumM7    = 0

        cpuNumHost  = 0
        cpuNumData  = 0
        cpuNumMedi  = 0
        cpuNumAdmi  = 0
        cpuNumExtr  = 0
        cpuNumFtl   = 0

        cpuEnable  = 0

        self.imageFile = []

        cpuFuncContext = ""
        for list in cpuSetting:
            self.imageFile.append({'DFW' : '' , 'HEX' : '' , 'LST': ''})

            image = self.imageFile[list['CpuId']]

            image['DFW'] = self.buildImageDir +'/Cluster' + str(list['Id2Cluster']) + '/bin/' + 'Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.dfw'
            image['HEX'] = self.buildImageDir +'/Cluster' + str(list['Id2Cluster']) + '/bin/' + 'Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.hex'
            image['LST'] = self.buildImageDir +'/Cluster' + str(list['Id2Cluster']) + '/bin/' + 'Cluster' + str(list['Id2Cluster']) + '_Core' + str(list['Id2Core']) + '.lst'

            if list['enable'] == True:
                cpuEnable = (cpuEnable | (1 << list['CpuId']))

                if list['Id2Cluster'] == 0:
                    cpuNumFe = cpuNumFe + 1

                elif list['Id2Cluster'] == 1:
                    cpuNumBe = cpuNumBe + 1

                else:
                    cpuNumEx = cpuNumEx + 1

                if list['CpuType'] == 'R8':
                    cpuNumR8 = cpuNumR8 + 1
                else:
                    cpuNumM7 = cpuNumM7 + 1

                if "HOST" in list['func']:
                    cpuNumHost = cpuNumHost + 1
                elif "DATA" in list['func']:
                    cpuNumData = cpuNumData + 1

                elif "MEDIA" in list['func']:
                    cpuNumMedi = cpuNumMedi + 1

                elif "ADMIN" in list['func']:
                    cpuNumAdmi = cpuNumAdmi + 1

                elif "EXTRA" in list['func']:
                    cpuNumExtr = cpuNumExtr + 1

                elif "LPFTL" in list['func']:
                    cpuNumFtl  = cpuNumFtl + 1

            cpuFuncContext = cpuFuncContext + '#define {:<32}    {:d}\n'.format("CPU_FUNC_" + list['func'], cpuNumID)
            cpuNumID = cpuNumID + 1

        self.sectionReplace('Share/Inc/BuildCommon.h' ,"CPU_FUNCTION", cpuFuncContext);

        os.environ["_FE_CORES_"]         = str(cpuNumFe)
        os.environ["_BE_CORES_"]         = str(cpuNumBe)
        os.environ["_EX_CORES_"]         = str(cpuNumEx)
        os.environ["_R8_CORES_"]         = str(cpuNumR8)
        os.environ["_M7_CORES_"]         = str(cpuNumM7)
        os.environ["_HOST_CORES_"]       = str(cpuNumHost)
        os.environ["_DATA_CORES_"]       = str(cpuNumData)
        os.environ["_MEDI_CORES_"]       = str(cpuNumMedi)
        os.environ["_ADMI_CORES_"]       = str(cpuNumAdmi)
        os.environ["_EXTR_CORES_"]       = str(cpuNumExtr)
        os.environ["_FTL_CORES_"]        = str(cpuNumFtl)
        os.environ["_CPU_ENABLE_MASK_"]  = str(cpuEnable)

    def FindBootCodeAddress(self):
        '''pattern = re.compile(r"^#define\s+BOOT_ITCM_ADDR\s+(\w+)")
        for i, line in enumerate(open('Hal/'+os.environ["_SOC_"]+'/MemoryMap.h', 'r')):
            match = re.match(pattern, line)
            if match:
                self.bootCodeAddr = match.group(1)
                break'''
        self.bootCodeAddr         = str(0x1B200100)
        os.environ['_BOOT_ADDR_'] = self.bootCodeAddr

        return self.bootCodeAddr

    def AppendFirmwareHeader(self, src, model):
        if os.path.isfile('Share/Apl/Boot/LoadFw.h'):
            file = open('Share/Apl/Boot/LoadFw.h', 'r')
            lineFW = file.read().splitlines()
            file.close()

            for line in lineFW:
                match = re.match(r"^//BOOT_OFFSET"+"\s+(\w+)", line)
                if match:
                    self.bootCodeOffset = int(match.group(1), 16)

                match = re.match(r"^//MAIN_OFFSET"+"\s+(\w+)", line)
                if match:
                    self.mainCodeOffset = int(match.group(1), 16)

                match = re.match(r"^//OPROM_OFFSET"+"\s+(\w+)", line)
                if match:
                    self.opRomCodeOffset = int(match.group(1), 16)

                match = re.match(r"^//HEAD_OFFSET"+"\s+(\w+)", line)
                if match:
                    self.HeadOffset = int(match.group(1), 16)

                match = re.match(r"^//MANAGER_OFFSET"+"\s+(\w+)", line)
                if match:
                    self.ManagerOffset = int(match.group(1), 16)
        else:
            self.BuildFail(ErrorCode.EcLoadFirmwareNotFound)

        section_hash    = []
        section_hash.append(    {'Tag':'FWHD', 'Offset': self.HeadOffset,       'Size': self.mainHeadSize,                       'Update':1})
        section_hash.append(    {'Tag':'BOOT', 'Offset': self.bootCodeOffset,   'Size': self.bootCodeSize,                       'Update':1})
        section_hash.append(    {'Tag':'FWMN', 'Offset': self.mainCodeOffset,   'Size': self.mainCodeSize + self.ssdBinSize,     'Update':1})
        section_hash.append(    {'Tag':'OPRM', 'Offset': self.opRomCodeOffset,  'Size': self.opRomCodeSize,                      'Update':1 if model['OPROM'] != 'NONE' else 0})
        section_hash.append(    {'Tag':'FWMG', 'Offset': self.ManagerOffset,    'Size': self.ManagerSize,                        'Update':0})

        cssOffset = 1024

        headerData = bytearray(4096)

        if model['FWSign'] != 'NONE':
            headerData[ 0: 4] = [0x6E, 0x76, 0x6D, 0x00]         #Module Type, 'nvm'
            headerData[ 4: 8] = pack("<I", cssOffset)            #CSS Size
            headerData[12:16] = [0x45, 0x50, 0x33, 0x00]         #Module ID, 'EP3'

            headerData[16:20] = [0x4C, 0x54, 0x4E, 0x00]         #Module Vendor, 'LTN'
            headerData[20:24] = [0x01, 0x00, 0x00, 0x00]         #SVN / Date
            headerData[24:28] = [0xFF, 0xFF, 0xFF, 0xFF]         #Module Size

        # Section Summary
        offset = cssOffset

        ### Section Header ###
        # Tag
        headerData[offset      : offset +  4] = map(ord, 'FWHD')
        # Version
        headerData[offset + 4  : offset +  6] = bytearray(unpack("2B", pack("H", 2)))
        # section count
        headerData[offset + 6]                = int(len(section_hash))
        # Reference Address
        headerData[offset + 7]                = int(self.LoadfwReferPY)
        # Fw Name
        '''
        headerData[offset + 8 : offset + 16] = bytearray([0x20] * 8)
        if len(model['FWName']) <= 8:
            headerData[offset + 8 : offset + 8 + len(model['FWName'])] = map(ord, model['FWName'])
        else:
            self.BuildFail(ErrorCode.EcFWNameError)
        '''
        headerData[offset + 8  : offset + 15] = map(ord, model['FWName'])
        # Find and append vendor, NAND number
        if os.path.isfile('Build/BuildCommon.h'):
            file = open('Build/BuildCommon.h', 'r')

            lines = file.read().splitlines()
            file.close()
            headerOffset = 0

            for line in lines:
                match = re.match(r"^#define FWHD_OFFSET_CHECK_START"+"\s+(\w+)", line)
                if match:
                    headerOffset = int(match.group(1))

                match = re.match(r"^#define DRAM_"+model['DRAM']+"\s+(\w+)", line)
                if match:
                    headerData[offset + headerOffset] = int(match.group(1), 16)

                match = re.match(r"^#define VENDOR_"+model['Vendor']+"\s+(\d+)", line)
                if match:
                    headerData[offset + headerOffset + 1] = int(match.group(1))

                match = re.match(r"^#define NAND_"+model['Nand']+"\s+(\w+)", line)
                if match:
                    headerData[offset + headerOffset + 2]  = int(match.group(1), 16)

                match = re.match(r"^#define TCG_"+model['TCG']+"\s+(\d+)", line)
                if match:
                    if model['TCG'] != 'NONE':
                        headerData[offset + headerOffset + 5] = int(self.securityVersion)
                    headerData[offset + headerOffset + 3] = int(match.group(1))

                match = re.match(r"^#define SOC_"+os.environ['_SOC_']+"\s+(\d+)", line)
                if match:
                    headerData[offset + headerOffset + 4] = int(match.group(1))

                match = re.match(r"^#define NOR_"+model['NOR']+"\s+(\d+)", line)
                if match:
                    headerData[offset + headerOffset + 6] = int(match.group(1))

                match = re.match(r"^#define PLP_"+model['PLP']+"\s+(\d+)", line)
                if match:
                    headerData[offset + headerOffset + 7] = int(match.group(1))

                match = re.match(r"^#define LAA_"+model['LAASize']+"\s+(\d+)", line)
                if match:
                    headerData[offset + headerOffset + 8] = int(match.group(1))

                match = re.match(r"^#define IF_"+model['NandIF']+"\s+(\d+)", line)
                if match:
                    headerData[offset + headerOffset + 9] = int(match.group(1))

                match = re.match(r"^#define CUSTOMER_"+model['Customer']+"\s+(\d+)", line)
                if match:
                    headerData[offset + headerOffset + 10] = int(match.group(1))
        else:
            self.BuildFail(ErrorCode.EcBuildCommonNotFound)

        # Fw OTF Version
        #headerData[offset + 28] = int(self.otfVersion)

        # Reference Address
        #headerData[offset + 29] = int(self.znsVersion)

        # Append each section info
        for section in section_hash:
            offset = cssOffset + 16 * (section_hash.index(section) + 2)
            headerData[offset     : offset +  4] = map(ord, section['Tag'])
            headerData[offset + 4 : offset +  8] = bytearray(unpack("4B", pack("I",section['Offset'])))
            headerData[offset + 8 : offset + 12] = bytearray(unpack("4B", pack("I",section['Size'])))
            headerData[offset + 12: offset + 16] = bytearray(unpack("4B", pack("I",section['Update'])))

        '''
        for segment in segment_hash:
            offset = segOffset + 16 * (segment_hash.index(segment))
            headerData[offset     : offset +  4] = map(ord, segment['Tag'])
            headerData[offset + 4 : offset +  8] = bytearray(unpack("4B", pack("I",segment['DestAddr'])))
            headerData[offset + 8 : offset + 12] = bytearray(unpack("4B", pack("I",segment['SrcAddr'])))
            headerData[offset + 12: offset + 16] = bytearray(unpack("4B", pack("I",segment['Size'])))
        '''

        file = open(src, "rb+")
        fwData = bytearray(file.read())

        headerData += fwData

        file.seek(0)
        file.write(headerData)
        file.close()

    def AppendSsdBin(self, src ,model):
        month_str = ['Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', 'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec']

        SsdBinFmt       = { 'Tag'           :'SsdBinTagNVMe',
                            'SubRevision'   :model['FWRevSub'],
                            'ModelName'     :model['ModelName'].replace('#', '$'),
                            'FWRevision'    :model['FWName'].replace('#', '$'),
                            'OEMFWRevision' :model['FWName'].replace('#', '$')}

        SsdBinOffset    = { 'Tag'           :0,
                            'SubRevision'   :15,
                            'ModelName'     :16,
                            'FWRevision'    :56,
                            'OEMFWRevision' :64,
                            'Date'          :72,
                            'Capacity'      :84}

        file = open(src, "rb+")
        data = bytearray(file.read())

        ssdBinData = bytearray(self.ssdBinSize)

        ssdBinData[SsdBinOffset['Tag']            :SsdBinOffset['Tag']           + len(SsdBinFmt['Tag'])]           = map(ord, SsdBinFmt['Tag'])
        ssdBinData[SsdBinOffset['SubRevision']    :SsdBinOffset['SubRevision']   + len(SsdBinFmt['SubRevision'])]   = map(ord, SsdBinFmt['SubRevision'])
        ssdBinData[SsdBinOffset['ModelName']      :SsdBinOffset['ModelName']     + len(SsdBinFmt['ModelName'])]     = map(ord, SsdBinFmt['ModelName'])
        ssdBinData[SsdBinOffset['FWRevision']     :SsdBinOffset['FWRevision']    + len(SsdBinFmt['FWRevision'])]    = map(ord, SsdBinFmt['FWRevision'])
        ssdBinData[SsdBinOffset['OEMFWRevision']  :SsdBinOffset['OEMFWRevision'] + len(SsdBinFmt['OEMFWRevision'])] = map(ord, SsdBinFmt['OEMFWRevision'])

        date = datetime.datetime.now()

        ssdBinData[SsdBinOffset['Date']    :SsdBinOffset['Date'] + 3]  = map(ord, month_str[date.month - 1])
        ssdBinData[SsdBinOffset['Date'] + 4:SsdBinOffset['Date'] + 6]  = map(ord, str(date.day).zfill(2))
        ssdBinData[SsdBinOffset['Date'] + 7:SsdBinOffset['Date'] + 11] = map(ord, str(date.year))

        size_list = model['Capacity'].split(' ')

        for size in size_list:
            ssdBinData[SsdBinOffset['Capacity'] + size_list.index(size) * 2  :SsdBinOffset['Capacity'] + (size_list.index(size) + 1) * 2] = unpack("2B", pack("H", int(size)))

        if len(ssdBinData) > self.ssdBinSize:
            self.BuildFail(ErrorCode.EcSsdBinSizeOverflow)

        data += ssdBinData

        file.seek(0)
        file.write(data)
        file.close()

    def DataPadding(self, src, dest, align, limitSize, option):
        file = open(src, "rb")
        data = bytearray(file.read())
        file.close()

        if (option == "CRC"):
            currBinSize  = len(data)

            if (currBinSize > limitSize):
                print("Error FW Size [%d] Max Size[%d]" % (currBinSize, limitSize))
                self.BuildFail(ErrorCode.EcBinSizeOverflow)

            padSize = (align - 4 - currBinSize % align) % align

            if padSize:
                data += bytearray([0xFF] * padSize)

            if self.FWSign == 'NONE':
                crcValue = (binascii.crc32(data) & 0xFFFFFFFF)
            else:
                crcValue = (binascii.crc32(data[1024:len(data)]) & 0xFFFFFFFF)
                #crcValue = (binascii.crc32(data[0x700:len(data)]) & 0xFFFFFFFF)

            data += bytearray(unpack("4B", pack("I",crcValue)))

        elif (option == "TAG"):
            data = bytearray([0xFF] * self.mainCodeTagSize) + data

        elif (option == "OPROM"):
            file = open(self.oprom_dir + os.environ["_OPROM_"] +'_OPROM.bin', "rb")
            data += bytearray(file.read())
            file.close()

        elif (option == "SignPolicy"):
            Color.prYellow('--------------------------------------------------------------------------')
            Color.prYellow('WIP DONT USE IT[CheckCode]')
            Color.prYellow('--------------------------------------------------------------------------')
            sys.exit(1)
            # Remove SignPolicy tag, but still keep checksum information.

            '''
            if os.environ["_SIGNPOLICY_"] != 'Debug':
                data[-16:-5] = ('S', 'I', 'G', 'N', 'P', 'O', 'L', 'I', 'C', 'Y', 00)
                if (os.environ["_SIGNPOLICY_"] == 'Release'):
                    data[-5] = 01;
                elif (os.environ["_SIGNPOLICY_"] == 'Development'):
                    data[-5] = 02;
                else:
                    data[-5] = 00;
            '''

            data[-4:] = ()
            sum32 = 0
            for index in range(0, len(data), 4):
                sum32 = sum32 + struct.unpack('<I', data[index:index + 4])[0]
            chkSum = sum32 & 0xFFFFFFFF
            data += bytearray(struct.pack('<I', chkSum))

        file = open(dest, "wb")
        file.write(data)
        file.close()

    def CheckHostId(self, option):
        if platform.system() == 'Linux':
            if option == 'modify':
                find = False
                adapterList = []

                # Find the target mac address from ARMLMD_LICENSE_FILE
                if 'ARMLMD_LICENSE_FILE' in os.environ:
                    licFile = os.environ['ARMLMD_LICENSE_FILE']
                    macSize = 12
                    with open(licFile, 'r') as fp:
                        line = fp.readline()
                        while line:
                            m = re.search("HOSTID=([0-9a-fA-F]+)", line)
                            if m and m.group(1) and len(m.group(1)) == macSize:
                                tmp = list(m.group(1))
                                for idx in range(macSize-2, 0, -2):
                                    tmp.insert(idx, ':')
                                self.licMacAddr = "".join(tmp)
                                #print('Got target mac addr (%s) from license' % (self.licMacAddr))
                                break
                            line = fp.readline()
                else:
                    print ("[WARN] You Dont Have ARMLMD_LICENSE_FILE: Use Default Mac ID")

                for net in os.listdir("/sys/class/net"):
                    file = open('/sys/class/net/'+net+'/address', 'r')
                    macaddr = file.read().rstrip()
                    file.close()

                    if re.search('bluetooth', os.path.realpath('/sys/class/net/'+net)):
                        continue

                    if re.search('pci', os.path.realpath('/sys/class/net/'+net)):
                        adapterList.append({'name':net, 'mac':macaddr})

                        if macaddr == self.licMacAddr:
                            find = True
                            break

                if find == False:
                    for adapter in adapterList:
                        print ('[%s:%s]' % (adapter['name'], adapter['mac']))

                        if os.system('sudo ifconfig '+adapter['name']+' hw ether ' + self.licMacAddr) == 0:
                            self.backAdapter = adapter
                            find = True
                            break

                    if find == False:
                        print('No Available Adapter Mac Addr Free')
                        self.BuildFail(ErrorCode.EcNoAvailableMac)

            elif option == 'restore':
                if self.backAdapter != None:
                    os.system('sudo ifconfig '+self.backAdapter['name']+' hw ether '+self.backAdapter['mac'])
    '''
    def CheckStackSize(self, chksec, src, dest, stack_limit, depth_limit, depth_limit_Mon, sys_stack_limit):
        if os.path.isfile(src):
            # pattern_func    = re.compile(r"\<\/a\>(\w+)\<\/STRONG\> \((Thumb|ARM), (\d+) bytes, Stack size (\d+) bytes, (\w+\.o)\((\w+)")
            pattern_func    = re.compile(r"\<\/a\>(\w+)\<\/STRONG\> \((Thumb|ARM), (\d+) bytes, Stack size (\d+) bytes, (\w+\.o)\((\w+|\.text\.\w+)\)")
            pattern_depth   = re.compile(r"\<BR\>\<BR\>\[Stack\]\<UL\>\<LI\>Max Depth = (\d+)")
            pattern_callby1 = re.compile(r"\<BR\>\[Called By\]\<UL\>\<LI\>\<a href=\"#\[\w+\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;HalSys_OneTimeInit")
            pattern_callby2 = re.compile(r"\<LI>\<a href=\"#\[\w+\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;HalSys_OneTimeInit")
            pattern_callby_main1 = re.compile(r"\<LI>\<a href=\"#\[\w+\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;main")
            pattern_callby_main2 = re.compile(r"\<LI>\<a href=\"#\[\w+\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;main \(via BLX\)")
            func        = None
            func_list   = []
            object_list = []
            sys_list    = []

            findMaxDepth = 0 # flag to search depth imformation in next line when function name is finded
            findCallByMain = 0
            monTaskExist = 0

            for i, line in enumerate(open(src, "r")):
                if findMaxDepth == 1:
                    depthMatch = re.search(pattern_depth, line)
                    findMaxDepth = 0
                    if depthMatch:
                        func.append(int(depthMatch.group(1)))
                    else:
                        func.append(0)

                if findCallByMain == 1:
                    callByMatch = re.search(pattern_callby_main1, line)
                    if callByMatch: # find the function call by main
                        callByMatch = re.search(pattern_callby_main2, line)
                        if callByMatch == None: # exclude the function call by main (vaiBLX)
                            func.append(1)
                            findCallByMain = 0
                            # print(func) # check call by main fuction list

                match = re.search(pattern_func, line)
                if match:
                    if func != None:
                        if len(func) == 7:
                            func.append(0)
                        func_list.append(func) # refill last func array before regist now one
                        # func[functionName(0), armSection(1), codeSize(2), stackSize(3), objectName(4), codeSection(5), maxStackDepth(6), callByMain(7)]

                    # func format [function name(0), arm section(1), code size(2), stack size(3), object name(4), code section(5), max stack depth(6)]
                    func = [match.group(1), match.group(2), int(match.group(3)), int(match.group(4)), match.group(5), match.group(6)]
                    findMaxDepth = 1 # set flag to check next line : max depth
                    findCallByMain = 1 # set flag to check call by main, improve compiling performance

                    if chksec:
                        match = re.match(pattern_callby1, line)
                        if match:
                            sys_list.append(func[4])

                        match = re.match(pattern_callby2, line)
                        if match:
                            sys_list.append(func[4])

            sys_list = set(sys_list)

            func_list.sort(key=itemgetter(0), reverse=True)

            # print out fucntion name if code size or stack size over limit
            outFile = open(dest, "w")
            index = 0
            for func in func_list:
                if (func[0][0:3] == 'Mon') | (func[0] == 'Data0Mon_StartTask') | (func[0] == 'LutMon_StartTask') | (func[0] == 'Data1Mon_StartTask') | (func[0] == 'MediaMon_StartTask'):
                    depth_limit_check = depth_limit_Mon
                    monTaskExist = 1
                elif func[7] == 1:
                    depth_limit_check = sys_stack_limit
                else:
                    depth_limit_check = depth_limit

                #check if overlimit of stack per function
                if func[3] > stack_limit:
                    if index == 0:
                        print (dest+':')

                    index = index + 1
                    Color.prRed ("  (%d) %35s => Stack: %4s Bytes, warning %4s" % (index, func[0].rjust(35,'-'), func[3], stack_limit))

                #check if depth exceed limit
                if func[6] > int(depth_limit_check * 0.8):
                    if index == 0:
                        print (dest+':')

                    index = index + 1
                    Color.prYellow ("  (%d) %35s => MaxDepth: %4s Bytes, warning: %4s, limit: %4s" % (index, func[0].rjust(35,'-'), func[6], int(depth_limit_check * 0.8), depth_limit_check))

                outFile.write("[%40s] => Code Size(%5s): %4s Bytes, Stack Size: %3s Bytes Max Stack Depth: %4s Bytes (%s)\n" % (func[0], func[1], func[2], func[3], func[6], func[5]))

                obj = None
                for old_obj in object_list:
                    if old_obj[0] == func[4]:
                        obj = old_obj
                        break

                if obj == None:
                    obj = [func[4], 0, 0, 0]
                    object_list.append(obj)

                if func[5] == 'code_itcm' or func[5] == 'code_dtcm':
                    obj[1] += func[2]
                elif func[5] == 'code_dram':
                    obj[2] += func[2]
                else:
                    obj[3] += func[2]

            if monTaskExist == 0:
                print('No monitor task finded in this core : ' + src)
                print('Need to check taks name (except of M7)')

            # dump object size summary
            outFile.write("\n")
            object_list.sort(key=itemgetter(1), reverse=True)

            for obj in object_list:
                outFile.write("[%40s] => SRAM: %5d Bytes DRAM: %5d Bytes Other: %5d Bytes\n" % (obj[0], obj[1], obj[2], obj[3]))

                if chksec:
                    for sys_obj in sys_list:
                        # check if object in watch list and dram code size is non-zero
                        if sys_obj == obj[0] and obj[2]:
                            if index == 0:
                                print (dest+':')

                            index = index + 1
                            Color.prCyan ("  (%d) %35s => panic!!! DRAM code %4d Bytes" % (index, obj[0].rjust(35,'-'), obj[2]))

            outFile.close()
    '''
    def CheckObjectRef(self, src):
        if os.path.isfile(src):
            sys_obj  = None
            curr_obj = {'name':None, 'ref':None}
            fp = open(src, 'r')
            lines = fp.readlines()
            fp.close()

            ref_net = []
            pattern = re.compile( r'(.*) refers to (.*)');

            for line in lines:
                match = re.match(pattern, line)
                if match:
                    src_obj_name = match.group(1).lstrip().split('(')[0]
                    ref_obj_name = match.group(2).lstrip().split('(')[0]

                    ref_obj = None
                    for obj in ref_net:
                        if obj['name'] == ref_obj_name:
                            ref_obj = obj
                            break

                    if ref_obj == None:
                        ref_obj = {'name':ref_obj_name, 'ref':[]}
                        ref_net.append(ref_obj)

                    if curr_obj['name'] != src_obj_name:
                        curr_obj = None
                        for obj in ref_net:
                            if obj['name'] == src_obj_name:
                                curr_obj = obj
                                break

                        if curr_obj == None:
                            curr_obj = {'name':src_obj_name, 'ref':[ref_obj]}
                            ref_net.append(curr_obj)

                        if src_obj_name == 'HalSys.o':
                            sys_obj = curr_obj
                    else:
                        curr_obj['ref'].append(ref_obj)

            tmp_list = []
            ref_list = []

            if sys_obj != None:
                self.RetriveRefObj(sys_obj, tmp_list, 0, 2)
                ref_list = list(set(tmp_list))

            watch_list = []
            pattern = re.compile(r"^(\s+\d+){4}(\s+\d+){2}\s+(\w+\.o)");

            for line in lines:
                match = re.match(pattern, line)
                if match:
                    if int(match.group(1)) != 0:
                        watch_list.append(match.group(3))

            if watch_list != None and ref_list != None:
                index = 0;
                for fname in watch_list:
                    for ref_name in ref_list:

                        if fname == ref_name:
                            if index == 0:
                                print (src + ':')

                            index = index + 1
                            Color.prYellow ('  (%d) %30s' % (index, fname.rjust(30, '-')))

    def RetriveRefObj(self, obj, obj_list, curr_level, final_level):
        print ('%s' % (obj['name'].rjust(curr_level * 20, '_')))
        obj_list.append(obj['name'])

        if curr_level < final_level:
            for next_obj in obj['ref']:
                self.RetriveRefObj(next_obj, obj_list, curr_level + 1, final_level)

    def CheckBinarySize(self, src, size, tag):
        fileSize  = os.path.getsize(src)

        if fileSize > size:
            print ("%s File Size Overlimit, Curr=%d Max=%d" % (tag, fileSize, size))
            return 1
        else:
            #Get Real Binary Size
            if tag == "Boot Code":
                self.bootCodeSize = fileSize
                #self.bootBodySize = fileSize - self.bootHeaderSize
            if tag == "Boot Block":
                file = open(src, "rb")
                text = file.read(8)
                file.close()

                if (text != ""):
                    print(hex(struct.unpack("2I", text)[1]))
                    self.bootBlockSize = struct.unpack("2I", text)[1] # byte[4:7] Block Size Source Block size in bytes to be downloaded.

            if tag == "Main Code":
                self.mainCodeSize = fileSize
            if tag == "OPROM Code":
                self.opRomCodeSize = fileSize

            print("%s Size: %d bytes (%d KB)\n" % (tag, fileSize, fileSize / 1024))
        return 0

    def PrintSummary(self, src):
        if os.path.isfile(src):
            f = open(src, 'r')

            data = f.read()
            lines = data.splitlines()
            for i in lines:
                m = re.search('Total ROM Size', i)
                if m:
                    print(i)
            f.close()

    def CheckCode(self):
        Color.prYellow('--------------------------------------------------------------------------')
        Color.prYellow('WIP DONT USE IT[CheckCode]')
        Color.prYellow('--------------------------------------------------------------------------')
        # sys.exit(1)
        if platform.system() == 'Linux':
            if os.path.isdir(self.out_dir) == 0:
                os.mkdir(self.out_dir)

            _, proj = os.path.split(os.getcwd())
            cmd = ('cppcheck --enable=all --inconclusive --xml-version=2 --force --library=windows,posix,gnu . -j8 2> result.xml && cppcheck-htmlreport --title="%s" --source-dir=. --report-dir=%s --file=result.xml && rm result.xml' % (proj, self.out_dir))
            if os.system(cmd):
                os.system('sudo apt install cppcheck')

            webbrowser.open(self.out_dir + "/index.html");

    def CheckCommit(self):
        Color.prYellow('--------------------------------------------------------------------------')
        Color.prYellow('WIP DONT USE IT [CheckCommit]')
        Color.prYellow('--------------------------------------------------------------------------')
        sys.exit(1)
        if os.path.isdir('./.git'):
            if (sys.version_info >= (3, 0)):
                output = (subprocess.getoutput('git diff --name-only HEAD').rstrip()).split('\n')

                if output[0] == '':
                    output = (subprocess.getoutput('git diff --name-only HEAD~').rstrip()).split('\n')
            else:
                output = (subprocess.check_output( 'git diff --name-only HEAD', shell = True ).rstrip()).split('\n')

                if output[0] == '':
                    output = (subprocess.check_output( 'git diff --name-only HEAD~', shell = True ).rstrip()).split('\n')

            soc_hash = [{'SoC':1092, 'pattern':"/1092/", 'list':[]},
                        {'SoC':1093, 'pattern':"/1093/", 'list':[]}]

            for line in output:
                for soc in soc_hash:
                    match  = re.search(soc['pattern'], line)
                    if match:
                        soc['list'].append(line)

            first_soc = soc_hash[0]
            mismatch = False

            for soc in soc_hash[1:]:
                if len(soc['list']) != len(first_soc['list']):
                    mismatch = True
                    break

            if mismatch == True:
                Color.prYellow('--------------------------------------------------------------------------')
                Color.prYellow('WARNING! Inconsistent Changes')
                Color.prYellow('--------------------------------------------------------------------------')
                for soc in soc_hash:
                    print ('Soc[%d]:' % (soc['SoC']))
                    for path in soc['list']:
                        Color.prYellow("%s" % path.rjust(50,'-'))

    def CleanAll(self, binClean):
        if os.path.isdir(self.out_dir):
            shutil.rmtree(self.out_dir)
            if os.path.isdir(self.bin_dir) and binClean == True:
                shutil.rmtree(self.bin_dir)
        if os.path.isfile('Share/Debug/Print.h'):
            os.remove('Share/Debug/Print.h')

    def ParseCmd(self, argc, argv):
        if argc > 0:
            if argv[1] == "release" or argv[1] == "r":
                # self.hidden_option = "release"
                self.releaseCompile = True
                self.ReleaseBuild()
            elif argv[1] == "ramdisk":
                self.hidden_option = "ramdisk"
                self.ReleaseBuild()
            elif argv[1] == "uart":
                self.hidden_option = "uart"
                self.ReleaseBuild()
            elif argv[1] == "pcie":
                self.hidden_option = "pcie"
                self.ReleaseBuild()
            elif argv[1] == 'aging' or argv[1] == 'a':
                self.hidden_option = "Aging"
                self.ReleaseBuild()
            elif argv[1] == 'maf' or argv[1] == 'm':
                self.hidden_option = "Manufacture"
                self.ReleaseBuild()
            elif argv[1] == "help":
                self.Usage()
            elif argv[1] == 'test':
                self.TestBuild()
            elif argv[1] == 'check':
                self.CheckCode()
            elif argv[1] == 'quick':
                self.hidden_option = "quick"
                self.ReleaseBuild()
            elif argv[1] == 'default' or argv[1] == 'D':
                self.defaultOption    = "EN" # NO / EN
                self.ReleaseBuild()
            elif argv[1] == 'debug':
                self.hidden_option = "debug"
                self.ReleaseBuild()
            elif argv[1] == 'clean':
                print('remove bin directory, _out directory and print.h')
                self.CleanAll(True)
            elif argv[1] == 'all':
                self.compileAll = True
                self.ReleaseBuild()
            else:
                print('Invalid arguement!')
        else:
            self.ReleaseBuild()

    def BuildFail(self, errorCode):
        s = ErrorCode(errorCode)
        print(s)
        BuildFirmwareObj.CheckHostId('restore')
        sys.exit(1)

    def SigCtrlCHandler(self, signum, frame):
        BuildFirmwareObj.CheckHostId('restore')
        sys.exit(1)

    def Usage(self):
        print ("SSSTC Build Vail Firmware Tool")
        print ("Usage: build.py [options]")
        print ("Options")
        print ("(WIP)    ramdisk        build ramdisk firmware")
        print ("(WIP)    release        build official firmware")
        print ("(WIP)    uart           build uart download firmware")
        print ("(WIP)    pcie           build pcie download firmware")
        print ("(WIP)    test           build all generation and model firmware")
        print ("(WIP)    quick          quick build firmware based on previous setting")
        print ("(WIP)    check          run cppcheck")

    def LoadersSymCompare(self, generation, model):
        # ==== get build attribute ==== #
        LoaderName  = [{'Direct' : 'Loader', 'Name' : 'ICE'},
                       {'Direct' : 'SBL',    'Name' : 'SBL'}]
        # buildTag    = generation['Label'].replace('VAIL', '') + model['Nand'].replace('TSB', '').replace('_ETLC_512G', '').replace('_CTLC_1024G', '')
        buildTag    = self.socRev.replace('VAIL_', '') + '_' + model['Board_Type'] + '_' + model['DrvCapacity'] + '_' + model['NAND_TYPE']
        txtFileList = [self.buildImageDir + "/Loader/bin/IceLoader.txt", self.buildImageDir + "/Loader/bin/SBL.txt"]

        if self.hidden_option == None:
            buildSym_old = ["Loader/SymTbl/IceLoader_" + buildTag +"_"+ model['DWPD'] + ".symTbl",
                            "SBL/SymTbl/SBL_"          + buildTag +"_"+ model['DWPD'] + ".symTbl"]
            buildSym_new = [self.buildImageDir + "/Loader/bin/IceLoader_" + buildTag +"_"+ model['DWPD'] + ".symTbl",
                            self.buildImageDir + "/Loader/bin/SBL_"       + buildTag +"_"+ model['DWPD'] + ".symTbl"]
        else:
            buildSym_old = ["Loader/SymTbl/IceLoader_" + buildTag +"_"+ model['DWPD'] +"_"+ self.hidden_option + ".symTbl",
                            "SBL/SymTbl/SBL_"          + buildTag +"_"+ model['DWPD'] +"_"+ self.hidden_option + ".symTbl"]
            buildSym_new = [self.buildImageDir + "/Loader/bin/IceLoader_" + buildTag +"_"+ model['DWPD'] +"_"+ self.hidden_option + ".symTbl", 
                            self.buildImageDir + "/Loader/bin/SBL_"       + buildTag +"_"+ model['DWPD'] +"_"+ self.hidden_option + ".symTbl"]

        # ==== get current Loader Version from FirmwareVersion.h ==== #
        currentVer = []
        ldrDeFName  = []
        verFile = open("FirmwareVersion.h", "r")
        for line in verFile.readlines():
            item = line.split()
            cnt  = len(item)
            if self.hidden_option == None: # for normal build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_ICE_VER_" + model['DrvCapacity']:
                    currentVer.append(int(item[-1], 16))
                    ldrDeFName.append(item[1])
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_SBL_VER_" + model['DrvCapacity']:
                    currentVer.append(int(item[-1], 16))
                    ldrDeFName.append(item[1])
            elif self.hidden_option == "Aging": # for aging build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_ICE_VER_AG_" + model['DrvCapacity']:
                    currentVer.append(int(item[-1], 16))
                    ldrDeFName.append(item[1])
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_SBL_VER_AG_" + model['DrvCapacity']:
                    currentVer.append(int(item[-1], 16))
                    ldrDeFName.append(item[1])
            elif self.hidden_option == "Manufacture": # for manufacture build BIN
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_ICE_VER_MF_" + model['DrvCapacity']:
                    currentVer.append(int(item[-1], 16))
                    ldrDeFName.append(item[1])
                if cnt >= 3 and item[0] == "#define" and item[1] == "LOADER_SBL_VER_MF_" + model['DrvCapacity']:
                    currentVer.append(int(item[-1], 16))
                    ldrDeFName.append(item[1])
        verFile.close()

        # ==== get record Loader Version form LoaderVer ==== #
        verRecord      = open("Build/LoaderVer", "r")
        verRecordArray = verRecord.readlines()
        recordVer      = []
        targetLine     = -1
        lineNum        = -1
        if self.dwpd == 0:
            pd = "PD1"
        elif self.dwpd == 1:
            pd = "PD3"

        for line in verRecordArray:
            item = line.split()
            cnt  = len(item)
            lineNum = lineNum + 1
            if self.hidden_option == None and cnt > 0: # for normal build BIN
                if item[0] == ("ICE_" + buildTag +"_"+ pd):
                    recordVer.append(int(item[-1], 16))
                    targetLine = lineNum
                if item[0] == ("SBL_" + buildTag +"_"+ pd):
                    recordVer.append(int(item[-1], 16))
                    break
            elif self.hidden_option and cnt > 0: # for aging and manufacture build BIN
                if item[0] == ("ICE_" + buildTag + "_" + self.hidden_option +"_"+ pd):
                    recordVer.append(int(item[-1], 16))
                    targetLine = lineNum
                if item[0] == ("SBL_" + buildTag + "_" + self.hidden_option +"_"+ pd):
                    recordVer.append(int(item[-1], 16))
                    break
        verRecord.close()

        # ==== get Loaders Symbol Table from TXT file ==== #
        tblFound = False
        for i, file in enumerate(txtFileList):
            if os.path.isfile(file) == False:
                print("txtFile Not Found\n")
                self.BuildFail(ErrorCode.EcLoaderVerError)
                break
            destFile = open(buildSym_new[i], "w")
            with open(txtFileList[i], "r") as src:
                for line in src.readlines():
                    item = line.split()
                    cnt = len(item)
                    if cnt >= 2 and item[0] == "Symbol" and item[1] == "table":
                        tblFound = True
                    if cnt >= 2 and item[0] == "**" and item[1] == "Section" and tblFound == True:
                        tblFound = False
                        break
                    if tblFound == True:
                        destFile.write(line)
            destFile.close()

            # ==== compare old/new symbol table ==== #
            if os.path.isfile(buildSym_old[i]):
                if filecmp.cmp(buildSym_old[i], buildSym_new[i], shallow=False) == True:
                    if currentVer[i] == recordVer[i]:
                        Color.prGreen(ldrDeFName[i] + " Version Check : No Modification, PASS!.")
                    else:
                        Color.prRed ("Loader : \"" + LoaderName[i]['Name'] + "\" no change, but " + ldrDeFName[i] +" in FirmwareVersion.h is not identical")
                        if (self.compileAll == True) or (self.hidden_option != None and self.releaseCompile == False) or (self.hidden_option == None and self.releaseCompile == True):
                            self.BuildFail(ErrorCode.EcLoaderVerError)

                elif filecmp.cmp(buildSym_old[i], buildSym_new[i], shallow=False) == False:
                    if currentVer[i] <= recordVer[i]:
                        Color.prRed ("Loader : \"" + LoaderName[i]['Name'] + "\" is modified! Please update " + ldrDeFName[i] + " in FirmwareVersion.h and add modify comment")
                        if (self.compileAll == True) or (self.hidden_option != None and self.releaseCompile == False) or (self.hidden_option == None and self.releaseCompile == True):
                            self.BuildFail(ErrorCode.EcLoaderVerError)
                    else:
                        # ==== update Loader Revision history ==== #
                        localtime = time.localtime()
                        curTime   = time.strftime("%Y-%m-%d %H:%M:%S", localtime)
                        hostName  = os.uname()
                        recordChar = ""
                        while(recordChar == ""):
                            if self.hidden_option == None:
                                Color.prRed(LoaderName[i]['Name'] +"_"+ buildTag + " modification detected, please add comment.")
                            else:
                                Color.prRed(LoaderName[i]['Name'] +"_"+ buildTag +"_"+ self.hidden_option + " modification detected, please add comment.")
                            if (sys.version_info < (3, 0)):
                                recordChar = raw_input('> Loader : ' + LoaderName[i]['Name'] + ' Modify Comment : ')
                            else:
                                recordChar = input('> Loader : ' + LoaderName[i]['Name'] + ' Modify Comment : ')

                        with open(LoaderName[i]['Direct'] + "/" + LoaderName[i]['Name'] + "_Revision", "a+") as historyF:
                            if self.hidden_option == None:
                                historyF.write("{:#010x}".format(recordVer[i]) +"\t"+ "{:#010x}".format(currentVer[i]) +"\t"+ self.revision +"\t"+ curTime +"\t"+ hostName[1] +"\t"+ "{:40}".format(LoaderName[i]['Name']+"_"+ buildTag) + recordChar +"\n")
                                Color.prGreen('Update \"' + LoaderName[i]['Direct'] + '/SymTbl/' + LoaderName[i]['Name'] +"_"+ buildTag + '.symTbl\" successful!')
                                print("OriginVer : " + "{:#010x}".format(recordVer[i]) +"\tNewVer : "+ "{:#010x}".format(currentVer[i]) +"\t"+ curTime +"\t"+ hostName[1] +"\t"+ LoaderName[i]['Name']+"_"+ buildTag)
                            else:
                                historyF.write("{:#010x}".format(recordVer[i]) +"\t"+ "{:#010x}".format(currentVer[i]) +"\t"+ self.revision +"\t"+ curTime +"\t"+ hostName[1] +"\t"+ "{:40}".format(LoaderName[i]['Name']+"_"+ buildTag +"_"+ self.hidden_option) + recordChar +"\n")
                                Color.prGreen('Update \"' + LoaderName[i]['Direct'] + '/SymTbl/' + LoaderName[i]['Name'] +"_"+ buildTag +"_"+ self.hidden_option + '.symTbl\" successful!')
                                print("OriginVer : " + "{:#010x}".format(recordVer[i]) +"\tNewVer : "+ "{:#010x}".format(currentVer[i]) +"\t"+ curTime +"\t"+ hostName[1] +"\t"+ LoaderName[i]['Name']+"_"+buildTag +"_"+ self.hidden_option)
                        
                        # ==== copy new symTbl to SymTbl folder ==== #
                        os.system('rm ' + buildSym_old[i])
                        os.system('cp ' + buildSym_new[i] + ' ' + LoaderName[i]['Direct'] +'/SymTbl')

                        # ==== update Loader Version in LoaderVer ==== #
                        with open("Build/LoaderVer", "w") as verRecord:
                            verRecordArray[targetLine + i] = verRecordArray[targetLine + i].replace(verRecordArray[targetLine + i][-11:-1], "{:#010X}".format(currentVer[i]))
                            verRecord.writelines(verRecordArray)
            else:
                # os.system('cp ' + buildSym_new[i] + ' ' + LoaderName[i]['Direct'] +'/SymTbl') # for symTbl file init
                Color.prRed(buildSym_old[i] + "is not exist, please update .symTbl file and compile again.")
                if (self.compileAll == True) or (self.hidden_option != None and self.releaseCompile == False) or (self.hidden_option == None and self.releaseCompile == True):
                    self.BuildFail(ErrorCode.EcLoaderVerError)

    def FwCtrlVerCheck(self):
        ### get current version from "FirmwareVersion.h" ###
        with open("FirmwareVersion.h", "r") as currentVerF:
            for line in currentVerF.readlines():
                item = line.split()
                cnt  = len(item)
                if cnt >= 3 and item[0] == "#define" and item[1] == "FW_CTRL_VER_MAJOR" and item[2][0:2] == "0x":
                    majorCur = int(item[2], 16)
                if cnt >= 3 and item[0] == "#define" and item[1] == "FW_CTRL_VER_MINOR" and item[2][0:2] == "0x":
                    minorCur = int(item[2], 16)
                if cnt >= 3 and item[0] == "#define" and item[1] == "FW_CTRL_VER_SUB" and item[2][0:2] == "0x":
                    subCur   = int(item[2], 16)
                    break
        if majorCur == None or minorCur == None or subCur == None:
            Color.prRed("Fetching current version fail, please check FirmwareVersion.h.")
            self.BuildFail(ErrorCode.EcFwCtrlVerChkError)
        ctrlVerCur = majorCur * 0x100000000 + minorCur * 0x10000 + subCur

        ### get record version from "Build/fwCtrlVer" ###
        if os.path.isfile("Build/FwCtrlVerRec") == False:
            self.BuildFail(ErrorCode.EcFwCtrlVerChkError)
        with open("Build/FwCtrlVerRec", "r") as recordVerF:
            lineNum = -1
            for line in recordVerF.readlines():
                item = line.split()
                cnt  = len(item)
                lineNum += 1
                if cnt >= 2 and item[0] == "FW_CTRL_VER_MAJOR" and item[1][0:2] == "0x":
                    majorRec  = int(item[1], 16)
                    lineMajor = lineNum
                if cnt >= 2 and item[0] == "FW_CTRL_VER_MINOR" and item[1][0:2] == "0x":
                    minorRec  = int(item[1], 16)
                    lineMinor = lineNum
                if cnt >= 2 and item[0] == "FW_CTRL_VER_SUB" and item[1][0:2] == "0x":
                    subRec    = int(item[1], 16)
                    lineSub   = lineNum
        if majorRec == None or minorRec == None or subRec == None:
            Color.prRed("Fetching record version fail, please check FwCtrlVerRec.")
            self.BuildFail(ErrorCode.EcFwCtrlVerChkError)
        ctrlVerRec = majorRec * 0x100000000 + minorRec * 0x10000 + subRec
        print("Current FW Ctrl Version : " + hex(ctrlVerCur) + " | Record FW Ctrl Version : " + hex(ctrlVerRec))

        if ctrlVerCur < ctrlVerRec:
            Color.prRed("Firmware Control Version modification error, please check version correctness.")
            self.BuildFail(ErrorCode.EcFwCtrlVerChkError)
        if ctrlVerCur > ctrlVerRec:
            ### record modify comment ###
            localtime = time.localtime()
            curTime   = time.strftime("%Y-%m-%d %H:%M:%S", localtime)
            hostName  = os.uname()
            recordChar = ""
            while(recordChar == ""):
                Color.prRed("Firmware Control Version modification detected, please add comment.")
                if (sys.version_info < (3, 0)):
                    recordChar = raw_input('FW Ctrl Version Modify Comment : ')
                else:
                    recordChar = input('FW Ctrl Version Modify Comment : ')
            ### update modify history ###
            with open("Build/FwCtrlHistory", "a+") as historyF:
                Color.prGreen("{:<15}".format(hex(ctrlVerRec)) + "{:<15}".format(hex(ctrlVerCur)) +"\t"+ curTime +"\t"+ hostName[1] +"\t" + recordChar +"\n")
                historyF.write("{:<15}".format(hex(ctrlVerRec)) + "{:<15}".format(hex(ctrlVerCur)) +"\t"+ curTime +"\t"+ hostName[1] +"\t" + recordChar +"\n")
            ### update FW ctrl version ###
            verRecordArray = ""
            with open("Build/FwCtrlVerRec", "r") as verRecord:
                verRecordArray = verRecord.readlines()
                verRecordArray[lineMajor] = verRecordArray[lineMajor].replace(verRecordArray[lineMajor][-11:-1], "{:#010x}".format(majorCur))
                verRecordArray[lineMinor] = verRecordArray[lineMinor].replace(verRecordArray[lineMinor][-11:-1], "{:#010x}".format(minorCur))
                verRecordArray[lineSub]   = verRecordArray[lineSub].replace(verRecordArray[lineSub][-11:-1],     "{:#010x}".format(subCur))
            with open("Build/FwCtrlVerRec", "w") as verRecord:
                verRecord.writelines(verRecordArray)

class Color():
    if platform.system() == 'Linux':
        RED          = '\033[91m'
        GREEN        = '\033[92m'
        YELLOW       = '\033[93m'
        LIGHT_PURPLE = '\033[94m'
        PURPLE       = '\033[95m'
        CYAN         = '\033[96m'
        GRAY         = '\033[97m'
        BLACK        = '\033[98m'
        END          = '\033[0m'

        @staticmethod
        def prRed(prt):
            print("\033[91m{}\033[00m" .format(prt))

        @staticmethod
        def prGreen(prt):
            print("\033[92m{}\033[00m" .format(prt))

        @staticmethod
        def prYellow(prt):
            print("\033[93m{}\033[00m" .format(prt))

        @staticmethod
        def prLightPurple(prt):
            print("\033[94m{}\033[00m" .format(prt))

        @staticmethod
        def prPurple(prt):
            print("\033[95m{}\033[00m" .format(prt))

        @staticmethod
        def prCyan(prt):
            print("\033[96m{}\033[00m" .format(prt))

        @staticmethod
        def prGray(prt):
            print("\033[97m{}\033[00m" .format(prt))

        @staticmethod
        def prBlack(prt):
            print("\033[98m{}\033[00m" .format(prt))

    elif platform.system() == 'Windows':
        RED          = ''
        GREEN        = ''
        YELLOW       = ''
        LIGHT_PURPLE = ''
        PURPLE       = ''
        CYAN         = ''
        GRAY         = ''
        BLACK        = ''
        END          = ''

        @staticmethod
        def prRed(prt):
            print("{}".format(prt))

        @staticmethod
        def prGreen(prt):
            print("{}".format(prt))

        @staticmethod
        def prYellow(prt):
            print("{}".format(prt))

        @staticmethod
        def prLightPurple(prt):
            print("{}".format(prt))

        @staticmethod
        def prPurple(prt):
            print("{}".format(prt))

        @staticmethod
        def prCyan(prt):
            print("{}".format(prt))

        @staticmethod
        def prGray(prt):
            print("{}".format(prt))

        @staticmethod
        def prBlack(prt):
            print("{}".format(prt))

class ErrorCode():
    EcNoError             = 0
    EcGenerationError     = 1
    EcModelError          = 2
    EcMakeError           = 3
    EcCompileError        = 4
    EcCodeSizeOverflow    = 5
    EcBinSizeOverflow     = 6
    EcSsdBinTagNotFound   = 7
    EcSsdBinSizeOverflow  = 8
    EcBuildCommonNotFound = 9
    EcBootCodeAddrNotFound= 10
    EcLoadFirmwareNotFound= 11
    EcCpuNameError        = 12
    EcCompanyError        = 13
    EcFWNameError         = 14
    EcNoAvailableMac      = 15
    EcLoaderVerError      = 16
    EcFclSizeOverLimit    = 17
    EcLoaderSizeOverLimit = 18
    EcSBLSizeOverLimit    = 19
    EcFWSizeOverLimit     = 20
    EcAesSizeOverLimit    = 21
    EcFwCtrlVerChkError   = 22

    def __init__(self, value):
        self.value = value
    def __str__(self):
        if self.value == ErrorCode.EcNoError:
            return "No Error"

        if self.value == ErrorCode.EcGenerationError:
            return "Incorrect Generation Number"

        if self.value == ErrorCode.EcModelError:
            return "Incorrect Model Number"

        if self.value == ErrorCode.EcMakeError:
            return "Makefile Error"

        if self.value == ErrorCode.EcCompileError:
            return "Compiling Error"

        if self.value == ErrorCode.EcCodeSizeOverflow:
            return "Code Size Overflow Error"

        if self.value == ErrorCode.EcBinSizeOverflow:
            return "Binary Size Overflow Error"

        if self.value == ErrorCode.EcSsdBinTagNotFound:
            return "Unable to find SsdBinTag"

        if self.value == ErrorCode.EcSsdBinSizeOverflow:
            return "SsdBin Size Overflow"

        if self.value == ErrorCode.EcBuildCommonNotFound:
            return "BuildCommon.h not found"

        if self.value == ErrorCode.EcBootCodeAddrNotFound:
            return "Unable to find boot code addr"

        if self.value == ErrorCode.EcCpuNameError:
            return "Cpu Name Error"

        if self.value == ErrorCode.EcCompanyError:
            return "Company Setting Error"

        if self.value == ErrorCode.EcFWNameError:
            return "FW Name length Error"

        if self.value == ErrorCode.EcLoaderVerError:
            return "Loader Version Check Error"

        if self.value == ErrorCode.EcFclSizeOverLimit:
            return "FclBin size Over Limit"

        if self.value == ErrorCode.EcLoaderSizeOverLimit:
            return "Loader size Over Limit"

        if self.value == ErrorCode.EcSBLSizeOverLimit:
            return "SBL size Over Limit"

        if self.value == ErrorCode.EcFWSizeOverLimit:
            return "Firmware size Over Limit"

        if self.value == ErrorCode.EcAesSizeOverLimit:
            return "AES IceLoader size Over Limit"
        
        if self.value == ErrorCode.EcFwCtrlVerChkError:
            return "Firmware Control Version Check Error"

#=============================================================================
#  MAIN
#=============================================================================
if __name__ == "__main__":
    BuildFirmwareObj = BuildFirmwareClass()
    BuildFirmwareObj.ParseCmd(len(sys.argv)-1, sys.argv)
