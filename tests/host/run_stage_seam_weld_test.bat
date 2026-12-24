@echo off
rem Builds and runs the stage mirrored-normal seam weld host test (src/doa4_stage_seam_weld.{h,cpp}) with clang-cl.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_stage_seam_weld_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\stage_seam_weld_host_test.exe" del "%OUT%\stage_seam_weld_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 -fsanitize=undefined -fsanitize-trap=undefined "%~dp0stage_seam_weld_host_test.cpp" "%~dp0..\..\src\doa4_stage_seam_weld.cpp" /Fo"%OUT%\\" /Fe"%OUT%\stage_seam_weld_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\stage_seam_weld_host_test.exe"
