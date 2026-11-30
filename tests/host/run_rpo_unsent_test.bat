@echo off
rem Builds and runs the real-online unsent stats writes file host test (src/retail/rpo_unsent.h, rpo_unsent.cpp; plan
rem Task 16a) with clang-cl (no CMake). rpo_unsent rewrites its file through rpo_identity's ReplaceFileBytes (which
rem calls rpo_addr and rpo_crypto: OsRandom over the vendored Monocypher 4.0.2, third_party/monocypher's two .c files
rem compiled as C in a separate step) and checks records with xxHash's XXH3 (header only, XXH_INLINE_ALL) from
rem REXSDK_DIR\thirdparty\xxHash (default sdk-ro beside this worktree). Links bcrypt.lib (OsRandom). The test opens no
rem socket and writes only under its own per-run folder %TEMP%\doa4_rpo_unsent_test\run_<pid>, which it removes.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_unsent_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_unsent_host_test.exe" del "%OUT%\rpo_unsent_host_test.exe"
set "MONO=%~dp0..\..\third_party\monocypher"
clang-cl /nologo /c /O2 /I"%MONO%" "%MONO%\monocypher.c" "%MONO%\monocypher-ed25519.c" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" /I"%REXSDK_DIR%\thirdparty\xxHash" /I"%MONO%" "%~dp0rpo_unsent_host_test.cpp" "%~dp0..\..\src\retail\rpo_unsent.cpp" "%~dp0..\..\src\retail\rpo_identity.cpp" "%~dp0..\..\src\retail\rpo_addr.cpp" "%~dp0..\..\src\retail\rpo_crypto.cpp" "%OUT%\monocypher.obj" "%OUT%\monocypher-ed25519.obj" bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\rpo_unsent_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_unsent_host_test.exe"
