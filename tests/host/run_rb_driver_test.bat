@echo off
rem Builds and runs the rollback exe's driver host test with clang-cl (no CMake): src/rollback/rb_driver.cpp (the pure
rem driver: the cut's order, the host block ring, the site compare, LoadFrame's refusals and call order, the close
rem sequence; plan T15, ledger R214) over fake DriverOps (tests/host/rb_driver_host_test.cpp). The SDK's headers only
rem (rex/system/savestate.h for ThreadRow, LoadResult, GpuDrain), from REXSDK_DIR (default sdk-rbk beside this
rem worktree); no SDK source. Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
rem Outside inputs: REXSDK_DIR, DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rbk-rx13"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_driver_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DREX_SAVESTATE_STATIC -I "%REXSDK_DIR%\include" "%~dp0rb_driver_host_test.cpp" "%~dp0..\..\src\rollback\rb_driver.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_driver_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_driver_host_test.exe"
exit /b %ERRORLEVEL%
