import sys
import os

inputRom = "signed_bcm_pie_pkcs2.2_4k_debug.rom"
outputSourceHeader = "BcmPie.h"

marvellLogo = """
//-----------------------------------------------------------------------------
//
// Copyright (c) 2021 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------
"""

marvellFileDef = """
//=============================================================================
//
//! @file  {}
//! @brief
//!
//=============================================================================
"""

marvellVariableDef = """
//-----------------------------------------------------------------------------
//  Member Variable Definitions
//-----------------------------------------------------------------------------
"""

marvellIncludeFileDef = """
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
"""

def Rom2CodeConverter():
    global inputRom, outputSourceHeader

    if not os.path.isfile(inputRom):
        print("!!!{} is not exist! Please modify the inputRom variable in the {}".format(inputRom, sys.argv[0]))
        return

    bytes = None
    with open(inputRom, "rb") as f:
        bytes = f.read()

    # Generate Header
    with open(outputSourceHeader, "w") as fwriteC:
        line = marvellLogo + marvellFileDef.format(outputSourceHeader) + "\n"
        line = line + "#pragma once" + '\n'
        line = line + marvellIncludeFileDef + '\n'
        line = line + '#include "SysTypes.h"\n'
        line = line + 'MODULE_SECTION_RODATA_SLOWEST\n'
        
        fwriteC.writelines(line)

        line = marvellVariableDef + "\n"
        fwriteC.writelines(line)

        line = "__attribute__((aligned(8))) uint8_t bcmPieRom[{}] =\n".format(len(bytes))
        line = line + '{\n'
        fwriteC.writelines(line)

        for idx in range(0, len(bytes)-16, 16):
            line = "0x{:02x},0x{:02x},0x{:02x},0x{:02x},".format(bytes[idx+0],bytes[idx+1],bytes[idx+2],bytes[idx+3])
            line = line + "0x{:02x},0x{:02x},0x{:02x},0x{:02x},".format(bytes[idx+4],bytes[idx+5],bytes[idx+6],bytes[idx+7])
            line = line + "0x{:02x},0x{:02x},0x{:02x},0x{:02x},".format(bytes[idx+8],bytes[idx+9],bytes[idx+10],bytes[idx+11])
            line = line + "0x{:02x},0x{:02x},0x{:02x},0x{:02x},".format(bytes[idx+12],bytes[idx+13],bytes[idx+14],bytes[idx+15])
            line = line + "\n"
            fwriteC.writelines(line)

        lastLineIdx = (len(bytes) // 16) * 16

        # Handle the last line
        line = ''
        for idx in range(lastLineIdx, len(bytes)):
            line = line + "0x{:02x},".format(bytes[idx])
        line = line + "\n"
        fwriteC.writelines(line)

        line = "};" + '\n\n\n'
        fwriteC.writelines(line)

    print("Success to convert {0} to {1}".format(inputRom, outputSourceHeader))

if __name__ == "__main__":
    Rom2CodeConverter()
