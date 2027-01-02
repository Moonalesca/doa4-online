@echo off
rem Builds and runs the host test for the mixer of the DOA2U stages' own sounds (src/doa4_host_sfx.cpp)
rem on a sound device of the test's own, with clang-cl (no CMake). Plays nothing. Needs nothing from the SDK.
rem Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=%ProgramFiles(x86)%\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=%ProgramFiles%\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_host_sfx_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\host_sfx_host_test.exe" del "%OUT%\host_sfx_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DDOA4_HOST_SFX_TEST "%~dp0host_sfx_host_test.cpp" "%~dp0..\..\src\doa4_host_sfx.cpp" /Fo"%OUT%\\" /Fe"%OUT%\host_sfx_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\host_sfx_host_test.exe"
