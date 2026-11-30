@echo off
rem Builds and runs the retail online proof's gap-list host test (src/retail/rp_gap_list.h) with clang-cl (no CMake, no
rem SDK). It reads generated/default/dead_or_alive_4_init.cpp and .h and tests/host/rp_gap_census.txt; it writes no file.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rp_gap_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rp_gap_host_test.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rp_gap_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rp_gap_host_test.exe" "%~dp0..\..\generated\default\dead_or_alive_4_init.cpp" "%~dp0..\..\generated\default\dead_or_alive_4_init.h" "%~dp0rp_gap_census.txt"
