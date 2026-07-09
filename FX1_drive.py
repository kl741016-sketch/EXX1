import glob
import serial
import threading
from xmodem import XMODEM
import argparse
from enum import Enum
import time
from datetime import datetime
import os
import shutil

##########################################################################################
# class start

class Mode(Enum):
    ERASEALL = 1
    DOWNLOAD = 2
    CHANGEFW = 3
    ERASEALL_DOWNLOAD =4
    SEND_BIN =5
    DAILY_MODE = 10
    COM = 0

class SerialXModemSender:
    def __init__(self, port='/dev/ttyUSB0', baudrate=115200, timeout=1):
        self.ser = serial.Serial(port, baudrate=baudrate, timeout=timeout)
        self.file_size = 0
        self.mode = "xmodem"
        
    def __del__(self):
        self.ser.close()

    def __enter__(self):
        return self

    def getc(self, size, timeout=1):
        return self.ser.read(size) or None

    def putc(self, data, timeout=1):
        return self.ser.write(data)

    def update_progress(self,total,success,fail):
        size = 128
        if self.mode=="xmodem1k":
            size = 1024
        progress = int( success / (self.file_size/size) * 100 )
        print(f'\r{progress}% send . ',end='',flush=True)

    def send_file(self, file_path, retry=8, timeout=120, send_mode="xmodem"):
        with open(file_path, 'rb') as f:
            self.mode = send_mode
            modem = XMODEM(self.getc, self.putc,mode=send_mode)
            self.file_size = len(f.read())
            f.seek(0)

            status = modem.send(f, retry=retry, timeout=timeout,callback=self.update_progress)
            if status:
                print('Transmission completed')
            else:
                print('Transmission failed')
    
    def hand_close(self):
        print("Hand close port")
        self.ser.close()

    def __exit__(self,type,value,traceback):
        print("System close port")
        self.ser.close()
    
# class end
##########################################################################################
# common function start

def get_log_time():
    if os.path.exists("Log"):
        now = datetime.now()
        log_now_time = now.strftime("%Y%m%d_%H%M%S")
        old_log = f"Log_{log_now_time}"
        os.rename("Log",old_log)
        
        if not os.path.exists("Log_old"):
            os.makedirs("Log_old")
        shutil.move(old_log,f"Log_old/{old_log}")
        
    os.makedirs("Log")
        
    log_time = get_current_time().replace(":","")
    log_time = log_time.replace("-","")
    return log_time

def get_current_time():
    now = datetime.now()
    formatted_time = now.strftime("%Y-%m-%d_%H:%M:%S")
    return formatted_time

def get_current_time_record():
    now = datetime.now()
    formatted_time = now.strftime("[%Y/%m/%d %H:%M:%S.%f] ")
    return formatted_time

def get_port_list():
    directory_path = '/dev'
    pattern = 'ttyUSB'
    file_list = glob.glob(f'{directory_path}/{pattern}*')
    
    while True:
        print("Chose your port")
        for i in range(len(file_list)):
            print(i," : ",file_list[i])
        chose = input("Enter default [0] : ")
        if not chose:
            chose = 0
        chose = int(chose)
        if file_list[chose]:
            print(f'port is [  {file_list[chose]}  ]')
            return file_list[chose]
        else:
            print("Error chose!")
            
def get_binary_list(pattern):
    file_list = []
    
    file_Bin_path = [
        f'Bin/*{pattern}*',
        f'../Bin/*{pattern}*',
        f'../FW_Bin/4TB_8TB/*{pattern}*',
        f'FW_Bin/4TB_8TB/*{pattern}*',
        f'../FW_Bin/16TB/*{pattern}*',
        f'FW_Bin/16TB/*{pattern}*',
        f'../FW_bin/4TB_8TB/*{pattern}*',
        f'FW_bin/4TB_8TB/*{pattern}*',
        f'../FW_bin/16TB/*{pattern}*',
        f'FW_bin/16TB/*{pattern}*'
    ]
    
    for i in file_Bin_path:
        temp = glob.glob(i)
        file_list += temp
    
    while True:
        print(f"Chose {pattern}")
        for i in range(len(file_list)):
            print(i," : ",file_list[i])
        chose = input("Enter ( default [0] ): ")
        if not chose:
            chose = 0
        chose = int(chose)
        if file_list[chose]:
            print(f'{pattern} is [  {file_list[chose]}  ]')
            return file_list[chose]
        else:
            print("Error chose!")

def get_daily_binary(pattern):
    bin_select = f'Bin/*{pattern}*'
    file_list = glob.glob(bin_select)
    return file_list[0]
    
def append_to_log_file(port,file_path, data):
    port = port[-4:]
    with open(f"Log/{port}.log", 'a') as file:
        file.write(get_current_time_record()+data+"\n")

def check_input_ready(data):
    read_list = ['I',"n","p","u","t",":"]
    data_check = -6
    flag = True
    for i in range(len(read_list)-1,-1,-1):
        if data[data_check+i]!=read_list[i]:
            flag = False
            break
    return flag

