@echo off
rem Builds and runs the retail online proof's switch host test (src/retail/rp_switch.h, rp_switch.cpp, rp_answers.cpp) with clang-cl (no
rem CMake, no SDK). The test makes and removes its own temp folder under %TEMP%.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rp_switch_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rp_switch_host_test.cpp" "%~dp0..\..\src\retail\rp_switch.cpp" "%~dp0..\..\src\retail\rp_answers.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rp_switch_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rp_switch_host_test.exe"
