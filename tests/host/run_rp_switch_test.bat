@echo off
rem Builds and runs the retail online proof's switch host test (src/retail/rp_switch.h, rp_switch.cpp, rp_answers.cpp) with clang-cl (no
rem CMake, no SDK). The test makes and removes its own temp folder under %TEMP%.
rem Real online Task 12 (ruling PR-12i): the test and rp_switch.cpp are compiled three times (release plan Task 1 on),
rem as the default build, with the DOA4_RPO_TEST_BUILD define (an unset DOA4_RP is then `online`, plan D22) and with
rem DOA4_RPO_RELEASE (below); all three exes run, each prints its own summary line, and the runner exits non-zero when
rem any fails (run_host_tests.py reads the last summary line and the exit code).
rem The first two builds are one compile loop over the define each gets (DOA4_RPO_DEFAULT_BUILD is read by no source:
rem the default build), so the release tools' runner shapes see a compile loop (posix_manifest.txt: a multi-step build). Each
rem pass writes %OUT%\rp_switch_host_test.exe (the name the release tools read the test source from) and moves it into
rem its define's folder; a build that fails leaves no exe there, which the checks after the loop see (an errorlevel after
rem a for is the last pass's only).
rem Release plan Task 1: a third build, with DOA4_RPO_RELEASE (an unset DOA4_RP is `online`, built-in server) and
rem DOA4_RPO_BUILD_ID, on its own clang-cl line after the loop (posix_manifest.txt: 2 compile lines). Its 0.3.9 is any
rem string: the test compares kBuildId with the macro, not with CMakeLists.txt's DOA4_NETPLAY_VERSION. The argument
rem reaches clang-cl as /DDOA4_RPO_BUILD_ID="0.3.9" (a string literal; the exe prints "kBuildId 0.3.9"). So three
rem builds, three exes; the release exe runs LAST. Each exe gets its define's name as its one argument and checks it
rem against its own #if, so a define lost from a compile line is a FAIL, not a silent second default build.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rp_switch_test"
if not exist "%OUT%\DOA4_RPO_DEFAULT_BUILD" mkdir "%OUT%\DOA4_RPO_DEFAULT_BUILD"
if not exist "%OUT%\DOA4_RPO_TEST_BUILD" mkdir "%OUT%\DOA4_RPO_TEST_BUILD"
if not exist "%OUT%\DOA4_RPO_RELEASE" mkdir "%OUT%\DOA4_RPO_RELEASE"
if exist "%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe" del "%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe"
if exist "%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe" del "%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe"
if exist "%OUT%\DOA4_RPO_RELEASE\rp_switch_host_test.exe" del "%OUT%\DOA4_RPO_RELEASE\rp_switch_host_test.exe"
if exist "%OUT%\rp_switch_host_test.exe" del "%OUT%\rp_switch_host_test.exe"
for %%D in (DOA4_RPO_DEFAULT_BUILD DOA4_RPO_TEST_BUILD) do (clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /D%%D "%~dp0rp_switch_host_test.cpp" "%~dp0..\..\src\retail\rp_switch.cpp" "%~dp0..\..\src\retail\rp_answers.cpp" /Fo"%OUT%\%%D\\" /Fe"%OUT%\rp_switch_host_test.exe" && move /y "%OUT%\rp_switch_host_test.exe" "%OUT%\%%D\rp_switch_host_test.exe" >nul)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DDOA4_RPO_RELEASE "/DDOA4_RPO_BUILD_ID=\"0.3.9\"" "%~dp0rp_switch_host_test.cpp" "%~dp0..\..\src\retail\rp_switch.cpp" "%~dp0..\..\src\retail\rp_answers.cpp" /Fo"%OUT%\DOA4_RPO_RELEASE\\" /Fe"%OUT%\rp_switch_host_test.exe" && move /y "%OUT%\rp_switch_host_test.exe" "%OUT%\DOA4_RPO_RELEASE\rp_switch_host_test.exe" >nul
if not exist "%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe" (
  echo BUILD FAILED
  exit /b 1
)
if not exist "%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe" (
  echo BUILD FAILED
  exit /b 1
)
if not exist "%OUT%\DOA4_RPO_RELEASE\rp_switch_host_test.exe" (
  echo BUILD FAILED
  exit /b 1
)
rem (a crash exits with a negative NTSTATUS, which "if errorlevel 1" does not see: compare with 0 instead)
set "FAILED_ANY=0"
"%OUT%\DOA4_RPO_DEFAULT_BUILD\rp_switch_host_test.exe" DOA4_RPO_DEFAULT_BUILD
if not "%ERRORLEVEL%"=="0" set "FAILED_ANY=1"
"%OUT%\DOA4_RPO_TEST_BUILD\rp_switch_host_test.exe" DOA4_RPO_TEST_BUILD
if not "%ERRORLEVEL%"=="0" set "FAILED_ANY=1"
"%OUT%\DOA4_RPO_RELEASE\rp_switch_host_test.exe" DOA4_RPO_RELEASE
if not "%ERRORLEVEL%"=="0" set "FAILED_ANY=1"
if "%FAILED_ANY%"=="1" exit /b 1
exit /b 0
