@echo off
rem tools/windows/ambitus.bat - ambitum compilatoris MSVC (x64) parat
rem
rem Visual Studio per vswhere invenit (nulla via fixa), vcvars64.bat
rem vocat, deinde mandatum datum currit:
rem
rem   tools\windows\ambitus.bat cl -nologo ...
rem
rem Sine argumentis: ambitum solum ponit (per 'call' ex alia plagula).
rem Exitus: mandati ipsius | 2 = apparatus (Visual Studio deest) aut
rem vexillum fluitans vetitum
rem
rem FLUITANTIA STRICTA (issues/00650): cl ex variabilibus CL et _CL_
rem vexilla tacite addit. /arch (AVX2 et supra) instructa fusa
rem permittit, /fp:fast et /fp:contract ea et ordinem alium poscunt -
rem fructus ultimo bito differrent et digesta fixa domus caderent.
rem Hic, ubi omnis aedificatio MSVC transit, recusantur.

set "VETITA="
rem "if defined", non "set CL 2>nul |": in ductu cmd spatium post nomen
rem addit et variabilem "CL " quaerit - custos tacite taceret
for %%v in (CL _CL_) do if defined %%v (
    set %%v| findstr /i /b "%%v=" | findstr /i /r /c:"[-/;]arch[:;]" /c:"fp[:;]fast" /c:"fp[:;]contract" >nul && set "VETITA=%%v"
)
if defined VETITA (
    echo ambitus: variabilis %VETITA% vexillum fluitans vetitum fert ^(/arch, /fp:fast, /fp:contract^) - vide issues/00650 1>&2
    exit /b 2
)

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo ambitus: vswhere non inventum - Visual Studio cum onere C++ deest 1>&2
    exit /b 2
)
set "VSDIR="
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo ambitus: instrumenta VC x64 non inventa 1>&2
    exit /b 2
)
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
if errorlevel 1 (
    echo ambitus: vcvars64.bat defecit 1>&2
    exit /b 2
)
%*
