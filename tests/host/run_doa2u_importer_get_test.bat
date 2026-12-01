@echo off
rem Builds and runs the DOA2U importer download step host test (src/doa4_doa2u_importer_get.cpp: Decide, the note, the
rem URL, the swap, the start-up clean-up, the folder lock and GetImporter with fake GET, SHA-256 and unpack; importer
rem download plan, Task 2) with clang-cl (no CMake, no miniz). Prints "PASSED: N checks, 0 failures" (or FAILED) as its
rem last line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_doa2u_importer_get_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\doa2u_importer_get_host_test.exe" del /q "%OUT%\doa2u_importer_get_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0doa2u_importer_get_host_test.cpp" "%~dp0..\..\src\doa4_doa2u_importer_get.cpp" /Fo"%OUT%\\" /Fe"%OUT%\doa2u_importer_get_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\doa2u_importer_get_host_test.exe"
