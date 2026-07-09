import sys
import os
"""
// -----------------How to make a signed Ehsm BcmPie in secure boot:-------------------
cd to Build/PSTS
python3 sign.py -in_file ../../Hal/B0/Src/Ehsm/BcmPie/bcm_pie_with_header_1A508032_09010103.rom -in_key ../rsa3072_three.pem -format timv4_mo -ds_alg pkcs2p2 -token_length 8 -token 0x5A5A5A5A5A5A5A5A -hash sha256 -tim_version 0x100 -key_id 0x03000000 -woking ../../Hal/B0/Src/Ehsm/BcmPie/ -out_file signed_bcm_pie_pkcs2.2_2k_1A508032_09010103.rom
// -----------------see Build/PSTS/PSTS_Users_guide.docx-------------------------------
// python3 sign.py                                                                  => append RSAT and DSNT tim block for PieRom
// -in_file ../../Hal/B0/Src/Ehsm/BcmPie/bcm_pie_with_header_1A508032_09010103.rom  => this is the pure PieRom API without signed, called legacy erom
// -in_key ../rsa3072_three.pem                                                  => the secure boot signing key we use
// -format timv4_mo                                                                 => mo: message only, which only signs the PieRom data, not including RSAT
// -out_file signed_bcm_pie_pkcs2.2_2k_1A508032_09010103.rom                        => use this new file in RomToCodeConverter4Vega.py
// -ds_alg pkcs2p2 ========================================================|
// -token_length 8 --------------------------------------------------------|
// -token 0x5A5A5A5A5A5A5A5A ----------------------------------------------|
// -hash sha256 ------------------------- Follow how FW.bin was signed-----|
// -tim_version 0x100 -----------------------------------------------------|
// -key_id 0x03000000 ======================================================|        => correspond with rsa key id and fill into bit [26:23]
// -woking ../../Hal/B0/Src/Ehsm/BcmPie/ 
///
"""
inputRom = "signed_bcm_pie_pkcs2.2_2k_1A508032_09010103.rom"
outputSourceHeader = "BcmPie.h"

marvellLogo = '''
/*-----------------------------------------------------------------------------

   Copyright (c) 2020-2022 Marvell. All rights reserved.
   The following file is subject to the limited use license agreement by and
   between Marvell and you, your employer or other entity on behalf of whom
   you act. In the absence of such license agreement the following file is
   subject to Marvell's standard Limited Use License Agreement.

-----------------------------------------------------------------------------*/'''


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
        line = line + '#include "SecurityTypes.h"\n'
        fwriteC.writelines(line)

        line = marvellVariableDef + "\n"
        fwriteC.writelines(line)

        line = "__ALIGNED(8) uint8_t bcmPieRom[{}] =\n".format(len(bytes))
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
