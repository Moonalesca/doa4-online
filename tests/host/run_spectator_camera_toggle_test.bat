@echo off
rem Builds and runs the spectator HUD camera icon toggle host test (src/doa4_spectator_toggle.h) with clang-cl (no CMake, no SDK).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_spectator_camera_toggle_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\spectator_camera_toggle_host_test.exe" del "%OUT%\spectator_camera_toggle_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0spectator_camera_toggle_host_test.cpp" /Fo"%OUT%\\" /Fe"%OUT%\spectator_camera_toggle_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\spectator_camera_toggle_host_test.exe" %*
