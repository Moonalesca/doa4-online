@echo off
rem Builds and runs the DOA3 one-pick import flow host test (src/doa4_doa3_import_flow.cpp) with clang-cl (no CMake).
rem Links the reused doa4_doa2u_import_flow.cpp, doa4_doa2u_import_runner.cpp, doa4_doa2u_importer_get.cpp, and
rem doa4_doa2u_import_swap.cpp (Ruling P8-1); the child and the disc extract are fakes. Prints
rem "PASSED: N checks, 0 failures" (or FAILED) as its last line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_doa3_import_flow_test"
if not exist "%OUT%" mkdir "%OUT%"
call "%~dp0build_zstd_host.bat" MT
if errorlevel 1 exit /b 1
clang-cl /I"%~dp0..\..\third_party\zstd" /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0doa3_import_flow_host_test.cpp" "%~dp0..\..\src\doa4_doa3_import_flow.cpp" "%~dp0..\..\src\doa4_doa2u_import_flow.cpp" "%~dp0..\..\src\doa4_doa2u_import_runner.cpp" "%~dp0..\..\src\doa4_doa2u_importer_get.cpp" "%~dp0..\..\src\doa4_doa2u_import_swap.cpp" "%~dp0..\..\src\doa4_doa2u_stage_library.cpp" "%~dp0..\..\src\doa4_suit_pack.cpp" "%~dp0..\..\src\doa4_afs_overlay.cpp" "%~dp0..\..\src\doa4_gamefiles.cpp" "%~dp0..\..\src\doa4_xdvdfs.cpp" "%TEMP%\doa4_zstd_host_MT\doa4_zstd.lib" /Fo"%OUT%\\" /Fe"%OUT%\doa3_import_flow_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\doa3_import_flow_host_test.exe"
