
#
# Analyze Arm Linker Call Graph to select additional data
# (C) 2021
# No Express or Implied Warranty. The script is provided "as is", with all faults...
#

import sys
import re
import linecache
import os

from operator import itemgetter

class Color():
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

class cGenCallGraph():
    """ cGenCallGraph: read the Arm Linker generated text callgraph file and extract functions exceeding a certain stack depth.
    Functions with an unknown size are using the default size of 0, cyclical functions are ignored
    cGenCallGraph(filename, unknwonStackSize=0): analyze the call graph text file
    getMaxStackSize(): return the maximum calcualted stack size for all functions
    getCallList(stackSize, flag = 0): extract all function with a stack size exceeding "stackSize"; it returns an array of dictionaries
                                        with "stack", "path", and "max" entries
                                        flag == 0: not addional path information
                                        flag >= 1: add (U) extension for functions with unknown stack size
                                        flag >= 2: add (stacksize) for each function
                                        flag >= 3: add (R) extension for recusrive functions.
    """
    def getNextState(self, l, s):
        # if l == "Functions with no stack information\n":
        #     return False, 1
        # if l == "Mutually Recursive functions\n":
        #     return False, 2
        # if l == "Function Pointers\n":
        #     return False, 3
        # if l == "Global Symbols\n":
        #     return False, 4
        # if l == "\t\t[Calls]\n":
        #     return False, 5
        # if 5 <= s and l[0] == '\t' and '@' < l[1]: # find function name?
        #     return True, 4
        # if l[0:10] == "\t\t[Address":
        #     return False, 6
        # if l == "\t\t[Called By]\n":
        #     return False, 6
        # return True, s

        pattern_FuncNoSTK = re.compile(r"Functions with no stack information") # need match
        pattern_Recursive = re.compile(r"Mutually Recursive functions") # need match
        pattern_FP        = re.compile(r"Function Pointers") # need match
        pattern_GS        = re.compile(r"Global Symbols") # need match
        pattern_Calls     = re.compile(r"\<BR\>\[Calls\]\<UL\>\<LI\>") # need search
        pattern_Func    = re.compile(r"\<\/a\>(.*)\<\/STRONG\> \((Thumb|ARM), (\d+) bytes, Stack size (\w+) bytes") # need search
        #---pattern_Addr need check & modify???????????????---#
        pattern_Addr      = re.compile(r"\<BR\>\[Address Reference Count : (\d+)\]\<UL\>\<LI\> (\w+\.o)\((\.text\.\w+)|(\.rodata\.\w+)\)") 
        #-----------------------------------------------------#
        # pattern_CalledBy  = re.compile(r"\<BR\>\[Called By\]\<UL\>\<LI\>\<a href=\"#\[\w+\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;(\w+)") # need search
        pattern_CalledBy    = re.compile(r"\<BR\>\[Called By\]\<UL\>\<LI\>\<a href")

        if re.match(pattern_FuncNoSTK, l):
            return False, 1
        if re.match(pattern_Recursive, l):
            return False, 2
        if re.match(pattern_FP, l):
            return False, 3
        if re.match(pattern_GS, l):
            return False, 4
        if re.search(pattern_Calls, l):
            return True, 5
        if re.search(pattern_Func, l): # find function name
            return True, 4
        if re.search(pattern_Addr, l):
            return False, 6
        if re.search(pattern_CalledBy, l):
            return True, 7
        return True, s

    def initLeaf(self):
        for i in self.aSymbol:
            if len(self.aSymbol[i]["calls"]) == 0 or i in self.aRecursive:
                self.aSymbol[i]["maxstack"] = self.aSymbol[i]["stack"] if 0 <= self.aSymbol[i]["stack"] else self.unknownSize
                # if no calls, maxstack = stack itself
    
    # calculate max stack depth each fuction by calls chain
    def calcMaxStack(self, noteList):
        ret = False
        for i in self.aSymbol:
            if self.aSymbol[i]["maxstack"] == -1:
                m = 0
                stk = self.aSymbol[i]["stack"] if 0 <= self.aSymbol[i]["stack"] else self.unknownSize; 

                for j in self.aSymbol[i]["calls"]:
                    if m == -1 or self.aSymbol[j]["maxstack"] == -1:
                        m = -1;
                    else:
                        m = max(stk + self.aSymbol[j]["maxstack"], m)
                if m != -1:
                    self.aSymbol[i]["maxstack"] = m
                    ret = True
        return ret;

    def getMaxStackSize(self):
        ret = 0;
        for i in self.aSymbol:
            ret = max(self.aSymbol[i]["maxstack"], ret)
        return ret

    def getMaxFunctionStackSize(self, f):
        return self.aSymbol[f]["maxstack"] if f in self.aSymbol else -1

    def getFunctionStackDepth(self):
        ret = {}
        m = self.getMaxStackSize()
        for i in self.aSymbol:
            if m == self.aSymbol[i]["maxstack"]:
                if not m in ret:
                    ret[m] = []
                ret[m].append(i)
        for i in self.aPointer:
            if i in self.aSymbol:
                m = self.aSymbol[i]["maxstack"]
                if not m in ret:
                    ret[m] = []
                ret[m].append(i)
        return ret

    # get true call chain
    def getCallgraph(self, name):
        if 0 == len(self.aSymbol[name]["calls"]):
            ret = [[name]]
        else:
            ret = []
            for i in self.aSymbol[name]["calls"]:
                if i in self.aRecursive:
                    ret.append([name + " ..."])
                else:
                    r = self.getCallgraph(i);
                    for j in r:
                        ret.append([name] + j)
        return ret

    def getMaxCallgraph(self, name):
        if 0 == len(self.aSymbol[name]["calls"]):
            ret = [[name]]
        else:
            ret = []
            sz = 0
            # det the max stack size 
            for i in self.aSymbol[name]["calls"]:
                sz = self.aSymbol[i]["maxstack"] if sz < self.aSymbol[i]["maxstack"] else sz 
            for i in self.aSymbol[name]["calls"]:
                if sz == self.aSymbol[i]["maxstack"]:
                    if i in self.aRecursive:
                        ret.append([name + " ..."])
                    else:
                        r = self.getCallgraph(i);
                        for j in r:
                            ret.append([name] + j)
        return ret

    def getStackSize(self, aSym):
        ret = 0
        for i in aSym:
            if i in self.aSymbol:
                if -1 == self.aSymbol[i]['stack']:
                    ret = ret + self.unknownSize
                else:
                    ret = ret + self.aSymbol[i]['stack']
        return ret

    def getCallList(self, sz, flag):
        """getCallList(stackSize, flag):
            stackSize: build a list of function exceeding this stack size
            flag: 0 no additian information
                  1 add U extension for functions with unknown stack size
                  2 stack function stack size
                  3 add C extension for recursive function
        """
        ret = []
        stackSize = self.getFunctionStackDepth() # {9912: ['CmdDdrParamLoad'], 0: ['AddToCharBuffer', 'MemReadU16', 'MemReadU32', 'MemReadU8'], 152: ['Debug_Printf'], 312: ['FirmwareImage_UpdateLoader'], 8: ['PutCharUart']}
        for i in stackSize:
            if sz <= i:
                for j in stackSize[i]:
                    for k in self.getCallgraph(j):
                        s = self.getStackSize(k)
                        if sz <= s:
                            p = ""
                            for l in k:
                                p = l if p == "" else p + " => " + l

                                if 0 < flag:
                                    strExt = "C" if 2 < flag and l in self.aRecursive else ""
                                    if self.aSymbol[l]["stack"] == -1:
                                        p = p + "(U" + strExt + ")"
                                    elif 1 < flag:
                                        p = p + "(" + str(self.aSymbol[l]["stack"]) + strExt + ")"
                            ret.append({'stack' : s, "path" : p, "max": self.aSymbol[k[0]]["maxstack"], "entry" : k[0]})
        return ret;

    def getPointerList(self, symPattern):
        "getPointerList(symPattern): return a list of indirect called functions matching the given pattern"
        aRet = []
        for i in self.aPointer:
            if re.match(symPattern, i) != None:
                aRet.append(i)
        return aRet

    def getMaxStackSizeForFunction(self, sym):
        """getMaxStackSizeForFunction(sym): return a list of all paths with the maximum depth
              sym: symbol name
              return: stackSize, array of call paths
        """
        aRet = []
        max = 0;
        funcStack = self.aSymbol[sym]["stack"]
        for i in self.aSymbol[sym]["calls"]:
            v = self.aSymbol[i]["maxstack"]
            max = v if max < v else max
        for i in self.aSymbol[sym]["calls"]:
            if max == self.aSymbol[i]["maxstack"]:
                if i in self.aPointer:
                    aRet.append(sym + "(" + str(funcStack) + ")")
                else:
                    s, l = self.getMaxStackSizeForFunction(i);
                    for s in l:
                        # aRet.append(sym + " => " + s)
                        aRet.append(sym + "(" + str(funcStack) + ")" + " => " + s )
        if len(aRet) == 0:
            # aRet.append(sym)
            aRet.append(sym + "(" + str(funcStack) + ")")
        return self.aSymbol[sym]["maxstack"], aRet

    def printDictionary(self):
        for i in self.aSymbol:
            print(str(i) + " : ")
            print(self.aSymbol[i])

    # def checkStackSize(self, src, stkFile, conditionStr):
    def checkStackSize(self, src, stkFile, stkLimit, depLimit, depLimitMon, sysStkLimit, callListFile):
        monTaskExist     = False
        object_list      = []
        self.sorted_data = []
        index            = 0
        outFile          = open(stkFile, "w")
        outFile1         = open(callListFile, "a+")

        # resort dictionary by code size
        self.sorted_data = sorted(self.aSymbol.items(), key=lambda x: int(x[1]["codesize"]), reverse=True)
        self.aSymbol = dict(self.sorted_data)
        
        outFile1.write(stkFile + ':\n\n')
        for i in self.aSymbol:
            funcName = i
            armSect  = self.aSymbol[i]["armsect"]
            codeSize = self.aSymbol[i]["codesize"]
            stkSize  = self.aSymbol[i]["stack"]
            depth    = self.aSymbol[i]["maxstack"]
            objName  = self.aSymbol[i]["obj"]
            codeSect = self.aSymbol[i]["codesect"]

            if (funcName[0:3] == "Mon") | (i == "Data0Mon_StartTask") | (i == "LutMon_StartTask") | (i == "Data1Mon_StartTask") | (i == "MediaMon_StartTask") | (i == "BufferMon_StartTask"):
                depth_limit_check = int(depLimitMon)
                monTaskExist = True
            elif self.aSymbol[i]["callbymain"] == True:
                depth_limit_check = int(sysStkLimit)
            else:
                depth_limit_check = int(depLimit)

            if self.aSymbol[i]["stack"] > int(stkLimit):
                # if index == 0:
                #     print (stkFile+':')
                index = index + 1
                Color.prRed ("  (%d) %35s => Stack: %4s Bytes, warning %4s" % (index, funcName.rjust(35,'-'), stkSize, stkLimit))

            if self.aSymbol[i]["maxstack"] > int(depth_limit_check * 0.8):
                # if index == 0:
                #     print (stkFile+':')
                index = index + 1
                Color.prYellow ("  (%d) %35s => MaxDepth: %4s Bytes, warning: %4s, limit: %4s" % (index, funcName.rjust(35,'-'), depth, int(depth_limit_check * 0.8), depth_limit_check))
                outFile1.write("  (%d) %35s => MaxDepth: %4s Bytes, warning: %4s, limit: %4s \n\n" % (index, funcName.rjust(35,'-'), depth, int(depth_limit_check * 0.8), depth_limit_check))
                depValue, callList = self.getMaxStackSizeForFunction(i)
                # print(callList)
                for item in range(len(callList)):
                    outFile1.write(str(callList[item]) + '\n\n')

            outFile.write("[%40s] => Code Size(%5s): %4s Bytes, Stack Size: %3s Bytes Max Stack Depth: %4s Bytes (%s)\n" % (funcName, armSect, codeSize, stkSize, depth, codeSect))

            obj = None
            for old_obj in object_list:
                if old_obj[0] == objName:
                    obj = old_obj
                    break

            if obj == None:
                obj = [objName, 0, 0, 0]
                object_list.append(obj)

            if codeSect == 'code_itcm' or codeSect == 'code_dtcm':
                obj[1] += int(codeSize)
            elif codeSect == 'code_dram':
                obj[2] += int(codeSize)
            else:
                obj[3] += int(codeSize)

        if monTaskExist == 0:
            if (src == '_out/Cluster2/bin/Cluster2_Core0.htm') | (src == '_out/Cluster2/bin/Cluster2_Core1.htm'):
                # print('There is no MonTask in ' + src)
                print('  There is no MonTask in this core')
            else:
                print('  No monitor task finded in this core, need to check task name')
    
        # dump object size summary
        outFile.write("\n")
        object_list.sort(key=itemgetter(1), reverse=True)

        for obj in object_list:
                outFile.write("[%40s] => SRAM: %5d Bytes DRAM: %5d Bytes Other: %5d Bytes\n" % (obj[0], obj[1], obj[2], obj[3]))
                # check section? not ready, wait open
                # ===============================================
                # if chksec:
                #     for sys_obj in sys_list:
                #         # check if object in watch list and dram code size is non-zero
                #         if sys_obj == obj[0] and obj[2]:
                #             if index == 0:
                #                 print (dest+':')
                #             index = index + 1
                #             Color.prCyan ("  (%d) %35s => panic!!! DRAM code %4d Bytes" % (index, obj[0].rjust(35,'-'), obj[2]))
                # ===============================================
        outFile.close()
        outFile1.close()

    def getFstCondition(self, line):
        item = line.split()
        cnt = len(item)
        if cnt >= 5 and item[0][0:2] == "0x" and item[-2][0] == "B" and item[-1][0] == "r" and len(item[-1]) <= 4:
            return True, item[4], 10
        return False, 0, 0

    def checkUpwordLines(self, lineList, register):
        findMovWord = False
        for i in range(len(lineList)):
            item = lineList[i].split()
            cnt = len(item)
            if cnt >= 5 and item[0][0:2] == "0x" and item[-2] == "MOVT" and i != 1:
                rgstAndAddr = item[-1].split(",#")
                if rgstAndAddr[0] == register:
                    addrH = "%04x" % int(rgstAndAddr[1], 16)
                    findMovWord = True
                    # print(lineList[0].split())
                    # print(lineList[i].split())
                    continue
            
            if cnt >= 5 and item[0][0:2] == "0x" and item[-2][0:3] == "MOV" and i != 2:
                rgstAndAddr = item[-1].split(",#")
                if rgstAndAddr[0] == register and findMovWord == True:
                    addrL = "%04x" % int(rgstAndAddr[1], 16)
                    addr = "0x%08x" % int(addrH + addrL, 16)
                    # print("address = " + addr)
                    return addr
            if cnt <= 1: # for M7 case, if search region have a function name, break the loop
                break
    
    def getTblNameAndCallBy(self, lstFile, funcTblAddr, findRefer):
        callBy  = []
        tblName = None
        with open(lstFile, "r") as srcFile:
            for line in srcFile.readlines():
                item = line.split()
                cnt = len(item)
                # the condition of table name here is contains only char and number 
                if cnt >= 5 and item[1] == funcTblAddr and item[0].isalnum():
                    tblName = item[0]
                    # print("tbl name = " + tblName)
                    break

        # flag to control if we need to check refers condition in txtFile
        if findRefer:
            with open(lstFile, "r") as srcFile:
                for line in srcFile.readlines():
                    item = line.split()
                    cnt = len(item)
                    if cnt == 6 and item[1] == "refers" and item[-1] == tblName:
                        callByFunc = item[0].split(".text.")
                        if len(callByFunc) == 2:
                            callByFunc = callByFunc[1].strip(")")
                            callBy.append(callByFunc)
                        else:
                            continue
            # print("tbl name = " + tblName)
            # print("call by : " + str(callBy))
        return tblName, callBy

    def getCallSrcFunc(self, fn, lineIdx):
        resultFound = False
        callSrcFunc = None
        # search key words upward untill find target
        while resultFound == False and lineIdx != 0:
            lineIdx = lineIdx - 1
            line = linecache.getline(fn, lineIdx)
            item = line.split()
            cnt = len(item)
            if line[0:10] == "** Section":
                return "NOTFOUND"
            if cnt == 1 and item[0][0] != "$" and item[0][0] != ".":
                if item[0][0:8] == "__tagsym":
                    continue
                callSrcFunc = item[0]
                resultFound = True
                return callSrcFunc

    def genFPtrListFromTXT(self, txtFile, lstFile, FPtrFile):
        # self.funcTblDic = {} # A dictionary contains all function table in one txtFile, Debug Use1
        fTblNameTemp    = []
        rstFound        = False
        register        = None
        callSrcFunc     = None
        funcNameTemp    = None
        numOfTotalLines = 0
        numOfSrhLines   = 0

        outFile = open(FPtrFile, "a+")
        outFile.write("  ===================================================")
        outFile.write("\n  " + txtFile + ":\n")

        # calculate total line numbers of inF
        with open(txtFile, "r") as inF:
            numOfTotalLines = sum(1 for lines in inF)
        # read everylines in txtFile
        for i in range(numOfTotalLines):
            line = linecache.getline(txtFile, i)
            rstFound, register, numOfSrhLines = self.getFstCondition(line)
            if rstFound:

                callSrcFunc = self.getCallSrcFunc(txtFile, i)
                if callSrcFunc == "NOTFOUND":
                    continue
                elif callSrcFunc != "NOTFOUND" and callSrcFunc != funcNameTemp and callSrcFunc[0].isalnum():
                    outFile.write("\t---------------------------------------------\n")
                    outFile.write("\t> " + callSrcFunc + "\n")
                    fTblNameTemp = []
                    
                # record (numOfSrhLines) lines backward from key line to lineList for searching keyword and address
                # numOfSrhLines : number of lines to search backward in txt file
                lineList = []
                for j in range(numOfSrhLines): 
                    line = linecache.getline(txtFile, i - j)
                    lineList.append(line)
                
                # find address combine format upward
                funcTblAddr = self.checkUpwordLines(lineList, register)
                if funcTblAddr:
                    funcTblName, callBy = self.getTblNameAndCallBy(lstFile, funcTblAddr, False)

                    # a function table exist at the found address                    
                    if funcTblName:
                        #======================= Debug Use1 =======================
                        # if funcTblName not in self.funcTblDic:
                        #     self.funcTblDic[funcTblName] = {"startAddr" : funcTblAddr, "calledBy" : callBy}    
                        # if callSrcFunc not in self.funcTblDic[funcTblName]["calledBy"]:
                        #     self.funcTblDic[funcTblName]["calledBy"].append(callSrcFunc)
                        #==========================================================

                        # record the situation that FP is called, but don't record repeatedly
                        if funcTblName not in fTblNameTemp:
                            outFile.write("\t\tFunctionTable (or Register): " + funcTblName + "\n")
                            fTblNameTemp.append(funcTblName)
                            tblFuncList = self.getFTblFuncList(txtFile, lstFile, funcTblName)
                            for i in tblFuncList:
                                outFile.write("\t\t\t" + i + "\n")
                            # if tblFuncList == []:
                                # print("\t[ > " + callSrcFunc + " ] call item : \"" + funcTblName + "\" need to check (register or lack of functions)!")

                    # no function table found at found address
                    elif funcTblName == None and callSrcFunc != funcNameTemp and callSrcFunc[0].isalnum():
                        outFile.write("\t\tFunctionPointer:\n")

                # no tbl address found => branch occur but no address
                elif funcTblAddr == None and callSrcFunc != funcNameTemp and callSrcFunc[0].isalnum():
                    outFile.write("\t\tFunctionPointer:\n")

            # making sure not to record same function repeatedly
            funcNameTemp = callSrcFunc

        # ============= print function table dictionary =============
        # if self.funcTblDic != {}:
        #     for i in self.funcTblDic:
        #         print("  " + str(i) + " : ")
        #         print("\t" + str(self.funcTblDic[i]))
        #         # outFile.write("  " + i + "\n")
        #         # outFile.write("\tFunctions:\n\n")
        # else:
        #     print("\tno Function Table found")
        # ===========================================================
        outFile.write("\t---------------------------------------------\n")
        outFile.close()

    # getting functions in function table by searching in txtFile
    def getFTblFuncList(self, txtFile, lstFile, fTblName):
        funcAddrList = []
        funcList     = []
        tblFound     = False

        # search fnction table and record the functions addr contained in tbl to funcAddrList
        with open(txtFile, "r") as TXTFile:
            for line in TXTFile.readlines():
                item = line.split()
                cnt = len(item)
                if cnt == 1 and item[0] == fTblName:
                    tblFound = True
                    continue

                # to filter the value in txtFile not points to a address of fuction
                if tblFound and cnt >= 5 and item[0][0:2] == "0x" and int(item[1], 16) >= 256:
                    funcAddrList.append(item[1])
                if tblFound and cnt == 1 and cnt != fTblName:
                    break

        # finding functions in lstFile by address found in txtFile
        with open(lstFile, "r") as LSTFile:
            foundCnt = 0
            for line in LSTFile.readlines():
                item = line.split()
                cnt = len(item)
                if cnt >= 5:
                    if item[1][2:] in funcAddrList:
                        if ("[" not in item[0]) and ("__" not in item[0]) and ("$" not in item[0]) and ("." not in item[0]):
                            foundCnt = foundCnt + 1
                            funcList.append(item[0])
                            if foundCnt == len(funcAddrList):
                                break
        return funcList

    # ==== read funcPtrList and add function to call chains ====
    def inputFPtrCallChain(self, genList, maintList, txtFile):
        fileFound    = False
        ptrAndTblTag = False
        func         = None
        srcList = [maintList, genList] # for iteration

        # ==== for function compare ====
        funcListM = []
        funcListG = []

        # === for call item checking ====
        funcsNoCallItem = []
        callItemFound   = False

        for src in srcList:
            fileFound    = False
            funcList = []
            with open(src, "r") as srcFile:
                for line in srcFile.readlines():
                    line = line.strip()
                    item = line.split()
                    cnt = len(item)
                    if fileFound == False and line.rstrip(':') == txtFile:
                        fileFound = True
                    elif fileFound and line[0:4] == "====":
                        fileFound = False
                        break
                    elif line[0:2] == "--":
                        # ==== record the functions need to update
                        if src == maintainList and callItemFound == False and func and ptrAndTblTag == True:
                            funcsNoCallItem.append(func)
                        callItemFound = False
                        func = None
                        ptrAndTblTag = False
                    elif fileFound and ptrAndTblTag == False and line[0] == ">":
                        func = item[1]
                        # ==== record functions for comparing with maintainList ====
                        funcList.append(item[1])
                    elif fileFound and func and ptrAndTblTag == False and (item[0] == "FunctionPointer:" or item[0] == "FunctionTable"):
                        ptrAndTblTag = True
                    elif fileFound and func and ptrAndTblTag and item[0] != "FunctionPointer:" and item[0] != "FunctionTable" and item[0] != ">" and line[0:4] != "====":
                        # ==== flag to record the function found has call item ====
                        callItemFound = True
                        if func in self.aSymbol:
                            if (item[0] in self.aSymbol) and (item[0] not in self.aSymbol[func]["calls"]):
                                self.aSymbol[func]["calls"].append(item[0])
                                if src == genList:
                                    print("\t[ > " + func + " ] Call item : \"" + item[0] + "\" is ADDED, please update MaintFPtrList.txt")
                            elif item[0] not in self.aSymbol:
                                print("\t[ > " + func + " ] call item : \"" + item[0] + "\" is NOT EXIST, please delete call item in MaintFPtrList.txt")

            # ==== Record function list by core, to check function add/delete ====
            if src == maintainList:
                funcListM = funcList
            if src == generatedList:
                funcListG = funcList

        # ==== compare function list between 2 list file ====
        diffM = set(funcListM).difference(set(funcListG))
        # if diffM:
        #     print("    MaintainList additional function :  " + str(diffM))
        diffG = set(funcListG).difference(set(funcListM))
        if diffG:
            print("    GeneratedList additional function : " + str(diffG))
        diff = list(diffM.union(diffG))
        # print("diff = " + str(diff))
        # if diff:
        #     print("  Please update [ > funcName ] in maintain List file : " + maintainList)

        # ==== note user functions without call item ====
        if funcsNoCallItem != []:
            print("  Functions need to update call item : ")
            print("\t" + str(funcsNoCallItem))

        # ==== initial function dictionary ====
        self.initLeaf()
        changed = True
        noteList = []
        while changed:
            changed = self.calcMaxStack(noteList)
        return

    def compareFuncPtrList(self, txtFile, maintainList, generatedList):
        fileFound = False
        funcListM = []
        funcListG = []
        srcList   = [maintainList, generatedList] # for iteration

        # ==================== check funciton list ====================
        # # scan maintainList and record functions to funcListM by core
        for srcFile in srcList:
            fileFound = False
            funcList = []
            with open(srcFile, "r") as src:
                for line in src.readlines():
                    line = line.strip()
                    item = line.split()
                    if fileFound == False and line.rstrip(':') == txtFile:
                        fileFound = True
                    elif fileFound and item[0][0:4] == "====":
                        fileFound = False
                        break
                    elif fileFound and item[0] == ">":
                        funcList.append(item[1])
            if srcFile == maintainList:
                funcListM = funcList
            if srcFile == generatedList:
                funcListG = funcList

        # print("M = " + str(funcListM))
        # print("G = " + str(funcListG))
        diff1 = set(funcListM).difference(set(funcListG))
        if diff1:
            print("  MaintainList additional function :  " + str(diff1))
        diff2 = set(funcListG).difference(set(funcListM))
        if diff2:
            print("  GeneratedList additional function : " + str(diff2))
        diff = list(diff1.union(diff2))
        # print("diff = " + str(diff))
        if diff:
            print("  Please update [ > fuctions ] Maintain List file : " + maintainList)

    def __init__(self, fn, unknsz = 0):
        """__init(filename, unknownStackSize): analyze the callgraph file and collect function winformation with call graph and stack size
        aNoStack: without any stack size 
        aRecursive: recursive function
        aPointer: list of indirect called functions
        aSymbol: information about the function symbol
                 "stack": stack allocation for this function, if -1, the stack size is unknown
                 "maxstack": maximum stack requirement
                 "calls": function called by this function
        """
        inF = open(fn, "r")
        state = 0;
        self.aNoStack    = {}
        self.aRecursive  = {}
        self.aPointer    = {}
        self.aSymbol     = {}
        self.unknownSize = unknsz

        pattern_FuncNoSTK    = re.compile(r"\<LI\>\<a href=\"#\[(\w+)\]\"\>(\w+)\</a\>")
        pattern_Recursive    = re.compile(r"\<LI\>\<a href=\"#\[(\w+)\]\"\>(\w+)\</a\>&nbsp;&nbsp;&nbsp;&rArr;&nbsp;&nbsp;&nbsp;\<a href=\"#\[(\w+)\]\"\>(\w+)\</a\>\<BR\>")
        pattern_FP           = re.compile(r"\<LI\>\<a href=\"#\[(\w+)\]\"\>(\w+)\</a\> from (\w+)\.o\(\.text\.(\w+)\) referenced")
        pattern_Func         = re.compile(r"\<\/a\>(.*)\<\/STRONG\> \((Thumb|ARM), (\d+) bytes, Stack size (\w+) bytes, (\w+\.o)\((\w+|\.text\.\w+|.*)\)")
        pattern_Calls        = re.compile(r"\<LI\>\<a href=\"#\[(\w+)\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;(\w+)")
        # pattern_Calls_except = re.compile(r"\<LI\>\<a href=\"#\[(\w+)\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;(\w+) \(via BLX\)")
        parrern_CalledByMain = re.compile(r"\<LI\>\<a href=\"#\[12\]\"\>&gt;&gt;\</a\>&nbsp;&nbsp;&nbsp;main")
        
        funcName = None
        for l in inF.readlines():
            flg, state= self.getNextState(l, state)
            if flg:
                if state == 1 and re.search(pattern_FuncNoSTK, l):
                    content = re.search(pattern_FuncNoSTK, l)
                    self.aNoStack[content.group(2)] = 1;
                elif state == 2 and re.search(pattern_Recursive, l):
                    content = re.search(pattern_Recursive, l)
                    self.aRecursive[content.group(2)] = 1;
                elif state == 3 and re.search(pattern_FP, l):
                    content = re.search(pattern_FP, l)
                    self.aPointer[content.group(2)] = 1;
                elif state == 4 and re.search(pattern_Func, l):
                    content  = re.search(pattern_Func, l)
                    funcName = content.group(1) # function name
                    armSect  = content.group(2) # arm section
                    codeSize = content.group(3) # code size
                    stkSize  = content.group(4) # stack size
                    obj      = content.group(5) # objective
                    codeSect = content.group(6) # code section
                    if stkSize.isnumeric(): # check the "stack" number is a value, input dictionary value each function if stack size exist
                        self.aSymbol[funcName] = {"armsect" : armSect, "codesize" : codeSize, "stack" : int(stkSize), "calls" : [], "maxstack" : -1, "obj" : obj, "codesect" : codeSect, "callbymain" : False}
                    else:
                        self.aSymbol[funcName] = {"armsect" : armSect, "codesize" : codeSize, "stack" : -1,           "calls" : [], "maxstack" : -1, "obj" : obj, "codesect" : codeSect, "callbymain" : False}
                # elif state == 5 and re.search(pattern_Calls, l) and (re.search(pattern_Calls_except, l) == None):
                elif state == 5 and re.search(pattern_Calls, l):
                    content = re.search(pattern_Calls, l)
                    self.aSymbol[funcName]["calls"].append(content.group(2))
                elif state == 7 and re.search(parrern_CalledByMain, l):
                    content = re.search(parrern_CalledByMain, l)
                    self.aSymbol[funcName]["callbymain"] = True

        inF.close()
        # self.initLeaf()
        # changed = True
        # while changed:
        #     changed = self.calcMaxStack()

