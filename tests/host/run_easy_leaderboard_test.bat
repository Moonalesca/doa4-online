@echo off
rem Builds and runs the Local-Only Easy Mode Leaderboard host test (src/doa4_easy_leaderboard.h/.cpp)
rem with clang-cl (no CMake). Needs nothing from the SDK.
rem Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_easy_leaderboard_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\easy_leaderboard_host_test.exe" del "%OUT%\easy_leaderboard_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0easy_leaderboard_host_test.cpp" "%~dp0..\..\src\doa4_easy_leaderboard.cpp" /Fo"%OUT%\\" /Fe"%OUT%\easy_leaderboard_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\easy_leaderboard_host_test.exe"