def init_parser():
    parser = argparse.ArgumentParser()
    
    parser.add_argument("--eraseall", action="store_true", help="erase all data")
    parser.add_argument("--download", action="store_true", help="download data")
    parser.add_argument("--changeFW", action="store_true", help="changeFW")
    parser.add_argument("--DailyMode", action="store_true", help="DailyMode")
    
    args = parser.parse_args()
    if args.eraseall:
        return Mode.ERASEALL
    elif args.download:
        return Mode.DOWNLOAD
    elif args.changeFW:
        return Mode.CHANGEFW
    elif args.DailyMode:
        return Mode.DAILY_MODE
    else:
        return Mode.COM

# common function end
##########################################################################################
# serial port function start

read_flag = True

def serial_input(serial,data):
    serial.write(data.encode('utf-8')+b'\r')
    serial.flushInput()
    serial.flushOutput()
    
def read_serial(port,serial_port,log_name):
    write_log = ""
    while read_flag:
        try:
            data = serial_port.read(1).decode('utf-8')
            print(data, end='', flush=True)
            if data=="\n":
                append_to_log_file(port,f"{log_name}.log",write_log)
                write_log = ""
            else:
                write_log += data
        except UnicodeDecodeError:
            pass

def download_file(Port,file,baud,send_mode):
    with SerialXModemSender(port=Port,baudrate=baud,timeout=1) as file_sender:
        file_sender.send_file(file,send_mode=send_mode)
        file_sender.hand_close()

def check_return(Port,log_name,send_data):
    with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as FW_checker:
        get_data = []
        write_log = ""
        while True:
            try:
                data = FW_checker.ser.read(1).decode('utf-8')
                print(data,end='',flush=True)
                if data=="\n":
                    append_to_log_file(Port,f"{log_name}.log",write_log)
                    write_log = ""
                else:
                    write_log += data
                get_data.append(data)
                if check_input_ready(get_data):
                    serial_input(FW_checker.ser,send_data)
                    print(f"enter {send_data} pass")
                    FW_checker.hand_close()
                    break
            except UnicodeDecodeError:
                pass

# serial port function end
##########################################################################################
# Mode flow function start

def IceToMain(log_time):
    Port = get_port_list()
    ice = get_binary_list("IceLoader")
    FW = get_binary_list(".bin")
    
    download_file(Port,ice,115200,"xmodem")
    check_return(Port,"download_"+log_time,"7")
    
    download_file(Port,FW,921600,"xmodem1k")
    check_return(Port,"download_"+log_time,"0")
    
    loop(Port,"main_"+log_time)
    
def Erase_All(log_time):
    Port = get_port_list()
    with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as erase:
        erase_flow = ["fwinfo","esmain","ksi","reboot 0","10"]
        erase_time = [       1,       1,    1,         2,   0]
        
        for i in range(len(erase_flow)):
            serial_input(erase.ser,erase_flow[i])
            time.sleep(erase_time[i])
            print(erase_flow[i]+" pass")
            
        erase.hand_close()
    
    check_return(Port,"erase_"+log_time,"0")
    print("finish")

def change_FW_no_reboot(log_time):
    Port = get_port_list()
    FW = get_binary_list(".bin")
    with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as change:    
        change_flow = ["fwinfo","esmain","ksi","reboot 0","7"]
        change_time = [       1,       1,    1,         2,  1]
        
        for i in range(len(change_flow)):
            serial_input(change.ser,change_flow[i])
            time.sleep(change_time[i])
            print(change_flow[i]+" pass")
        
        change.hand_close()
    
    download_file(Port,FW,921600,"xmodem1k")
    loop(Port,"main_"+log_time)   

def change_FW(log_time):
    Port = get_port_list()
    FW = get_binary_list(".bin")
    with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as change:    
        change_flow = ["fwinfo","esmain","ksi","reboot 0","7"]
        change_time = [       1,       1,    1,         2,  1]
        
        for i in range(len(change_flow)):
            serial_input(change.ser,change_flow[i])
            time.sleep(change_time[i])
            print(change_flow[i]+" pass")
        
        change.hand_close()
    
    download_file(Port,FW,921600,"xmodem1k")
    check_return(Port,"change_"+log_time,"0")
    print(" change FW finish")
    
    loop(Port,"main_"+log_time)   

def DownFW(log_time):
    Port = get_port_list()
    FW = get_binary_list(".bin")
    with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as change:    
        serial_input(change.ser,"downfw 1 fc 1")
        print("downfw send")
        
        change.hand_close()
    
    download_file(Port,FW,921600,"xmodem1k")
    loop(Port,"main_"+log_time)

def loop(Port,log_name):
    running = True
    global read_flag
    while running:
        read_flag = True
        with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as looping:
            serial_thread = threading.Thread(target=read_serial, args=(Port,looping.ser,log_name,), daemon=True)
            serial_thread.start()
            try:
                while True:
                    user_input = input()
                    if user_input.lower()=="exit":
                        read_flag = False
                        running = False
                        print("wait for thread end")
                        serial_thread.join()
                        looping.hand_close()
                        break
                    elif user_input.lower()=="bin":
                        read_flag = False
                        print("wait for thread end")
                        serial_thread.join()
                        looping.hand_close()
                        break
                    serial_input(looping.ser,user_input)
            except KeyboardInterrupt:
                read_flag = False
                running = False
                print("wait for thread end")
                serial_thread.join()
                looping.hand_close()
                print("\n程式已退出。")
        if running:
            download_file(Port,get_binary_list(".bin"),921600,"xmodem1k")

