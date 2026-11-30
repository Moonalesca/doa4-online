@echo off
rem Builds and runs the real-online identity file host test (src/retail/rpo_identity.h, rpo_identity.cpp) with clang-cl
rem (no CMake). rpo_identity calls rpo_addr (ValidNumber) and rpo_crypto (OsRandom, over the vendored Monocypher 4.0.2:
rem third_party/monocypher's two .c files compiled as C in a separate step). Needs nothing from the SDK; REXSDK_DIR is
rem set (default sdk-ro beside this worktree) only to keep the runners alike. Links bcrypt.lib (OsRandom). The test
rem opens no socket and writes only under its own per-run folder %TEMP%\doa4_rpo_identity_test\run_<random hex>, which
rem it removes at the end.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_identity_test"
if not exist "%OUT%" mkdir "%OUT%"
set "MONO=%~dp0..\..\third_party\monocypher"
clang-cl /nologo /c /O2 /I"%MONO%" "%MONO%\monocypher.c" "%MONO%\monocypher-ed25519.c" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" /I"%MONO%" "%~dp0rpo_identity_host_test.cpp" "%~dp0..\..\src\retail\rpo_identity.cpp" "%~dp0..\..\src\retail\rpo_addr.cpp" "%~dp0..\..\src\retail\rpo_crypto.cpp" "%OUT%\monocypher.obj" "%OUT%\monocypher-ed25519.obj" bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\rpo_identity_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_identity_host_test.exe"
