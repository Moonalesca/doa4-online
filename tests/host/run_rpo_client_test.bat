@echo off
rem Builds and runs the real-online server client host test (src/retail/rpo_client.h, rpo_client.cpp) with clang-cl
rem (no CMake), against the fake server tests/host/rpo_fake_server.h. rpo_client uses rpo_addr (review C2: ValidNumber,
rem XuidOf), rpo_wire and rpo_crypto (over the
rem vendored Monocypher 4.0.2: third_party/monocypher's two .c files compiled as C in a separate step). Needs nothing
rem from the SDK; REXSDK_DIR is set (default sdk-ro beside this worktree) only to keep the runners alike and for
rem rpo_wire.h's include of rp_meet.h. Links ws2_32.lib (sockets) and bcrypt.lib (OsRandom). The test opens TCP
rem sockets on 127.0.0.1 only (the fake listens on port 0) and writes no file. About 20 s when green.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_client_test"
if not exist "%OUT%" mkdir "%OUT%"
set "MONO=%~dp0..\..\third_party\monocypher"
clang-cl /nologo /c /O2 /I"%MONO%" "%MONO%\monocypher.c" "%MONO%\monocypher-ed25519.c" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" /I"%MONO%" "%~dp0rpo_client_host_test.cpp" "%~dp0..\..\src\retail\rpo_client.cpp" "%~dp0..\..\src\retail\rpo_addr.cpp" "%~dp0..\..\src\retail\rpo_wire.cpp" "%~dp0..\..\src\retail\rpo_crypto.cpp" "%OUT%\monocypher.obj" "%OUT%\monocypher-ed25519.obj" ws2_32.lib bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\rpo_client_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_client_host_test.exe"
