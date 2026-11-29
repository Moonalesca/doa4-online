@echo off
rem Builds and runs the RecompLauncher detector's host test (src/doa4_launcher.h, issue #27) with clang-cl (no CMake):
rem launcher_host_test.cpp alone (the header has no .cpp). The test source is portable; the Linux job compiles the same file.
rem No network, no files, no environment: the detector gets its value passed in.
rem LAUNCHER_OUT (optional) names the output folder, so that mutation probes never share one.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
if not defined LAUNCHER_OUT set "LAUNCHER_OUT=%TEMP%\doa4_launcher_test"
set "OUT=%LAUNCHER_OUT%"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\launcher_host_test.exe" del "%OUT%\launcher_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /D_WIN32_WINNT=0x0A00 /DWIN32_LEAN_AND_MEAN /DNOMINMAX "%~dp0launcher_host_test.cpp" /Fo"%OUT%\\" /Fe"%OUT%\launcher_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\launcher_host_test.exe" %*
