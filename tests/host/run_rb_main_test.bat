@echo off
rem Builds and runs the rollback start host test with clang-cl (no CMake, no SDK): src/rollback/rb_start.h (the order
rem of the enable step and kernel_init) and src/rollback/rb_announce.h in both forms. One exe from two translation
rem units: rb_main_host_test.cpp (no DOA4_ROLLBACK: the plain form) and rb_main_host_test_rb.cpp (defines DOA4_ROLLBACK
rem before the header: the rollback form). Outside inputs: DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_main_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 "%~dp0rb_main_host_test.cpp" "%~dp0rb_main_host_test_rb.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_main_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_main_host_test.exe"
exit /b %ERRORLEVEL%
