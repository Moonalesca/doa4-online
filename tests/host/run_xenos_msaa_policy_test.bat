@echo off
rem Builds and runs the SDK's Xenos force-1x-MSAA register policy host test (issue #65 / #21) with clang-cl (no CMake).
rem The test includes <gpu/xenos/msaa_policy.h> from the SDK the build uses (REXSDK_DIR, default sdk-force-1x-msaa
rem beside this worktree's folder).
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-force-1x-msaa"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_xenos_msaa_policy_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /I"%REXSDK_DIR%\include" /I"%REXSDK_DIR%\src" "%~dp0xenos_msaa_policy_host_test.cpp" /Fo"%OUT%\\" /Fe"%OUT%\xenos_msaa_policy_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\xenos_msaa_policy_host_test.exe"
