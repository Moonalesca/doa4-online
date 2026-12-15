@echo off
rem Builds and runs the in-room quick picker host test (src/doa4_quick_picker.h/.cpp, DOA ONLINE custom costumes Task 6)
rem with clang-cl (no CMake). Needs nothing from the SDK. Prints "PASSED: N checks, 0 failures" (or FAILED) as its last
rem line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_quick_picker_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\quick_picker_host_test.exe" del "%OUT%\quick_picker_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0quick_picker_host_test.cpp" "%~dp0..\..\src\doa4_quick_picker.cpp" "%~dp0..\..\src\doa4_doa2u_select.cpp" "%~dp0..\..\src\doa4_select_window.cpp" "%~dp0..\..\src\doa4_suits_labels.cpp" "%~dp0..\..\src\doa4_afs_overlay.cpp" "%~dp0..\..\src\retail\rpo_costume_gate.cpp" "%~dp0..\..\src\retail\rpo_catalog.cpp" "%~dp0..\..\src\doa4_random_costume_slot.cpp" /Fo"%OUT%\\" /Fe"%OUT%\quick_picker_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\quick_picker_host_test.exe"
