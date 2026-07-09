#!/usr/bin/env python3
# ******************************************************************************
# Copyright (c) 2020 Marvell.  All rights reserved.
# The following file is subject to the limited use license agreement by and
# between Marvell and you, your employer or other entity on behalf of whom
# you act. In the absence of such license agreement the following file is
# subject to Marvell’s standard Limited Use License Agreement
# ******************************************************************************

import json
import os
import base64
import subprocess
import re
import binascii
from pathlib import Path
from subprocess import DEVNULL
import sys
from sys import platform
import datetime
import lzma


def compute_32bit_checksum_old(somebytes):
    '''
    Return 4 values in this order:

        - 32-bit Hex integer of the checksum
        - decimal value of the checksum
        - decimage value of 0-checksum
        - Little-endian bytestream of the 0-checksum value (4-bytes)
    '''
    checksum = 0
    for cc in range(0, len(somebytes), 4):
        checksum += int.from_bytes(somebytes[cc:cc+4], "little")
    neg_checksum = (0 - checksum) & 0xffffffff
    return hex(checksum & 0xffffffff), checksum, neg_checksum, neg_checksum.to_bytes(4, "little")

def compute_32bit_checksum(somebytes):
    '''
    Return 4 values in this order:

        - 32-bit Hex integer of the checksum
        - decimal value of the checksum
        - decimal value of 0-checksum
        - Little-endian bytestream of the 0-checksum value (4-bytes)
    '''
    checksum = 0
    intermediate = 0
    somebytes = pad_bytes_to_alignment(somebytes, 4)
    j = 0
    for cc in range(0, len(somebytes), 1):

        if j == 0:
            intermediate = 0xff & somebytes[cc]
            j += 1
        elif j == 1:
            intermediate += (0xff & somebytes[cc]) * 256
            j += 1
        elif j == 2:
            intermediate += (0xff & somebytes[cc]) * 65536
            j += 1
        elif j == 3:
            intermediate += (0xff & somebytes[cc]) * 16777216
            j = 0
            checksum += intermediate

    neg_checksum = (0 - checksum) & 0xffffffff
    return hex(checksum & 0xffffffff), checksum, neg_checksum, neg_checksum.to_bytes(4, "little")

def equals_ignore_case(string1, string2):
    '''
    Do a case insensitive string comparison
    '''
    if string1.casefold() == string2.casefold():
        return True
    else:
        return False

def message(themessage, severity, inhibit_message):
    '''
    Severity can be "info" or "fatal" where fatal exits the program.
    The inhibit message bool prevents the message from printing. Use for quiet CLI operations.
    '''

    if inhibit_message == True:
        pass
    else:
        if severity == "info":
            print("\nInformation: " + str(themessage))
        elif severity == "fatal":
            print("\nFatal Error: " + str(themessage))
            exit(1)

def input_file_as_string(infile):
    '''
    Open a text file and return it as a string.
    '''
    infile = infile.replace("\"", "")
    if not os.path.exists(infile):
        message("Invalid path to file at: " + str(infile), "fatal", False)
    else:
        with open(infile, "r") as thefile:
            return thefile.read()

def input_file_as_bytes(infile):
    '''
    Open a binary file and return it as a byte stream.
    '''
    infile = infile.replace("\"", "")
    if not os.path.exists(infile):
        message("Invalid path to file at: " + str(infile), "fatal", False)
    else:
        with open(infile, "rb") as thefile:
            return thefile.read()

def output_string_as_file(thestring, outfile):
    '''
    Write string data out to a file.
    '''
    with open(outfile, "w") as thefile:
        thefile.write(thestring)

def output_bytes_as_file(thebytes, outfile):
    '''
    Write a bytestream out as a binary file.
    '''
    with open(outfile, "wb") as thefile:
        thefile.write(thebytes)

def get_file_size(filepath):
    '''
    Return an integer size of file in bytes.
    '''
    filepath = filepath.replace("\"", "")
    return len(input_file_as_bytes(filepath))

def invert_bytestream(thebytes):
    '''
    Return an inverted byte stream.
    '''
    bytelen = len(thebytes)
    revbytes = bytearray(bytelen)
    j = 0

    for i in range(0, bytelen):
        revbytes[j] = thebytes[bytelen -1 - i]
        j += 1

    return revbytes

def convert_int_to_little_endian(theinteger, numbytes):
    '''
    Return a variable sized little-endian byte stream representing an integer.
    '''
    theinteger = int(theinteger)
    return theinteger.to_bytes(numbytes, "little")

def pad_byte_array(inbytes, numberOfBytes):
    '''
    Return a byte array padded with 0x0 to a specified number of bytes.
    If the byte array is smaller or equal to the required number of bytes,
        then just return the original bytestream.
    '''
    pad_bytes = bytearray()
    if len(inbytes) < numberOfBytes:
        numbytes_to_pad = numberOfBytes - len(inbytes)
        for nulls in range(0, numbytes_to_pad):
            pad_bytes += convert_int_to_little_endian(0, 1)
    return inbytes + pad_bytes

