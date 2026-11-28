@echo off
rem Builds and runs the pad menu host test with clang-cl (no CMake): src/doa4_pad_menu.cpp is pure (no SDK, no ImGui).
rem _MSVC_STL_HARDENING makes an out-of-range vector index fast-fail, so a rule that reads past a list is a red run,
rem not a lucky green one. The test opens no file and no socket.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_pad_menu_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0pad_menu_host_test.cpp" "%~dp0..\..\src\doa4_pad_menu.cpp" /Fo"%OUT%\\" /Fe"%OUT%\pad_menu_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\pad_menu_host_test.exe"
