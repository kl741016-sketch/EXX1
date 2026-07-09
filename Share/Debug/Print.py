import re


Attributes_Functions = {
    'cLogError'     : 'Debug_Printf',
    'cLogWarning'   : 'Debug_Printf',   
    'cLogInfo'      : 'Debug_Printf',      
    'cLogDebug'     : 'Debug_Printf',     
    'cLogAllLevels' : 'Debug_Printf', 
    'cLogNone'      : 'Debug_Printf'
}

warning = \
"""

// =====================================================================================
//
//  Do not modify this file, if you need to change any Debug category's attribute,
//  You should modify "DebugInformation" in "Debug.h", and then this file will recreate
//  when you compiling.
//
// =====================================================================================

"""


defineCategory = \
"""

/***********************************************************************************
*                                                                                  *
* Define Category                                                                  *
*                                                                                  *
***********************************************************************************/

"""


defineFunction = \
"""

/***********************************************************************************
*                                                                                  *
* Define Funtion                                                                   *
*                                                                                  *
***********************************************************************************/

"""

def categoryDef(C, align):
    result=[]
    
    for A, F in Attributes_Functions.items():
        each_print = ['\t#if {category} & {attribute}\n'.format(category=C,attribute=A),
                      '\t\t#define _{category}_{attribute}_printf(...){space}{function}(__VA_ARGS__)\n'.format(category=C, attribute=A, function=F, space=' '*(align - len(C) - len(A))),
                      '\t#else\n',
                      '\t\t#define _{category}_{attribute}_printf(...){space}{parentheses}\n'.format(category=C,attribute=A, space=' '*(align - len(C) - len(A)), parentheses="do{}while(0)"),
                      '\t#endif\n\n'
        ]
        result.extend(each_print)
    return result


if __name__ == "__main__":


    with open('Share/Debug/Debug.h', 'r') as debugFile, open('Share/Debug/Print.h', 'w+') as printFile:
        debugText = ''.join([line for line in debugFile])

        DebugInformation = re.compile(r"DebugInformation[(]\s*(.*?)\s*,\s*(.*?)\s*,\s*(.*?)\s*,\s*(.*?)\s*,\s*(.*?)\s*[)]")
        all_def = DebugInformation.findall(debugText, re.S)

        def_dict = {C:A for C, _, A, _, _ in all_def}

        # Write print.h
        printFile.write(warning)

        # category define
        printFile.write(defineCategory)
        align = max(map(len, def_dict.keys())) + 5
        for key, value in def_dict.items():
            printFile.write('#define {C}{space}({A})\n'.format(C=key,space=' '*(align - len(key)), A=value))
            # printFile.write('#define {C:<30s}({A})\n'.format(C=key, A=value))

        # category's function define
        printFile.write(defineFunction)
        align += max(map(len, Attributes_Functions.keys()))
        for C in def_dict.keys():
            printFile.write('// {category}:\n'.format(category=C))
            printFile.writelines(categoryDef(C, align))