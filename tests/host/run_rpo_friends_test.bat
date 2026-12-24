@echo off
rem Builds and runs the pure friends store, presence mapper, toast queue, and XINVITE_INFO builder host test
rem (src/retail/rpo_friends.h, rpo_friends.cpp) with clang-cl (no CMake). Standard library only; nothing from the SDK.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_friends_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_friends_host_test.exe" del "%OUT%\rpo_friends_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rpo_friends_host_test.cpp" "%~dp0..\..\src\retail\rpo_friends.cpp" "%~dp0..\..\src\retail\rp_session.cpp" "%~dp0..\..\src\retail\rp_rules.cpp" "%~dp0..\..\src\retail\rpo_addr.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_friends_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_friends_host_test.exe"
