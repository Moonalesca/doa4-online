@echo off
rem Builds and runs the netplay core host test with clang-cl (no CMake). An optional first argument holds extra compiler
rem flags (DOA2U fix 4 Task 6b: /DDOA4_DOA2U_TEST_NP builds the test build's meta key list); with none it builds as before.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_np_core_test"
if not exist "%OUT%" mkdir "%OUT%"
set EXTRA=
if not "%~1"=="" set EXTRA=%~1
clang-cl /nologo /std:c++latest /EHsc /O2 %EXTRA% "%~dp0np_core_host_test.cpp" "%~dp0..\..\src\net\np_core.cpp" /Fo"%OUT%\\" /Fe"%OUT%\np_core_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\np_core_host_test.exe"
