@echo off
rem Builds and runs the board screens' host test (src/retail/rp_board_ui.h, header-only; real online M1 B3, Task 5,
rem R337) with clang-cl (no CMake). Needs nothing from the SDK and links no .cpp of the project. The test writes no file
rem and opens no socket. Under a second when green.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rp_board_ui_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rp_board_ui_host_test.exe" del "%OUT%\rp_board_ui_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rp_board_ui_host_test.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rp_board_ui_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rp_board_ui_host_test.exe"
