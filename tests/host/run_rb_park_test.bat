@echo off
rem Builds and runs the rollback exe's park host test with clang-cl (no CMake): src/rollback/rb_park.cpp (ParkOthers;
rem plan T14, R-16; the park loop after tarball/doa4-recomp runtime/netplay/frame.cpp, GPL-3.0, commit 6f21122) over a
rem fake census and a fake clock, and both forms of DOA4_RB_WAIT (src/rollback/rb_wait.h; the rollback form in
rem rb_park_host_test_rb.cpp). The SDK's headers only (rex/system/savestate.h for ThreadRow), from REXSDK_DIR (default
rem sdk-rbk beside this worktree); no SDK source. Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
rem Outside inputs: REXSDK_DIR, DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rbk-rx13"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_park_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DREX_SAVESTATE_STATIC -I "%REXSDK_DIR%\include" "%~dp0rb_park_host_test.cpp" "%~dp0rb_park_host_test_rb.cpp" "%~dp0..\..\src\rollback\rb_park.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_park_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_park_host_test.exe"
exit /b %ERRORLEVEL%
