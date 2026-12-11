@echo off
rem Builds and runs the rollback exe's heap bracket host test with clang-cl (no CMake, no SDK):
rem src/rollback/rb_bracket.cpp (the bracket's bookkeeping, T12 fix 2) over src/rollback/rb_spans.cpp (the table).
rem Outside inputs: DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_bracket_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rb_bracket_host_test.cpp" "%~dp0..\..\src\rollback\rb_bracket.cpp" "%~dp0..\..\src\rollback\rb_spans.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_bracket_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_bracket_host_test.exe"
exit /b %ERRORLEVEL%
