@echo off
rem Builds and runs the F1 input delay rules' host test (src/retail/rpo_delay.h, rpo_delay.cpp; F1 plan Task 1: manual
rem input delay in DOA ONLINE rooms) with clang-cl (no CMake). Needs nothing from the SDK and includes no other file of
rem the repository (standard library only). The test writes no file and opens no socket. Under a second when green.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_delay_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_delay_host_test.exe" del "%OUT%\rpo_delay_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rpo_delay_host_test.cpp" "%~dp0..\..\src\retail\rpo_delay.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_delay_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_delay_host_test.exe"