def get_delimited_segment(instring, beginstr, endstr):
    '''
    Return a string that is delimited by a beginning string and ending string.
    '''
    index_begin = instring.find(beginstr)
    index_end = instring.find(endstr, index_begin)
    if index_begin >= index_end:
        message("Error in string extraction operation.\nUnable to extract segment between " + beginstr + \
            " and " + endstr + " from string:\n " + instring, "fatal", False)
    return instring[index_begin+len(beginstr):index_end]

def load_json_file(filename):
    '''
    Load a JSON file and return a list or a dictionary variable.
    The JSON file MUST be in the current folder, so specify only the filename and no path.
    '''
    current_app_path = os.path.dirname(__file__)
    full_path = os.path.join(current_app_path, filename)
    data_in = input_file_as_string(full_path)
    return json.loads(data_in)

def convert_data_to_json_file(list_or_dict, json_output_file):
    '''
    Convert a list or a dictionary to a JSON file and write it in the current folder.
    Use the 'load_json_file' method to consume the file and return it to it's original list or dictionary.
    '''
    constructed_json_file = json.dumps(list_or_dict, indent=4)
    current_app_path = os.path.dirname(__file__)
    full_path = os.path.join(current_app_path, json_output_file)
    output_string_as_file(constructed_json_file, full_path)

def decode_base64_to_binary(path_to_file):
    '''
    Return a bytestream containing the data that was encoded as Base64.
    The input is a fully qualified file path.
    '''
    thedata = bytearray()
    base64FileAsText = input_file_as_string(path_to_file)
    try:
        thedata = base64.b64decode(base64FileAsText)
    except:
        message("Attempting to decode Base64 data that is not in Base64 format.", "fatal", False)
    return thedata

def test_if_base64(path_to_file):
    '''
    Return a boolean indicating whether a file can be successfully decoded from Base64 format.
    '''
    try:
        keydatabin = decode_base64_to_binary(path_to_file)
        return True
    except:
        return False

def encode_binary_to_base64(path_to_file):
    '''
    Encode a binary file into a Base64 string and return that string.
    '''
    binary_data = input_file_as_bytes(path_to_file)
    base64String = base64.b64encode(binary_data ).decode('ascii')
    return base64String

def encode_binary_to_raw_hex_string(in_bytes):
    '''
    Return a raw hex string representing the conversion of a bytestream to raw hex.
    '''
    return binascii.hexlify(in_bytes).decode('ascii')

def progress_indicate(quiet_bool):
    if not quiet_bool:
        sys.stdout.write(".")
        sys.stdout.flush()

def find_path(command):
    if hasattr(sys, "getwindowsversion"):
        raise("Only UNIX is supported")
    try:
        return subprocess.check_output(["which", command]).decode().rstrip()
    except subprocess.CalledProcessError as err:
        raise("Could not find %s, make sure it is installed in your distribution, ret: %d" %
              (err.cmd, err.returncode))

def openssl_get_path():
    '''
    Obtains the path of openssl.  On Windows this is specified by the
    OpenSSL_path environment variable.  On Linux it can be assumed to be
    /usr/bin/openssl
    '''
    p = os.getenv("OpenSSL_path")
    if p and os.path.exists(p):
        return p

    p = find_path("openssl")
    if p:
        return p
    raise Exception("Unable to find openssl")

def call_openssl(parameter_list, quiet_bool):
    '''
    Captures the output and returns any messages from Openssl as a string.
    Useful for some OpenSSL commands that only send data to the console and not to a file.
    '''
    parameter_list.insert(0, openssl_get_path())
    parameter_list = list(filter(None, parameter_list))
    if not quiet_bool:
        resultbin = subprocess.check_output(parameter_list)
        return resultbin.decode('utf-8')
    else:
        subprocess.run(parameter_list, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL )

def split_by_whitespace(instring):
    '''
    Split a string by any whitespace characters, typically a single line, into a list of tokens.
    '''
    cleaned_string = re.sub('\s+',' ',instring).strip()
    return cleaned_string.split(" ")

def pad_bytes_to_alignment(thebytes, alignment_bytes):
    '''
    Given a bytestream, pad that stream with 0x0 according to the specified alignment.
    Typically the alignment will be 4 or 8 bytes, but can be any number of bytes.
    '''
    pad_bytes = bytearray(0)
    # determine number of pad bytes
    num_pad_bytes = len(thebytes) % alignment_bytes
    if num_pad_bytes > 0:
        for i in range(0, alignment_bytes - num_pad_bytes):
            pad_bytes += convert_int_to_little_endian(0,1)
    return thebytes + pad_bytes

def universal_return_string_as_int(input_string):
    '''
    Return an integer representing a numeric string that is
        specified as either hex or decimal. Assumes the hex contains a "0x" at the beginning.
    '''
    # if base 10 or hex convert to an integer first
    input_string = str(input_string) # just in case someone hands it a real integer
    input_string = input_string.lower().strip()
    if len(input_string) == 0:
        message("Null string cannot be converted to integer:", "fatal", False)
    if input_string[0:2] == "0x":
        intvalue = int(input_string, 16)
    else:
        intvalue = int(input_string, 10)
    return intvalue

