@echo off
rem Builds and runs the retail online proof's stand-in rules host test (src/retail/rp_rules.h, rp_rules.cpp) with clang-cl (no
rem CMake). From the SDK it includes one header, rex/system/xam/live_endpoint.h (standard library only), from REXSDK_DIR
rem (default sdk-rp beside this worktree). The test writes no file.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rp"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rp_rules_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" "%~dp0rp_rules_host_test.cpp" "%~dp0..\..\src\retail\rp_rules.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rp_rules_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rp_rules_host_test.exe"
