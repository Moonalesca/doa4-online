@echo off
rem Builds and runs rung 2's owner table host test with clang-cl (no CMake, no SDK): src/rollback/rb_owner_table.cpp
rem (ParseOwnerTable, TableHash, OwnerWordsHeader; plan T19 Step 6b, ledger A12, R430 (1)). Not run_rb_owner_test.bat
rem (rb_owner.cpp, the owner rule of plan T12).
rem Outside inputs: DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_owner_table_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rb_owner_table_host_test.cpp" "%~dp0..\..\src\rollback\rb_owner_table.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_owner_table_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_owner_table_host_test.exe"
exit /b %ERRORLEVEL%
