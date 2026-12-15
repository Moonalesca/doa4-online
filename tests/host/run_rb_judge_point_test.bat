@echo off
rem Builds and runs the rollback exe's judge point-procedure host test with clang-cl (no CMake):
rem src/rollback/rb_judge_point.cpp (PointJudge: the sample, the load, the compares, the put-back and the retire of one
rem point, every outside call through JudgeOps; plan T16, T16d brief, ledger R292) on the real driver
rem (src/rollback/rb_driver.cpp) and the pure judge (src/rollback/rb_judge.cpp), under
rem tests/host/rb_judge_point_host_test.cpp (fake DriverOps and JudgeOps over a fake page store). The SDK's headers only
rem (rex/system/savestate.h, rex/hash.h with xxhash.h inline), from REXSDK_DIR (default sdk-rbk beside this worktree);
rem no SDK source. Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
rem Outside inputs: REXSDK_DIR, DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rbk-rx13"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_judge_point_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DREX_SAVESTATE_STATIC -I "%REXSDK_DIR%\include" -I "%REXSDK_DIR%\thirdparty\xxHash" "%~dp0rb_judge_point_host_test.cpp" "%~dp0..\..\src\rollback\rb_judge_point.cpp" "%~dp0..\..\src\rollback\rb_judge.cpp" "%~dp0..\..\src\rollback\rb_driver.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_judge_point_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_judge_point_host_test.exe"
exit /b %ERRORLEVEL%