def universal_return_string_to_LE_bytes_and_int(input_string, num_of_bytes):
    '''
    Return a little-endian bytestream and an integer (in that order) representing a numeric string that is
        specified as either hex or decimal. Assumes the hex contains a "0x" at the beginning.
    The length of the returned byte stream is variable.
    '''
    # if base 10 or hex convert to an integer first
    input_string = str(input_string) # just in case someone hands it a real integer
    input_string = input_string.lower().strip()
    if len(input_string) == 0:
        message("Null string cannot be converted to integer:", "fatal", False)

    if input_string[0:2] == "0x":
        try:
            intvalue = int(input_string, 16)
        except:
            message("Invalid HEX number: " + str(input_string), "fatal", False)
    else:
        try:
            intvalue = int(input_string, 10)
        except:
            message("Invalid Decimal number: " + str(input_string), "fatal", False)
    try:
        return intvalue.to_bytes(num_of_bytes, "little"), intvalue
    except:
        message("Error converting value of: " + input_string + " to a byte stream of " + str(num_of_bytes) + " bytes.", "fatal", False)

def universal_convert_string_to_LE_bytes(input_string, num_of_bytes):
    '''
    Return a little-endian bytestream representing a numeric string that is either
    Hex or Decimal. The number of returned bytes is variable.
    '''
    # if base 10 or hex convert to an integer first
    intvalue = 0
    input_string = str(input_string) # just in case someone hands it a real integer
    input_string = input_string.lower().strip()
    if input_string[0:2] == "0x":
        try:
            intvalue = int(input_string, 16)
        except:
            message("Invalid HEX number: " + str(input_string), "fatal", False)
    else:
        try:
            intvalue = int(input_string, 10)
        except:
            message("Invalid Decimal number: " + str(input_string), "fatal", False)
    try:
        return intvalue.to_bytes(num_of_bytes, "little")
    except:
        message("Error converting value of: " + input_string + " to a byte stream of " + str(num_of_bytes) + " bytes.", "fatal", False)

def determine_type_of_pem_public(pathtopemkey ):
    '''
    Use openssl to parse a public PEM formatted ECDSA or RSA key to determine
    whether it is an RSA or an ECDSA key.
    Returns a string "ECDSA_PUBLIC" or "RSA_PUBLIC".
    '''
    retval = "unknown"
    pathtopemkey = pathtopemkey.replace("\"", "")
    result = call_openssl(["asn1parse", "-in", pathtopemkey] , False)
    if "ecPublicKey" in str(result):
        retval = "ECDSA_PUBLIC"
    if "rsaEncryption" in str(result):
        retval = "RSA_PUBLIC"

    return retval

def dump_pem_to_text(keytype, pathtokey, working_folder):
    '''
    Returns the Text Dump of an RSA Key.
    Uses OpenSSL for this operation.
    Use the 'interrogate_pem_key' method to determine the KeyType if you don't already know it.
    Note that the 'interrogate_pem_key' method may return an AES key type which is not a
        PEM formatted key. This method will exit with error if handed an AES key encoded as Base64.
    '''

    pathtokey = pathtokey.replace("\"", "")
    returned_file = os.path.join(working_folder, "temp_pem_as_text")
    if keytype == "RSA":
        call_openssl(["rsa","-inform","PEM","-outform","der","-text","-in",pathtokey, "-noout","-out",returned_file], True)
    elif keytype == "ECDSA":
        call_openssl(["ec", "-in", pathtokey, "-text", "-noout", "-out", returned_file], True)
    elif keytype == "ECDSA_PUBLIC":
        call_openssl(["ec", "-pubin", "-in", pathtokey, "-inform", "PEM", "-text", "-noout", "-out", returned_file], True)
    elif keytype == "RSA_PUBLIC":
        call_openssl(["rsa","-pubin","-in", pathtokey, "-inform", "PEM", "-text", "-noout", "-out", returned_file], True)
    else:
        message("internal error - unknown key type to dump as text.", "fatal", False)
    returned_file_as_string = input_file_as_string(returned_file)
    # function may be called without a working folder defined. To prevent the file from cluttering the
    # program folder. We're going to delete it after storing it as a local string.
    os.remove(returned_file)
    return returned_file_as_string

