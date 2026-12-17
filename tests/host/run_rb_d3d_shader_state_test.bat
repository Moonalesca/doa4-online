@echo off
rem Builds and runs the D3D shader state rollback host test with clang-cl (no CMake, no SDK):
rem src/rollback/rb_d3d_shader_state.h under tests/host/rb_d3d_shader_state_host_test.cpp.
rem Outside inputs: DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_d3d_shader_state_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 -I "%~dp0..\..\src" "%~dp0rb_d3d_shader_state_host_test.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_d3d_shader_state_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_d3d_shader_state_host_test.exe"
exit /b %ERRORLEVEL%
