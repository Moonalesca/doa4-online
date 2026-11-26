@echo off
rem Builds and runs the retail online proof's switch host test (src/retail/rp_switch.h, rp_switch.cpp, rp_answers.cpp) with clang-cl (no
rem CMake, no SDK). The test makes and removes its own temp folder under %TEMP%.
rem Real online Task 12 (ruling PR-12i): the test and rp_switch.cpp are compiled twice, as the default build and with the
rem DOA4_RPO_TEST_BUILD define (an unset DOA4_RP is then `online`, plan D22); both exes run, each prints its own summary
rem line, and the runner exits non-zero when either fails (run_host_tests.py reads the last summary line and the exit code).
rem The two builds are one compile loop over the define each gets (DOA4_RPO_DEFAULT_BUILD is read by no source: the
rem default build), so the release tools' runner shapes see a compile loop (posix_manifest.txt: a multi-step build). Each
rem pass writes %OUT%\rp_switch_host_test.exe (the name the release tools read the test source from) and moves it into
rem its define's folder; a build that fails leaves no exe there, which the checks after the loop see (an errorlevel after
rem a for is the last pass's only).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rp_switch_test"
if not exist "%OUT%\DOA4_RPO_DEFAULT_BUILD" mkdir "%OUT%\DOA4_RPO_DEFAULT_BUILD"
if not exist "%OUT%\DOA4_RPO_TEST_BUILD" mkdir "%OUT%\DOA4_RPO_TEST_BUILD"
if exist "%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe" del "%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe"
if exist "%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe" del "%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe"
if exist "%OUT%\rp_switch_host_test.exe" del "%OUT%\rp_switch_host_test.exe"
for %%D in (DOA4_RPO_DEFAULT_BUILD DOA4_RPO_TEST_BUILD) do (clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /D%%D "%~dp0rp_switch_host_test.cpp" "%~dp0..\..\src\retail\rp_switch.cpp" "%~dp0..\..\src\retail\rp_answers.cpp" /Fo"%OUT%\%%D\\" /Fe"%OUT%\rp_switch_host_test.exe" && move /y "%OUT%\rp_switch_host_test.exe" "%OUT%\%%D\rp_switch_host_test.exe" >nul)
if not exist "%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe" (
  echo BUILD FAILED
  exit /b 1
)
if not exist "%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe" (
  echo BUILD FAILED
  exit /b 1
)
rem (a crash exits with a negative NTSTATUS, which "if errorlevel 1" does not see: compare with 0 instead)
set "FAILED_ANY=0"
"%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe"
if not "%ERRORLEVEL%"=="0" set "FAILED_ANY=1"
"%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe"
if not "%ERRORLEVEL%"=="0" set "FAILED_ANY=1"
if "%FAILED_ANY%"=="1" exit /b 1
exit /b 0
