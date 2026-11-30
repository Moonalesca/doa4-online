@echo off
rem Builds and runs the room carrier's round-trip tables host test (src/retail/rpo_ping.h, rpo_ping.cpp; real online
rem plan Task 13) with clang-cl (no CMake). Needs nothing from the SDK; REXSDK_DIR is set (default sdk-ro beside this
rem worktree) only to keep the runners alike. The test writes no file and opens no socket.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_ping_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_ping_host_test.exe" del "%OUT%\rpo_ping_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" "%~dp0rpo_ping_host_test.cpp" "%~dp0..\..\src\retail\rpo_ping.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_ping_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_ping_host_test.exe"
