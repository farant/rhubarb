@echo off
rem tools/windows/percursus.bat - percursus compilationis sub MSVC
rem (porta_windows.sh hoc vocat; solum non currere).
rem
rem cl SEMEL super plagulam responsi currit: /Zs = syntaxis et typi
rem soli, nullum obiectum; /MP = parallele. Effusio in
rem build\porta_windows\cl_effusio.txt.
rem
rem Exitus: 0 = cl cucurrit (errores in effusione) | 2 = apparatus

call "%~dp0ambitus.bat"
if errorlevel 2 exit /b 2
cl 2>&1 | findstr /b /c:"Microsoft" > build\porta_windows\versiones.txt
cl /nologo /Zs /MP @build\porta_windows\responsum.rsp > build\porta_windows\cl_effusio.txt 2>&1
exit /b 0