def interrogate_pem_key(pathToKey, working_folder):
    '''
    Given a fully qualified path to a key file encoded as PEM or Base64, return the following in this order:
        - String specifying a key type which would be one of the following:
            - ECDSA
            - RSA
            - ECDSA_PUBLIC
            - RSA_PUBLIC
            - AES
        - Integer specifying the size of the key in bits.
        - String specifying an ECDSA curve name if applicable. An empty string if not applicable.
    '''
    # return strings of keytype, keysize, and curve name if applicable
    pathToKey = pathToKey.replace("\"", "")
    #pemAsString = input_file_as_string(pathToKey)
    if not os.path.exists(pathToKey):
        pathToKey = os.path.abspath(pathToKey)
    if not os.path.exists(pathToKey):
        pathToKey = os.path.normpath(pathToKey)
    if not os.path.exists(pathToKey):
        message("Unable to find file path at: " + pathToKey, "fatal", False)

    pemAsBytes = input_file_as_bytes(pathToKey)
    try:
        pemAsString = pemAsBytes.decode('ascii')
    except:
        message("Unable to interrogate this file. Appears to be binary.", "fatal", False)
    keytype = ""
    keysize = 0       # value in bits
    curvename = ""

    if "BEGIN EC PARAMETERS" in pemAsString:
        keytype = "ECDSA"
    elif "BEGIN RSA PRIVATE KEY" in pemAsString:
        keytype = "RSA"
    elif "BEGIN PUBLIC KEY" in pemAsString:
        keytype = determine_type_of_pem_public(pathToKey)
    elif test_if_base64(pathToKey):
        aeskeydata_bin = decode_base64_to_binary(pathToKey)
        keysize = len(aeskeydata_bin) * 8
        keytype = "AES"
        curvename = ""
        return keytype, keysize, curvename
    else:
        keytype = "unknown"

    # get the key length and curve if applicable
    keyastext = dump_pem_to_text(keytype, pathToKey, working_folder)
    # turn the file into an array of lines
    keyastext_lines = keyastext.split("\n")
    if keytype == "ECDSA":
        for line in keyastext_lines:
            if "Private-Key" in line:
                line_tokens = split_by_whitespace(line)
                keysize = int(line_tokens[1].replace("(",""))
                break
        for line in keyastext_lines:
            if "ASN1 OID" in line:
                line_tokens = split_by_whitespace(line)
                curvename = line_tokens[2].strip()
                break
    if keytype == "ECDSA_PUBLIC":
        for line in keyastext_lines:
            if "Public-Key" in line:
                line_tokens = split_by_whitespace(line)
                keysize = int(line_tokens[1].replace("(",""))
                break
        for line in keyastext_lines:
            if "ASN1 OID" in line:
                line_tokens = split_by_whitespace(line)
                curvename = line_tokens[2].strip()
                break
    if keytype == "RSA":
        for line in keyastext_lines:
            if "RSA Private-Key" in line:
                line_tokens = split_by_whitespace(line)
                keysize = int(line_tokens[2].replace("(",""))
                break
            elif "Private-Key" in line:
                line_tokens = split_by_whitespace(line)
                keysize = int(line_tokens[1].replace("(",""))
                break
    if keytype == "RSA_PUBLIC":
        for line in keyastext_lines:
            if "RSA Public-Key" in line:
                line_tokens = split_by_whitespace(line)
                keysize = int(line_tokens[2].replace("(",""))
                break
            elif "Public-Key" in line:
                line_tokens = split_by_whitespace(line)
                keysize = int(line_tokens[1].replace("(",""))
                break

    return keytype, keysize, curvename

def get_ecdsa_x_y_p_components(pathtoECKEY, working_folder):
    '''
    Return 3 bytestreams that are inverted and padded as specified for the eHSM spec and TIMV4.
    The bytestreams are in this order: x_component, y_component, p_component.
    Input a fully qualified path to an ECDSA key.
    '''
    pathtoECKEY = pathtoECKEY.replace("\"","")
    keytype, keysize, curve = interrogate_pem_key(pathtoECKEY, working_folder)
    if not keytype in ["ECDSA", "ECDSA_PUBLIC"]:
        message("Attempting to get ECDSA components from a non-ECDSA key", "fatal", False)
    # dump the pem to text and get public component
    keyastext = dump_pem_to_text(keytype, pathtoECKEY, working_folder)
    pubtext = get_delimited_segment(keyastext, "pub:", "ASN1")
    #convert the text to binary stream
    pubtext = pubtext.replace(":","").replace("\n","").replace("\r","").strip()
    pubbytes = bytes.fromhex(pubtext)
    #remove the first byte because it is not actually data
    pubbytes = pubbytes[1:]
    # the x component comes first, then the y. Hand these components back inverted and padded
    x_component = pubbytes[:int(len(pubbytes) / 2)]
    y_component = pubbytes[int(len(pubbytes) / 2):]
    x_processed = pad_bytes_to_alignment(invert_bytestream(x_component), 4)
    y_processed = pad_bytes_to_alignment(invert_bytestream(y_component), 4)
    # now get the private component if it exists
    if keytype == "ECDSA":
        privtext = get_delimited_segment(keyastext, "priv:", "pub:")
        privtext = privtext.replace(":","").replace("\n","").replace("\r","").strip()
        privbytes = bytes.fromhex(privtext)
        p_processed = pad_bytes_to_alignment(invert_bytestream(privbytes), 4)
    else:
        p_processed = bytearray(0)
    return x_processed, y_processed, p_processed

