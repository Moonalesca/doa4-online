@echo off
rem Builds and runs the external mod bridge (doa4mods) signal & guard host test
rem (src/doa4_mod_signal.h, src/doa4_mod_signal.cpp) with clang-cl (no CMake).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_mod_signal_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\mod_signal_host_test.exe" del "%OUT%\mod_signal_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0mod_signal_host_test.cpp" "%~dp0..\..\src\doa4_mod_signal.cpp" /Fo"%OUT%\\" /Fe"%OUT%\mod_signal_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\mod_signal_host_test.exe"
