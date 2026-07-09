#!/usr/bin/python
import logging
import os
from datetime import datetime, timedelta

class LogSetting():
    dir  = "LOG"
    file = "ioltest.log"


colors = dict(original='\033[1;00m',
              gray    ='\033[1;30m',
              red     ='\033[1;31m',
              green   ='\033[1;32m',
              yellow  ='\033[1;33m',
              blue    ='\033[1;34m',
              magenta ='\033[1;35m',
              cyan    ='\033[1;36m',
              white   ='\033[1;37m')


def MyLog(name):
    # Basic setting
    # Level : NOTSET < DEBUG < INFO < WARNING < ERROR < CRITICAL
    # log_dir      = datetime.now().strftime("LOG_%Y-%m-%d_%H_%M_%S")
    log_dir      = datetime.now().strftime(LogSetting().dir)
    # log_filename = datetime.now().strftime("LOG_%Y-%m-%d_%H_%M_%S.log")
    log_filename = datetime.now().strftime(LogSetting().file)    

    if not os.path.isdir(log_dir):
        os.mkdir(log_dir)
    if not os.path.exists(log_filename):
        file = open(log_dir + '/' + log_filename, 'w+')
        file.close()

    logging.basicConfig(level    = logging.INFO,
                        filename = log_dir + '/' + log_filename,
                        format   = '[%(asctime)s]  [%(name)-6s%(levelname)-8s] %(message)s',
                        datefmt  = '%H:%M:%S',
                        #handlers = [logging.FileHandler('my.log', 'w', 'utf-8'),]                        
                        )

    # define handler output sys.stderr
    console = logging.StreamHandler()
    console.setLevel(logging.INFO)
    # output format
    formatter = logging.Formatter('%(message)s')
    # formatter = logging.Formatter('[%(name)-6s%(levelname)-8s] %(message)s')
    # handler setting output format
    console.setFormatter(formatter)

    logging.getLogger(name).addHandler(console)

    # # root output
    # logging.info('test11111')

    # define another 2  logger
    return (logging.getLogger(name))
