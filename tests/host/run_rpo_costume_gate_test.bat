@echo off
rem Builds and runs the DOA ONLINE costume gate's host test (src/retail/rpo_costume_gate.h, rpo_costume_gate.cpp; real
rem online plan Task 21) with clang-cl (no CMake). Needs nothing from the SDK (the gate includes src/doa4_costumes.h for
rem costumes::Applied only, no .cpp of it). The test writes no file and opens no socket. Under a second when green.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_costume_gate_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_costume_gate_host_test.exe" del "%OUT%\rpo_costume_gate_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rpo_costume_gate_host_test.cpp" "%~dp0..\..\src\retail\rpo_costume_gate.cpp" "%~dp0..\..\src\retail\rpo_catalog.cpp" "%~dp0..\..\src\doa4_random_costume_slot.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_costume_gate_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_costume_gate_host_test.exe"