def get_rsa_components(pathtokey, working_folder):
    '''
    Return 3 bytestreams containing the inverted and padded key components in proper TIMV4 format.
    In order the bytestreams are: modulus, public, and private.
    Input a fully qualified path to an RSA PEM key.
    '''
    modulus_text = ""
    public_text = ""
    pathtokey = pathtokey.replace("\"","")
    keytype, keysize, curve = interrogate_pem_key(pathtokey, working_folder)
    if keytype not in ("RSA", "RSA_PUBLIC"):
        message("Attempting to extract RSA components from a not RSA key", "fatal", False)
    keyastext = dump_pem_to_text(keytype, pathtokey, working_folder)
    #get the modulus segment
    if keytype == "RSA":
        modulus_text = get_delimited_segment(keyastext, "modulus:", "publicExponent:")
    elif keytype == "RSA_PUBLIC":
        modulus_text = get_delimited_segment(keyastext, "Modulus:", "Exponent:")

    # process the modulus. remove sign byte if it exists
    modulus_text = modulus_text.replace("\n", "").replace("\r", "").replace(":", "").strip()
    modulus_bytes = bytes.fromhex(modulus_text)
    if modulus_bytes[0] == 0:
        modulus_bytes = modulus_bytes[1:]
    modulus_processed = pad_bytes_to_alignment(invert_bytestream(modulus_bytes), 4)
    # process the public component. This needs to be padded to the key size.
    if keytype == "RSA":
        public_text = get_delimited_segment(keyastext, "publicExponent:", chr(40))
    elif keytype == "RSA_PUBLIC":
        public_text = get_delimited_segment(keyastext, "Exponent:", chr(40))

    public_bytes = universal_convert_string_to_LE_bytes(public_text, 4)
    public_bytes = pad_byte_array(public_bytes, int(keysize/8))
    # get the private component if it is a private key, otherwise send a null bytestream
    if keytype == "RSA":
        private_text = get_delimited_segment(keyastext, "privateExponent:", "prime1:")
        private_text = private_text.replace("\n", "").replace("\r","").replace(":","")
        private_bytes = bytes.fromhex(private_text)
        if private_bytes[0] == 0:
            private_bytes = private_bytes[1:]
        private_processed = pad_bytes_to_alignment(invert_bytestream(private_bytes), 4)
    else:
        private_processed = bytearray()
    return modulus_processed, public_bytes, private_processed


def get_value_of_keyword_from_block(blockOfText, keyword):
    '''
    Return the text value of a TIMV4 keyword located somewhere in a block of text.

    '''
    # can extract the value of a keyword from a block of keywords in any order.
    # send only a single line of text if you have multiple instances of a keyword in that block.
    # need to lower case the block of text

    # blockOfText = blockOfText.lower()
    blockOfText = blockOfText   # linux file system is case-sensitive
    foundit = False
    keyword = keyword.lower()
    theBlockAsLines = blockOfText.split("\n")
    for line in range(0, len(theBlockAsLines) + 1):
        if keyword in theBlockAsLines[line]:
            foundit = True
            theBlockAsLines[line].strip()
            return theBlockAsLines[line].replace(keyword,"").strip()
    if not foundit:
        message("Failure to locate the value of "+keyword+" in\n"+blockOfText, "fatal", False)

def get_token_bytes(Value_String, expected_size_bytes_int):
    '''
    Return a bytestream containing a Token.
    Tokens can be specified as up to a 96-bit Hex number, a path to a binary, or as a string of raw hex values.
    Input the value string, and the expected number of bytes to return.
    If the value is specified as a Hex integer, little-endian processing is applied. Hex Strings and binary files are
    return as is.
    '''
    # value string can be raw hex, an integer, or a path to a file
    # determine what the value_string is
    Value_String = Value_String.strip()
    intvalue = 0
    returned_bytes = bytearray()
    if equals_ignore_case(Value_String[0:2], "0x"):
        # we have an integer
        intvalue = int(Value_String, 16)
        returned_bytes = intvalue.to_bytes(expected_size_bytes_int, "little")

    elif os.path.exists(Value_String.replace("\"", "")):
        # we have a quoted path
        bytes_from_file = input_file_as_bytes(Value_String.replace("\"", ""))
        if len(bytes_from_file) > expected_size_bytes_int:
            message("Size of token data exceeds expected size.", "fatal", False)
        else:
            bytes_from_file = pad_byte_array(bytes_from_file, expected_size_bytes_int)
            returned_bytes = bytes_from_file

    else:
        # we must have a raw hex string
        returned_bytes = bytes.fromhex(Value_String)
        if len(returned_bytes) > expected_size_bytes_int:
            message("size of token data exceeds expected size", "fatal", False)
        returned_bytes = pad_byte_array(returned_bytes, expected_size_bytes_int)

    return returned_bytes

