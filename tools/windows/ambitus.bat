@echo off
rem tools/windows/ambitus.bat - ambitum compilatoris MSVC (x64) parat
rem
rem Visual Studio per vswhere invenit (nulla via fixa), vcvars64.bat
rem vocat, deinde mandatum datum currit:
rem
rem   tools\windows\ambitus.bat cl -nologo ...
rem
rem Sine argumentis: ambitum solum ponit (per 'call' ex alia plagula).
rem Exitus: mandati ipsius | 2 = apparatus (Visual Studio deest)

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
