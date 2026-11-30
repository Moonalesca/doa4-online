@echo off
rem Builds and runs the Hotkeys table host test with clang-cl (no CMake): src/doa4_hotkeys.cpp is pure (no SDK, no
rem ImGui). Its SavedValues and TomlSetsKey read TOML: toml++ comes from the ReXGlue SDK checkout beside this repo, as
rem for the language test. _MSVC_STL_HARDENING makes an out-of-range vector or string_view index fast-fail, so a rule
rem that reads past a table is a red run, not a lucky green one. Pass -v to print each check group before it runs.
rem The test opens no file and no socket.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_hotkeys_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 -I "%~dp0..\..\..\rexglue-sdk\thirdparty\tomlplusplus\include" "%~dp0hotkeys_host_test.cpp" "%~dp0..\..\src\doa4_hotkeys.cpp" /Fo"%OUT%\\" /Fe"%OUT%\hotkeys_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\hotkeys_host_test.exe" %*
