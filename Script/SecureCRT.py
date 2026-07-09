import os
import re
import time

OutputDir = os.path.dirname(os.path.abspath(__file__))
ScriptDir = os.path.dirname(os.path.abspath(__file__))

#####################  ClearUartRx    #####################
def ClearUartRx():
    ClearUart_MaxRetry = 2
    ClearUart_Timeout  = 3

    retry = 0
    for retry in range(ClearUart_MaxRetry):
        crt.Screen.Send(chr(13))
        crt.Screen.WaitForString("MON>", ClearUart_Timeout)

####################  SecureCRTScripts  ###################
class SecureCRTScripts():
    def __init__(self):
        self.orgLogPath = crt.Session.LogFileName

        self.OptionList = [{'info':'Download FW',          'fptr':self.DownFw},
                           {'info':'Exit (Default)',       'fptr':self.Quit}]

        self.MenuList()

    def SaveLog(self, outPath, enable):
        if crt.Session.Logging:
            crt.Session.Log(False)

        if enable:
            crt.Session.LogFileName = outPath
            crt.Session.Log(True, False)
        else:
            crt.Session.LogFileName = self.orgLogPath

    def MenuList(self):
        menuStr = ''

        for obj in self.OptionList:
            menuStr += '%s) %s\n' % (self.OptionList.index(obj), obj['info'])

        option = crt.Dialog.Prompt(menuStr)

        if option == '' or int(option) > len(self.OptionList):
            return
        else:
            self.OptionList[int(option)]['fptr']()

        self.Quit()

    def DownFw(self):
        DFW_KeyWord_Eldora = "[VERS] SoC|Eldora"
        DFW_KeyWord_Zao    = "[VERS] SoC|Zao"
        DFW_KeyWord_Vail   = "[VERS] SoC|Bravera SC5(1333)"
        DFW_KeyWord_Pass   = "[LDFW] Pass ^_^"
        DFW_KeyWord_Fail   = "[HMOD] Fail"
        DFW_FwDir          = os.path.split(ScriptDir)[0]
        DFW_MaxRetry       = 1
        DFW_Timeout        = 60

        #Check Soc & Fw File
        ClearUartRx()
        crt.Screen.Send("Version" + chr(13))
        crt.Screen.WaitForStrings([DFW_KeyWord_Eldora, DFW_KeyWord_Zao, DFW_KeyWord_Vail], 2)
        result = crt.Screen.MatchIndex

        if result == 1:
            DFW_FwDir = os.path.join(DFW_FwDir, "Bin", "Eldora.bin")
        elif result == 2:
            DFW_FwDir = os.path.join(DFW_FwDir, "Bin", "Zao.bin")
        elif result == 3:
            DFW_FwDir = os.path.join(DFW_FwDir, "Bin", "Vail.dfw")
        else:
            crt.Dialog.MessageBox("Error: Soc Chk Fail")
            return

        if os.path.isfile(DFW_FwDir) == False:
            crt.Dialog.MessageBox("Error: Fw File Not Exist")
            return

        result = 0
        retry  = 0

        while (retry < DFW_MaxRetry and result != 1):
            #Sending Fw
            ClearUartRx()
            crt.Screen.Send("DownFw 1 0 1" + chr(13))
            time.sleep(1) # Might Need Sleep for XModem Transfer

            crt.FileTransfer.SendXmodem(DFW_FwDir)

            #Getting DownFw Result
            crt.Screen.WaitForStrings([DFW_KeyWord_Pass, DFW_KeyWord_Fail], DFW_Timeout)
            result = crt.Screen.MatchIndex

            if result != 1:
                retry = retry + 1

        if retry >= DFW_MaxRetry:
            crt.Dialog.MessageBox("Error: Fw Download Fail")

        ClearUartRx()

    def Quit(self):
        return

#########################   Main   ##########################
def Main():
    crt.Screen.Synchronous = False
    ClearUartRx()
    SecureCRTScripts()
    return

####################   Main Script Start  ###################
Main()

####################   Main Script End  #####################