if len(sys.argv) < 2:
    print("Usage python genCallGraph.py <callgraph text file> [additional function]*")
    print("<callgraph text file>: this file is generated by the Arm Linker")
    print("[additional function]: regular expresion for function names to be added to the max call stack caculation (e.g. interupt handler")
else:
    val = cGenCallGraph(sys.argv[1], 0)

    #1-----calculate max depth in one HTML file-----#
    # callGraph = val.getCallList(val.getMaxStackSize(), 3)

    # ===== indicate file paths =====
    maintainList  = os.getcwd() + "/Build/MaintFPtrList.txt"
    generatedList = os.getcwd() + "/_out/funcPtrList.txt"
    callListFile  = os.getcwd() + "/_out/stackCallList.txt"

    print("==========================================================================")
    print(sys.argv[2] + ":\n")
    val.genFPtrListFromTXT(sys.argv[7], sys.argv[8], generatedList)
    # val.compareFuncPtrList(sys.argv[7], maintainList, generatedList)
    val.inputFPtrCallChain(generatedList, maintainList, sys.argv[7])
    print()
    val.checkStackSize(sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5], sys.argv[6], callListFile)
    print()

    # ===== for checking call chain item =====
    # if sys.argv[8][-7:] == "SBL.lst":
    #     val.printDictionary()

    # 1===== print dictionary of search result =====
    # for i in callGraph:
    #     stackSum = i["max"]
    #     print(i["max"], i["path"]);

    # for i in sys.argv[2:]:
    #     for j in val.getPointerList(i if i[0] != "*" else "." + i):
    #         ms, l = val.getMaxStackSizeForFunction(j)
    #         stackSum += ms
    #         for k in l:
    #             if ms != 0:
    #                 print(str(ms) + ": " + k)

    # print("Total Stack Sizes: " + str(stackSum))

