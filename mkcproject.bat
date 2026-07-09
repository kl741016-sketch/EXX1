::-----------------------------------------------------------------------------
::
:: Copyright (c) 2016 Marvell International Ltd. and its affiliates.
:: All rights reserved.
::
::-----------------------------------------------------------------------------

@echo off

SETLOCAL
set CYGWIN=nodosfilewarning :: Ignore anoying cygwin "warning"

set OLD_PATH=%PATH%

if defined ProgramFiles(x86) goto Compiler64

:Compiler64
set PF="%ProgramFiles%"
set PF=%PF:"=%
set PATH=%PF%\Arm\Development Studio 2019.0-1\sw\ARMCompiler6.12.1\bin;%PF%\ARMCompiler6.12\bin;%OLD_PATH%

goto PathsSet

:Compiler32
set PF="%ProgramFiles(x86)%"
set PF=%PF:"=%
set PATH=%PF%\Arm\Development Studio 2019.0-1\sw\ARMCompiler6.12.1\bin;%PF%\ARMCompiler6.12\bin;%OLD_PATH%

:PathsSet

python mkcproject.py %1 %2 %3 %4

:END
set PATH=%OLD_PATH%
set SOC=
set CORE=
