@echo off
rem Builds and runs the real-online wire codec host test (src/retail/rpo_wire.h, rpo_wire.cpp) with clang-cl (no CMake).
rem The codec's frame macs use src/retail/rpo_crypto.cpp over the vendored Monocypher 4.0.2 (third_party/monocypher:
rem monocypher.c, monocypher-ed25519.c, compiled as C in a separate step). The test's table tests/host/rpo_wire_vectors.inc
rem is generated from server/testdata/wire_vectors.json by tools/rpo_vectors_to_inc.py. Needs nothing from the SDK;
rem REXSDK_DIR is set (default sdk-ro beside this worktree) only to keep the runners alike. Links bcrypt.lib (rpo_crypto's
rem OsRandom). The test writes no file and opens no socket.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_wire_test"
if not exist "%OUT%" mkdir "%OUT%"
set "MONO=%~dp0..\..\third_party\monocypher"
clang-cl /nologo /c /O2 /I"%MONO%" "%MONO%\monocypher.c" "%MONO%\monocypher-ed25519.c" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" /I"%MONO%" "%~dp0rpo_wire_host_test.cpp" "%~dp0..\..\src\retail\rpo_wire.cpp" "%~dp0..\..\src\retail\rpo_crypto.cpp" "%OUT%\monocypher.obj" "%OUT%\monocypher-ed25519.obj" bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\rpo_wire_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_wire_host_test.exe"
