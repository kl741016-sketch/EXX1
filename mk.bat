::-----------------------------------------------------------------------------
::
:: Copyright (c) 2020 Marvell International Ltd. and its affiliates.
:: All rights reserved.
::
::-----------------------------------------------------------------------------
@echo off

SETLOCAL
set CYGWIN=nodosfilewarning :: Ignore anoying cygwin "warning"

set SOC=%1
call :UpCase SOC

set _SOC_NAME_=%SOC%
if "%SOC%"=="NORTHSTAR" set SOC="1331"
if "%SOC%"=="VAIL" set SOC="1333"

set _CUSTOMER_=%2
if "%_CUSTOMER_%" == "" goto :Usage

set _TARGET_=%3
if "%_TARGET_%" == "" goto :Usage

set _OPTION_=%4

if exist Build\Configuration\Targets\%_CUSTOMER_%\%SOC%\%_TARGET_%.mak goto BUILD_START

:Usage

echo Usage: mk ^<soc^> ^<customer^> ^<target^> [image^|clean^|loader^|...]
echo.
echo This script can be used to build a complete drive image, but also to use other build options supported by the Makefile,
echo like just the loader or to 'clean' the output folder. Default is to build the complete drive image.
echo.
echo ^<soc^>        The SOC for which to build. Can be both the name of the SOC or the number
echo ^<customer^>   The Customer for which to build.
echo ^<target^>     The Target to build
echo.
echo See below for all possible options for SOC/Customer/Target.
echo.

for /d %%C in (Build\Configuration\Targets\*) do (
    echo CUSTOMER: %%~nC
    for /d %%D in (Build\Configuration\Targets\%%~nC\*) do (
        echo   SOC: %%~nD
        for /r %%F in (Build\Configuration\Targets\%%~nC\%%~nD\*) do (
            if not "%%~nF" == "common" (
                if not "%%~nF" == "BuildImage" echo     %%~nF
            )
        )
    )
)
EXIT /B


:BUILD_START

SET _OUT_BASE_=_out

echo.

if "%_OPTION_%" == "" set _OPTION_=image

make -Oline %_OPTION_% _CUSTOMER_=%_CUSTOMER_% _TARGET_=%_TARGET_% SOC=%SOC% _SOC_NAME_=%_SOC_NAME_% -f Build/Makefile.mak

echo Build %_OPTION_% (%_SOC_NAME_% - %_CUSTOMER_% - %_TARGET_%) Finished

goto END

:LoCase
:: Subroutine to convert a variable VALUE to all lower case.
:: The argument for this subroutine is the variable NAME.
FOR %%i IN ("A=a" "B=b" "C=c" "D=d" "E=e" "F=f" "G=g" "H=h" "I=i" "J=j" "K=k" "L=l" "M=m" "N=n" "O=o" "P=p" "Q=q" "R=r" "S=s" "T=t" "U=u" "V=v" "W=w" "X=x" "Y=y" "Z=z") DO CALL SET "%1=%%%1:%%~i%%"
GOTO:EOF

:UpCase
:: Subroutine to convert a variable VALUE to all UPPER CASE.
:: The argument for this subroutine is the variable NAME.
FOR %%i IN ("a=A" "b=B" "c=C" "d=D" "e=E" "f=F" "g=G" "h=H" "i=I" "j=J" "k=K" "l=L" "m=M" "n=N" "o=O" "p=P" "q=Q" "r=R" "s=S" "t=T" "u=U" "v=V" "w=W" "x=X" "y=Y" "z=Z") DO CALL SET "%1=%%%1:%%~i%%"
GOTO:EOF

:END
set SOC=
set CORE=
set _OUT_BASE_=
