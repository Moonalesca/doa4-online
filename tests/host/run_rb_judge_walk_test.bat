@echo off
rem Builds and runs the rollback exe's judge walk host test with clang-cl (no CMake):
rem src/rollback/rb_judge_walk_win.cpp (the judge's switches, the save view's commit tests, the SEH guarded copy and the
rem read-only page count; plan T16, T16e brief Z31, Z33-Z35, ledger R296) under tests/host/rb_judge_walk_host_test.cpp
rem (its own VirtualAlloc fixture). The SDK's headers only (rex/system/savestate.h through rb_judge_point.h, rex/hash.h
rem with xxhash.h inline), from REXSDK_DIR (default sdk-rbk beside this worktree); no SDK source.
rem Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
rem Outside inputs: REXSDK_DIR, DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rbk-rx13"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_judge_walk_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DREX_SAVESTATE_STATIC -I "%~dp0..\..\src" -I "%REXSDK_DIR%\include" -I "%REXSDK_DIR%\thirdparty\xxHash" "%~dp0rb_judge_walk_host_test.cpp" "%~dp0..\..\src\rollback\rb_judge_walk_win.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_judge_walk_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_judge_walk_host_test.exe"
exit /b %ERRORLEVEL%
