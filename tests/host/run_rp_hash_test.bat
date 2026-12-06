@echo off
rem Builds and runs the retail proof's fight hash host test (src/retail/rp_hash.h, rp_hash.cpp, with rp_switch.cpp and
rem rp_answers.cpp for the switch) with clang-cl (no CMake). The hash is xxHash's XXH3 (header only, XXH_INLINE_ALL) from
rem the SDK the build uses (REXSDK_DIR, default sdk-rp beside this worktree). The test runs tools\rp_compare.py through
rem py on files it writes (the round trip through the real reader), and makes and removes its own folder under %TEMP%.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-rp"
set "OUT=%TEMP%\doa4_rp_hash_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rp_hash_host_test.exe" del "%OUT%\rp_hash_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%~dp0..\..\src" /I"%REXSDK_DIR%\thirdparty\xxHash" "%~dp0rp_hash_host_test.cpp" "%~dp0..\..\src\retail\rp_hash.cpp" "%~dp0..\..\src\retail\rp_switch.cpp" "%~dp0..\..\src\retail\rp_answers.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rp_hash_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rp_hash_host_test.exe" "%~dp0..\..\tools\rp_compare.py"
