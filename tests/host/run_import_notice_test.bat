@echo off
rem Builds and runs the start-up outdated import notice host test (src/doa4_import_notice.h/.cpp) with clang-cl (no CMake).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
if not defined IMPORT_NOTICE_OUT set "IMPORT_NOTICE_OUT=%TEMP%\doa4_import_notice_test"
set "OUT=%IMPORT_NOTICE_OUT%"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\import_notice_host_test.exe" del "%OUT%\import_notice_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /D_WIN32_WINNT=0x0A00 /DWIN32_LEAN_AND_MEAN /DNOMINMAX "%~dp0import_notice_host_test.cpp" "%~dp0..\..\src\doa4_import_notice.cpp" /Fo"%OUT%\\" /Fe"%OUT%\import_notice_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\import_notice_host_test.exe" %*
