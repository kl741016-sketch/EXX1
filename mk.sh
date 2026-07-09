#!/bin/bash

# -----------------------------------------------------------------------------
#
# Copyright (c) 2020 Marvell International Ltd. and its affiliates.
# All rights reserved.
#
# -----------------------------------------------------------------------------

Usage() {
    echo 'Usage: mk <soc> <customer> <target> [clean]'
    exit
}

_SOC_NAME_=${1}
case ${_SOC_NAME_} in
    "1331")
      SOC="1331"
      ;;
    "1333")
      SOC="1333"
      ;;
    *)
      SOC="${_SOC_NAME_}"
      ;;
esac

_CUSTOMER_=${2}
if [ -z "${_CUSTOMER_}" ]; then
    Usage
fi

_TARGET_=${3}
if [ -z "${_TARGET_}" ]; then
    Usage
fi

_OPTION_=${4}

[ ! -f Build/Configuration/Targets/${_CUSTOMER_}/$SOC/${_TARGET_}.mak ] && Usage

export _OUT_BASE_=_out

if [ -z "$_OPTION_" ]; then
  _RULE_="image"
elif [ "${_OPTION_}" == "clean" ]; then
  _RULE_="clean"
  _OPTION_=""
else
  _RULE_="$_OPTION_"
fi

make ${_RULE_} _CUSTOMER_=${_CUSTOMER_} _TARGET_=${_TARGET_} SOC=$SOC _SOC_NAME_=${_SOC_NAME_} _OPTION_=${_OPTION_} -f Build/Makefile.mak

if [ 0 -eq $? ]; then
    echo "Build (${_SOC_NAME_} - ${_CUSTOMER_} - ${_TARGET_}) Finished"
    exit 0
else
    echo "Build (${_SOC_NAME_} - ${_CUSTOMER_} - ${_TARGET_}) Failed"
    exit 1
fi