def get_hex_or_file_data_bytes(Value_String):
    '''
    Return a byte stream that has been defined by either a raw HEX string or a
    pointer to a binary file. No size checking or padding is done to the data,
    so the caller must handle any required alignment.
    '''
    Value_String = Value_String.strip()
    returned_bytes = bytearray()

    if os.path.exists(Value_String.replace("\"", "")):
        # we have a quoted path
        returned_bytes = input_file_as_bytes(Value_String.replace("\"", ""))
    else:
        # we must have a raw hex string
        returned_bytes = bytes.fromhex(Value_String)
    return returned_bytes

def remove_comments(line, sep):
    '''
    Returns a line of text with comments removed.
    The comment character must be given as input along with the line of text.
    This is a generic function that is typically not used by itself, but instead called by 'remove_all_comments'
    '''
    for s in sep:
        i = line.find(s)
        if i >= 0:
            line = line[:i]
    return line.strip()

def remove_all_comments(textfile_in):
    '''
    Return a complete text file with all comments removed.
    Assumes the comment character is the semicolon which is what is used in TIM Text Descriptor files.
    Input is a string.
    '''
    # break the file into an array of lines
    file_as_lines = textfile_in.split("\n")
    for index, line in enumerate(file_as_lines):
        line = remove_comments(line, ";")
        file_as_lines[index] = line
    #reconstruct the file
    return_file = ""
    for line in file_as_lines:
        return_file += line + "\n"
    return return_file

def remove_blank_lines(textblock_in):
    '''
    Return a text string will all blank lines removed.
    Input is a string.
    '''
    # break the file into lines
    textfile_out = ""
    file_as_lines = textblock_in.split("\n")
    for line in file_as_lines:
        if line.strip():
            textfile_out += line + "\n"
    return textfile_out


def convertASCII2Int(theascii):
    '''
    Return a 32-bit integer containing the ASCII values of 4 characters.
    The returned integer value puts the first character as the most significant byte and the last character as the least
    significant byte.

    '''
    nchars = len(theascii)
    x = sum(ord(theascii[byte])<< 8 * (nchars - byte - 1) for byte in range(nchars))

    return x

def convertInt2Ascii(theint):
    '''
    Return the ASCII characters that are represented by their byte values in a 32-bit integer.

    '''
    intashex = (hex(theint))
    hexAsString = str(intashex)
    hexAsString = hexAsString.replace("0x", "")
    byte1 = "0x" + hexAsString[0:2]
    byte2 = "0x" + hexAsString[2:4]
    byte3 = "0x" + hexAsString[4:6]
    byte4 = "0x" + hexAsString[6:8]
    return chr(int(byte1, 16)) + chr(int(byte2, 16)) + chr(int(byte3, 16)) + chr(int(byte4, 16))

def get_hash_from_file(file_path, hash_alg, working_folder ):
    '''
    Use OpenSSL to return a bytestream containing the hash of a file specified as a fully qualified file path.
    Hash algorithms supported are: sha256, sha384, sha3-256, sha3-384, and sha3-512.
    Input a fully qualified path to a file, the hash alg as a string.
    '''
    file_bytes = bytearray()
    if hash_alg in ["sha256", "sha3-256", "sha384", "sha3-384", "sha512", "sha3-512", "csum32"]:
        file_bytes = input_file_as_bytes(file_path)
    else:
        message("Unknown hash algorithm specified!\nReceived \'" + hash_alg + "\' but must be one of:\nsha256, sha3-256, sha384, sha3-384, sha512, sha3-512, csum32", "fatal", False)

    if hash_alg == "csum32":
        file_bytes = pad_bytes_to_alignment(file_bytes, 4)

    return get_hash_from_bytestream(file_bytes, hash_alg, working_folder)

    # temp_hash = os.path.join(working_folder, "temp_hash.bin")
    # #return a binary
    # call_openssl(["dgst", "-"+hash_alg, "-out", "temp_hash.bin", "-binary", file_path] )
    # return input_file_as_bytes(temp_hash)

def get_hash_from_bytestream(in_bytes, hash_alg, working_folder ):
    '''
    Use OpenSSL to return a bytestream of a hash of an input bytestream.
    Hash algorithms supported are: sha256, sha384, sha3-256, sha3-384, and sha3-512.
    A temporary file is created called 'tempdatatohash.bin'.
    Input a bytestream, a string hash algorithm.

    '''
    #return a binary
    tempdatatohash = os.path.join(working_folder, "tempdatatohash.bin")
    temphash = os.path.join(working_folder, "temp_hash.bin")
    output_bytes_as_file(in_bytes, tempdatatohash)
    if hash_alg in ["sha256", "sha3-256", "sha384", "sha3-384", "sha512", "sha3-512"]:
        call_openssl(["dgst", "-"+hash_alg, "-out", temphash, "-binary", tempdatatohash], True)
        return input_file_as_bytes(temphash)
    elif hash_alg == "csum32":
        in_bytes = pad_bytes_to_alignment(in_bytes, 4)
        csum_hex, csum_int, neg_csum_int, neg_csum_bytes = compute_32bit_checksum(in_bytes)
        return neg_csum_bytes

