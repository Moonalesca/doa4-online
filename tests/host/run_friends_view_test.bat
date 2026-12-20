@echo off
rem Builds and runs the pure Friends tab view-model host test with clang-cl (no CMake):
rem src/doa4_friends_view.{h,cpp} (no ImGui, no SDK headers, no OS/socket calls).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
if not defined FRIENDS_VIEW_OUT set "FRIENDS_VIEW_OUT=%TEMP%\doa4_friends_view_test"
set "OUT=%FRIENDS_VIEW_OUT%"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\friends_view_host_test.exe" del "%OUT%\friends_view_host_test.exe"
clang-cl /nologo /W4 /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0friends_view_host_test.cpp" "%~dp0..\..\src\doa4_friends_view.cpp" /Fo"%OUT%\\" /Fe"%OUT%\friends_view_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\friends_view_host_test.exe"
