@echo off
rem Builds and runs the saved list's host test against the SDK's real page log (plan T11 Step 1 (c), (d)) with
rem clang-cl (no CMake): src/rollback/rb_list.cpp and what it calls into, with the SDK's page log sources and its fake
rem guest space (tests/host/savestate_test_space.h) taken from REXSDK_DIR (default sdk-rbk beside this worktree), and the
rem miss compiled on its own line with -mno-vzeroupper, as the SDK's run_savestate_log_test.bat compiles them.
rem Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line. Outside inputs: REXSDK_DIR, DOA4_VSDEVCMD,
rem DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rbk-rx13"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_list_log_test"
if not exist "%OUT%" mkdir "%OUT%"
set "FLAGS=/nologo /std:c++latest /EHsc /O2 -march=x86-64-v2 /DREX_SAVESTATE_STATIC /DREX_BUILDING_BASE /DREX_PHYSICAL_OFFSET_IN_CODE=0"
clang-cl %FLAGS% /clang:-mno-vzeroupper -I "%REXSDK_DIR%\include" /c "%REXSDK_DIR%\src\base\savestate\savestate_miss.cpp" /Fo"%OUT%\savestate_miss.obj"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl %FLAGS% -I "%REXSDK_DIR%\include" -I "%REXSDK_DIR%\tests\host" "%~dp0rb_list_log_host_test.cpp" "%~dp0..\..\src\rollback\rb_list.cpp" "%~dp0..\..\src\rollback\rb_spans.cpp" "%~dp0..\..\src\rollback\rb_bracket.cpp" "%~dp0..\..\src\rollback\rb_owner.cpp" "%REXSDK_DIR%\src\base\savestate\savestate_log.cpp" "%REXSDK_DIR%\src\base\savestate\savestate_map.cpp" "%REXSDK_DIR%\src\base\savestate\savestate_view.cpp" "%REXSDK_DIR%\src\base\memory_win.cpp" "%REXSDK_DIR%\tests\host\savestate_test_log_stub.cpp" "%OUT%\savestate_miss.obj" /Fo"%OUT%\\" /Fe"%OUT%\rb_list_log_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_list_log_host_test.exe"
exit /b %ERRORLEVEL%
