@echo off
rem Builds and runs the rollback exe's guest call chain host test with clang-cl (no CMake, no SDK):
rem src/rollback/rb_chain.cpp (GuestCallChain, plan T12) on hand-built big-endian stacks. Outside inputs: DOA4_VSDEVCMD,
rem DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_chain_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rb_chain_host_test.cpp" "%~dp0..\..\src\rollback\rb_chain.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_chain_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_chain_host_test.exe"
exit /b %ERRORLEVEL%