def get_delimited_segment_from_helpfile(subject):
    '''
    Return a string containing text enclosed by delimiters in the help file.
    Input a string specifying the subject.
    The input string is converted to a starting delimiter by enclosing the 'subject' string with double underscores,
    and and ending delimiter by preceding the subject with __end_ followed by double underscores.
    The help file is parsed in place line by line without loading it into memory.
    The help file MUST reside in the same folder as the running Python file, and is called "words.txt".
    '''
    collected_lines = ""
    start_collecting = False
    dirpath = os.path.dirname(__file__)
    filename = "words.txt"
    filepath = os.path.join(dirpath, filename)
    beginstr = "__"+subject+"__"
    endstr = "__end_"+subject+"__"
    with open(filepath, "r") as infile:
        for line in infile:
            if beginstr in line:
                start_collecting = True
            if endstr in line:
                start_collecting = False
                #remove the first line which contains the marker
                collected_lines_as_array = collected_lines.split("\n")
                collected_lines_as_array = collected_lines_as_array[1:]
                collected_lines = ""
                for i in range(0, len(collected_lines_as_array)):
                    collected_lines += collected_lines_as_array[i] + "\n"
                return collected_lines
            if start_collecting:
                collected_lines += line

def convert_keyword_numeric_string_to_bytes(input_string_block, keyword, num_bytes):
    '''
    Return a bytestream of specified size.
    The method scans a block of text for the keyword and takes the numeric value of that keyword to process.
    Input a block of text, the keyword to search, and the required number of bytes to return.
    '''
    return universal_convert_string_to_LE_bytes(get_value_of_keyword_from_block(input_string_block, keyword), num_bytes)

def convert_dict_value_to_bytes(blockstring, keyword, dictionary, numbytes):
    '''
    Return a variable sized bytestream containing the value located in a dictionary.
    Searches a block of text for a keyword that has a value that will be used in the dictionary.
    Input the block of text, a keyword to get the value of, the name of the dictionary, and the number of
        required bytes for the returned bytestream.
    '''
    keyword_value_string = get_value_of_keyword_from_block(blockstring, keyword)
    dict_value_numeric = dictionary.get(keyword_value_string, 9999)
    if not dict_value_numeric == 9999:
        return universal_convert_string_to_LE_bytes(dict_value_numeric, numbytes)
    else:
        message("Unknown dictionary entry. \'" + keyword_value_string + "\' appears to be invalid in:\n" + blockstring, "fatal", False)

def get_quoted_value_from_line(inline):
    '''
    Return a string containing a quoted value specified in a single line of text.
    The returned string has the quotes removed so that it can be used as a file path variable.
    Input a line of text containing a quoted string.
    '''
    num_quotes = inline.count("\"")
    if not num_quotes == 2:
        message("Badly formed quoted string at: " + inline, "fatal", False)
    inline = inline.replace("\"", "~", 1)
    begin = inline.find("~") + 1
    end = inline.find("\"")
    return inline[begin:end]

def get_quoted_value_from_block(blockOfText, keyword):
    '''
    Return a string containing a quoted value for a specified keyword in a block of text.
    Input a block of text and a keyword to search for in that block.
    '''
    # find the line with the keyword
    block_as_lines = blockOfText.split("\n")
    for line in range(0, len(block_as_lines) + 1):
        linetokens = split_by_whitespace(block_as_lines[line])
        if (equals_ignore_case(linetokens[0], keyword)):
            return get_quoted_value_from_line(block_as_lines[line])

def process_ecdsa_signature(rawsigbytes, working_folder):
    '''
    Return a bytestream representing the ECDSA signature formatted in the proper eHSM and BootROM format.
    Input a DER formatted signature that was generated by OpenSSL.
    '''
    r_data_bytes = bytearray()
    s_data_bytes = bytearray()
    r_data_string = ""
    s_data_string = ""
    # check for file too small
    keylength = 0
    rs_length = 0
    sig_length = len(rawsigbytes)
    returned_bytes = bytearray()
    if sig_length < 70:
        message("ECDSA signature file looks too small to be valid.\nMight be an invalid key.", "fatal", False)
    if sig_length > 104:
        keylength = 521 #bits
        gen_sign_length = 136 # bytes
        rs_length = 68 #bytes
    elif sig_length > 72:
        keylength = 384 #bits
        gen_sign_length = 96 #bytes
        rs_length = 48 # bytes
    else:
        keylength = 256 #bits
        gen_sign_length = 64 # bytes
        rs_length = 32 #bytes

    # use openssl to dump data on the DER file
    temp_outfile = os.path.join(working_folder, "DERsigfile.bin")
    output_bytes_as_file(rawsigbytes, temp_outfile)
    der_data_string = call_openssl(["asn1parse", "-inform", "DER", "-in", temp_outfile], False)
    #print(der_data_string)
    #print(str(keylength))
    # The word "SEQUENCE" must be in this file if it is a true DER signature
    if "SEQUENCE" not in der_data_string:
        message("Attempting to process an ECDSA signature file that does not look correct.\n" + der_data_string, "fatal", False)
    der_data_as_lines = der_data_string.split("\n")
    #second line contains some data
    r_data_line = der_data_as_lines[1]
    # break the second line into tokens
    r_data_line_tokens = split_by_whitespace(r_data_line)
    # find the token beginning with a :
    for tokens in r_data_line_tokens:
        if tokens.startswith(":"):
            r_data_string = tokens.replace(":", "")
    # third line contains the s data
    s_data_line = der_data_as_lines[2]
    # break the line into tokens
    s_data_line_tokens = split_by_whitespace(s_data_line)
    # find the token with the data
    for tokens in s_data_line_tokens:
        if tokens.startswith(":"):
            s_data_string = tokens.replace(":", "")
    # convert both datas to bytes and invert
    r_data_bytes = bytearray.fromhex(r_data_string)
    r_data_bytes = invert_bytestream(r_data_bytes)
    s_data_bytes = bytearray.fromhex(s_data_string)
    s_data_bytes = invert_bytestream(s_data_bytes)
    # pad the bytes per the expected size
    r_data_bytes = pad_byte_array(r_data_bytes, rs_length)
    s_data_bytes = pad_byte_array(s_data_bytes, rs_length)

    return r_data_bytes + s_data_bytes

