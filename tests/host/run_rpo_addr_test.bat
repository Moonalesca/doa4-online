@echo off
rem Builds and runs the real-online addresses host test (src/retail/rpo_addr.h, rpo_addr.cpp; WIRE.md W3) with clang-cl
rem (no CMake). Needs nothing from the SDK; REXSDK_DIR is set (default sdk-ro beside this worktree) only to keep the
rem runners alike. The test writes no file and opens no socket.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_addr_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" "%~dp0rpo_addr_host_test.cpp" "%~dp0..\..\src\retail\rpo_addr.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_addr_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_addr_host_test.exe"
