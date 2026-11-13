@echo off
rem Builds and runs the retail online proof's title-storage answers host test (src/retail/rp_storage.h, rp_storage.cpp)
rem with clang-cl (no CMake). Standard library only; nothing from the SDK. The test writes no file.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rp_storage_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rp_storage_host_test.cpp" "%~dp0..\..\src\retail\rp_storage.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rp_storage_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rp_storage_host_test.exe"
