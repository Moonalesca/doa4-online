@echo off
rem Builds and runs the DOA2U importer unpack host test (src/doa4_doa2u_importer_unpack.cpp and the parts of
rem src/doa4_doa2u_importer_get.cpp it uses; importer download plan, Task 1) with clang-cl (no CMake). Two compile
rem lines: miniz.c to an object in C mode (with its zip writer, which the test uses to make fixture zips), then the
rem test, the two units and that object. Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
rem DOA2U_ASSET_FIXTURE_REQUIRED: the round trip of tests/host/fixtures/doa2u_asset_small.zip (tools/doa2u_asset.py's
rem output) must run; a missing fixture fails.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_doa2u_importer_unpack_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\miniz.obj" del /q "%OUT%\miniz.obj"
if exist "%OUT%\doa2u_importer_unpack_host_test.exe" del /q "%OUT%\doa2u_importer_unpack_host_test.exe"
clang-cl /nologo /O2 /DMINIZ_NO_STDIO /DMINIZ_NO_TIME /c "%~dp0..\..\third_party\miniz\miniz.c" /Fo"%OUT%\miniz.obj"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DDOA2U_ASSET_FIXTURE_REQUIRED /DMINIZ_NO_STDIO /DMINIZ_NO_TIME /I"%~dp0..\..\third_party\miniz" "%~dp0doa2u_importer_unpack_host_test.cpp" "%~dp0..\..\src\doa4_doa2u_importer_unpack.cpp" "%~dp0..\..\src\doa4_doa2u_importer_get.cpp" "%OUT%\miniz.obj" /Fo"%OUT%\\" /Fe"%OUT%\doa2u_importer_unpack_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\doa2u_importer_unpack_host_test.exe"