def get_digital_signature_of_bytestream(thebytestream, keypath, hash_alg_str, pkcs_type_str, working_folder):
    '''
    Returns the processed binary from a digital signature operation.
    Processing includes converting the signature generated from OpenSSL into a
    byte stream that conforms to the TIMV4 standard.
    Works for RSA and ECDSA key_subtypes.
    '''
    returned_bytes = bytearray()
    keypath = keypath.replace("\"", "")
    # determine the key type
    keytype, keysize, curvename = interrogate_pem_key(keypath, working_folder)
    # determine the hash type and error out if not valid
    hash_types = load_json_file("valid_hash_types.json")
    tempfiletosign = os.path.join(working_folder, "tempfiletosign.bin")
    tempsignature = os.path.join(working_folder, "tempsignature.bin")
    if hash_alg_str.lower() not in hash_types:
        message("Unknown hash algorithm specified.\nMust be one of: " + str(hash_types), "fatal", False)
    if keytype == "RSA":
        if pkcs_type_str == "pkcs1p5":
            # write bytestream to file for processing
            output_bytes_as_file(thebytestream, tempfiletosign)
            call_openssl(["dgst", "-"+hash_alg_str, "-sign", keypath, "-out", tempsignature, tempfiletosign], True)
            sigbytes = input_file_as_bytes(tempsignature)
            returned_bytes = invert_bytestream(sigbytes)
        elif pkcs_type_str == "pkcs2p2":
            output_bytes_as_file(thebytestream, tempfiletosign)
            call_openssl(["dgst", "-"+hash_alg_str, "-sigopt", "rsa_padding_mode:pss", \
                 "-sigopt", "rsa_pss_saltlen:32", "-sign", keypath, "-out", tempsignature, tempfiletosign], True)
            sigbytes = input_file_as_bytes(tempsignature)
            returned_bytes = invert_bytestream(sigbytes)
        else:
            message("Unknown PKCS type for digital signature.\nShould be \'pkcs1p5\' or \'pkcs2p2\' but given: " + pkcs_type_str, "fatal", False)
    elif keytype == "ECDSA":
        output_bytes_as_file(thebytestream, tempfiletosign)
        call_openssl(["dgst", "-"+hash_alg_str, "-sign", keypath, "-out", tempsignature, tempfiletosign], True)
        sigbytes = input_file_as_bytes(tempsignature)
        returned_bytes = process_ecdsa_signature(sigbytes, working_folder)
    else:
        message("Signatures require either an RSA or ECDSA key.\nHanded a key of type: " + keytype + " which cannot be used.", "fatal", False)
    return returned_bytes

def get_digital_signature_of_file(filepath, keypath, hash_alg_str, pkcs_type_str, working_folder):
    '''
    Returns the formatted digital signature of a file.
    '''
    data_to_sign = input_file_as_bytes(filepath)
    return get_digital_signature_of_bytestream(data_to_sign, keypath, hash_alg_str, pkcs_type_str, working_folder)

def create_time_stamp():
    now = str(datetime.datetime.now())
    now = now.replace("-","")
    now = now.replace(":", "")
    now = now.replace(".", "")
    now = now.replace(" ", "")
    return now

def create_new_working_folder(folder_path):
    if not os.path.exists(folder_path):
        os.makedirs(folder_path)

def lzma_compress_file(inpath, outpath):
    infile_as_bytes = input_file_as_bytes(inpath)
    compressed_file = lzma.compress(infile_as_bytes)
    output_bytes_as_file(compressed_file, outpath)

def lzma_uncompress_file(inpath, outpath):
    infile_as_bytes = input_file_as_bytes(inpath)
    compressed_file = lzma.decompress(infile_as_bytes)
    output_bytes_as_file(compressed_file, outpath)
