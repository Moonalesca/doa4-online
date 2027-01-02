@echo off
rem Builds and runs the host test of the DOA2U stages' number tables (src/doa4_doa2u_stage_tables.cpp)
rem with clang-cl (no CMake). Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=%ProgramFiles(x86)%\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=%ProgramFiles%\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_doa2u_stage_tables_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0doa2u_stage_tables_host_test.cpp" "%~dp0..\..\src\doa4_doa2u_stage_tables.cpp" "%~dp0..\..\src\doa4_doa2u_stage_motion.cpp" /Fo"%OUT%\\" /Fe"%OUT%\doa2u_stage_tables_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\doa2u_stage_tables_host_test.exe"
