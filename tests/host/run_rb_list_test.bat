@echo off
rem Builds and runs the rollback exe's saved list host test with clang-cl (no CMake, no SDK): src/rollback/rb_list.cpp
rem (BuildImagePlan, DecideMem, PhysicalOwner, ListState; plan T11; image ranges and the physical owners rule after
rem tarball/doa4-recomp, GPL-3.0, commit 6f21122) and what it calls into: rb_spans.cpp, rb_bracket.cpp, rb_owner.cpp.
rem Outside inputs: DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_list_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rb_list_host_test.cpp" "%~dp0..\..\src\rollback\rb_list.cpp" "%~dp0..\..\src\rollback\rb_spans.cpp" "%~dp0..\..\src\rollback\rb_bracket.cpp" "%~dp0..\..\src\rollback\rb_owner.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_list_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_list_host_test.exe"
exit /b %ERRORLEVEL%
