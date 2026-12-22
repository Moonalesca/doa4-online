@echo off
rem Builds and runs the lobby ready-up native rules card host test (src/retail/rpo_lobby_rules.h, rpo_lobby_rules.cpp) with clang-cl.
rem Standard library only; no SDK headers, no files written, no sockets opened.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_lobby_rules_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_lobby_rules_host_test.exe" del "%OUT%\rpo_lobby_rules_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rpo_lobby_rules_host_test.cpp" "%~dp0..\..\src\retail\rpo_lobby_rules.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_lobby_rules_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_lobby_rules_host_test.exe"
