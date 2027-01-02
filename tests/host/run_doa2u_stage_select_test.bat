@echo off
rem Builds and runs the host test for the two-row DOA2U Stage Select state machine
rem (src/doa4_doa2u_stage_select.cpp) with clang-cl (no CMake). Needs nothing from the SDK.
rem Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=%ProgramFiles(x86)%\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=%ProgramFiles%\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_doa2u_stage_select_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\doa2u_stage_select_host_test.exe" del "%OUT%\doa2u_stage_select_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0doa2u_stage_select_host_test.cpp" "%~dp0..\..\src\doa4_doa2u_stage_select.cpp" /Fo"%OUT%\\" /Fe"%OUT%\doa2u_stage_select_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\doa2u_stage_select_host_test.exe"
