@echo off
rem Builds and runs the rollback exe's rung 2 hook host test with clang-cl (no CMake): src/rollback/rb_rung2.cpp
rem (the switches, the schedule, the pre-load refusals, the restore order, the report; plan T18, ledger R408) and
rem src/rollback/rb_rewind.cpp (the pad parse) under tests/host/rb_rung2_host_test.cpp, with net/np_core.h from src
rem (types only) and the SDK's rex/audio/audio_lockstep_rules.h (rb_rewind.cpp's include) from REXSDK_DIR (default
rem sdk-rbk beside this worktree); no SDK source. Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
rem Outside inputs: REXSDK_DIR, DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rbk-rx13"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_rung2_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 -I "%REXSDK_DIR%\include" -I "%~dp0..\..\src" "%~dp0rb_rung2_host_test.cpp" "%~dp0..\..\src\rollback\rb_rung2.cpp" "%~dp0..\..\src\rollback\rb_rewind.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_rung2_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_rung2_host_test.exe"
exit /b %ERRORLEVEL%
