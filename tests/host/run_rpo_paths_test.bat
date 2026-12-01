@echo off
rem Builds and runs the room carrier's path state host test (src/retail/rpo_paths.h, rpo_paths.cpp; real online plan
rem Task 24, split 24a: direct links with the relay as fall-back) with clang-cl (no CMake). Needs nothing from the SDK;
rem the module includes src/net/np_rules.h and np_wire.h (standard library only). The test writes no file and opens no
rem socket. Under a second when green.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_paths_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_paths_host_test.exe" del "%OUT%\rpo_paths_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rpo_paths_host_test.cpp" "%~dp0..\..\src\retail\rpo_paths.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_paths_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_paths_host_test.exe"
