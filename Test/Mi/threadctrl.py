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
import subprocess
import random


def trdCtrl(params):
    if(params=='exit'):
        # Stop all thread
        config.threadRun       = 0
        config.threadNormal    = 0
        config.threadIOL       = 0
        config.threadIOLAll    = 0
        config.threadSend      = 0
        config.threadMICP      = 0
    elif(params== 'normal'):
        config.threadRun       = 1
        config.threadNormal    = 1
        config.threadIOL       = 0
        config.threadIOLAll    = 0
        config.threadSend      = 1
        config.threadMICP      = 0
    elif(params=='iol'):
        config.threadRun       = 1
        config.threadNormal    = 0
        config.threadIOL       = 1
        config.threadIOLAll    = 0
        config.threadSend      = 1
        config.threadMICP      = 0
    elif(params=='iolall'):
        config.threadRun       = 1
        config.threadNormal    = 0
        config.threadIOL       = 1
        config.threadIOLAll    = 1
        config.threadSend      = 1
        config.threadMICP      = 0
    elif(params =='micp'):
        config.threadRun       = 1
        config.threadNormal    = 0
        config.threadIOL       = 0
        config.threadIOLAll    = 0
        config.threadSend      = 1
        config.threadMICP      = 1
    else:
        config.threadRun       = 1
        config.threadNormal    = 1
        config.threadIOL       = 0
        config.threadIOLAll    = 0
        config.threadSend      = 1
        config.threadMICP      = 0

def trdState(params):
    if(params=='threadRun'):
        # Stop all thread
        return config.threadRun
    elif(params== 'threadNormal'):
        return config.threadNormal
    elif(params== 'threadIOL'):
        return config.threadIOL
    elif(params== 'threadIOLAll'):
        return config.threadIOLAll
    elif(params== 'threadSend'):
        return config.threadSend
    else:
        return (-1)