def Erase_All_Ice_Main(log_time):
    Port = get_port_list()
    ice = get_binary_list("IceLoader")
    FW = get_binary_list(".bin")
    with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as erase:
        erase_flow = ["fwinfo","esmain","ksi","reboot 0","10"]
        erase_time = [       1,       1,    1,         2,   0]
        
        for i in range(len(erase_flow)):
            serial_input(erase.ser,erase_flow[i])
            time.sleep(erase_time[i])
            print(erase_flow[i]+" pass")
            
        erase.hand_close()
    
    check_return(Port,"download_"+log_time,"4")
    
    download_file(Port,ice,921600,"xmodem1k")
    check_return(Port,"download_"+log_time,"7")
    
    download_file(Port,FW,921600,"xmodem1k")
    check_return(Port,"download_"+log_time,"0")
    
    loop(Port,"main_"+log_time)
    print("finish")
    
def Send_Bin(log_time):
    Port = get_port_list()
    chose = input(" 0:Ice\n 1:FW_Bin\n Default [0]: ")
    if not chose:
        chose = 0
    chose = int(chose)
    if chose==0:
        ice = get_binary_list("IceLoader")
        print("Sending Iceloader with baudrate 115200")
        download_file(Port,ice,115200,"xmodem")
    elif chose==1:
        FW = get_binary_list(".bin")
        print("Sending FW bin with baudrate 921600")
        download_file(Port,FW,921600,"xmodem1k")
    else:
        print("Error chose")
        return
    print("File sending down , change to COM mode with baud 921600")
    loop(Port,"main_"+log_time)

def Daily(log_time):
    Port = "/dev/ttyUSB" + "0"
    FW = get_daily_binary(".bin")
    
    with SerialXModemSender(port=Port,baudrate=921600,timeout=1) as change:    
        change_flow = ["fwinfo","esmain","ksi","reboot 0","7"]
        change_time = [       1,       1,    1,         2,  1]
        
        for i in range(len(change_flow)):
            serial_input(change.ser,change_flow[i])
            time.sleep(change_time[i])
            print(change_flow[i]+" pass")
        
        change.hand_close()
    
    download_file(Port,FW,921600,"xmodem1k")
    check_return(Port,"change_"+log_time,"0")
    print(" change FW finish")
    print(" Starting Daily regression")
    loop(Port,"Daily_"+log_time)

def com_mode(get_log):
    mode_list = [
        "Uart com mode               [ Simple SecureSCRT with log time record , type ' bin ' can send FW bin ]",
        "Erase_all_main              [ esmain -> ksi -> reboot 0 -> 10 -> 0 ]",
        "Download_ice_main           [ download Ice -> 7 -> download main -> 0 ]",
        "ChangeFW                    [ esmain -> ksi -> reboot 0 -> 7 -> download main -> 0 ]",
        "Erase_all_download_ice_main [ esmain -> ksi -> reboot 0 -> 10 -> 4 -> download Ice -> 7 -> download main -> 0 ]",
        "Sending_Bin                 [ send Ice or FW main bin ]",
        "DownFW                      [ downfw 1 fc 1 -> download main -> 0 ]",
        "ChangeFW_no_reboot          [ esmain -> ksi -> reboot 0 -> 7 -> download main ]"
        ]
    print("Chose mode")
    for i in range(len(mode_list)):
        print(i," : ",mode_list[i])
    chose = input("Enter default [0] : ")
    if not chose:
        chose = 0
    chose = int(chose)
    if chose==0:
        loop(get_port_list(),"main_"+get_log)
    elif chose==7:
        change_FW_no_reboot(get_log)
    elif chose==6:
        DownFW(get_log)
    elif chose==5:
        Send_Bin(get_log)
    elif chose==4:
        Erase_All_Ice_Main(get_log)
    elif chose==3:
        change_FW(get_log)
    elif chose==2:
        IceToMain(get_log)
    elif chose==1:
        Erase_All(get_log)
    else:
        print(chose)
        print("Error Chose")

# Mode flow function end
##########################################################################################

if __name__=="__main__":
    mode = init_parser()
    get_log = get_log_time()
    
    if mode==Mode.DOWNLOAD:
        IceToMain(get_log)
    elif mode==Mode.ERASEALL:
        Erase_All(get_log)
    elif mode==Mode.CHANGEFW:
        change_FW(get_log)
    elif mode==Mode.ERASEALL_DOWNLOAD:
        Erase_All_Ice_Main(get_log)
    elif mode==Mode.DAILY_MODE:
        Daily(get_log)
    elif mode==Mode.COM:
        com_mode(get_log)