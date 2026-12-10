@echo off
rem Builds and runs the DOA ONLINE worker lane-sync host test (src/net/np_rpo_workers_pure.h, np_lanes_pure.cpp)
rem with clang-cl (no CMake, no SDK).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_np_rpo_workers_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\np_rpo_workers_host_test.exe" del "%OUT%\np_rpo_workers_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 -fsanitize=undefined -fsanitize-trap=undefined "%~dp0np_rpo_workers_host_test.cpp" "%~dp0..\..\src\net\np_lanes_pure.cpp" /Fo"%OUT%\\" /Fe"%OUT%\np_rpo_workers_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\np_rpo_workers_host_test.exe"
