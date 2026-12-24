@echo off
rem Builds and runs the room carrier host test (src/retail/rpo_carrier.h, rpo_carrier.cpp; real online plan Task 13) and
rem the transport's carrier path (src/net/np_transport.cpp on_carrier / PushCarrier) with clang-cl (no CMake). The
rem carrier uses rpo_ping, rpo_wire, rpo_crypto (over the vendored Monocypher 4.0.2: third_party/monocypher's two .c
rem files compiled as C in a separate step) and np_transport (with np_wire, np_rules). Needs nothing from the SDK;
rem REXSDK_DIR is set (default sdk-ro beside this worktree) only to keep the runners alike and for rpo_wire.h's include
rem of rp_meet.h. Links ws2_32.lib, iphlpapi.lib (np_rules) and bcrypt.lib (OsRandom). Every socket binds 127.0.0.1 port
rem 0 (the fake server, the carriers' transports); the test writes no file. About 10 s when green.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_carrier_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_carrier_host_test.exe" del "%OUT%\rpo_carrier_host_test.exe"
set "MONO=%~dp0..\..\third_party\monocypher"
clang-cl /nologo /c /O2 /I"%MONO%" "%MONO%\monocypher.c" "%MONO%\monocypher-ed25519.c" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
set "R=%~dp0..\..\src\retail"
set "N=%~dp0..\..\src\net"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /D_WIN32_WINNT=0x0A00 /DWIN32_LEAN_AND_MEAN /DNOMINMAX /I"%REXSDK_DIR%\include" /I"%MONO%" "%~dp0rpo_carrier_host_test.cpp" "%R%\rpo_carrier.cpp" "%R%\rpo_max_ping.cpp" "%R%\rpo_match.cpp" "%R%\rpo_paths.cpp" "%R%\rpo_ping.cpp" "%R%\rpo_wire.cpp" "%R%\rpo_crypto.cpp" "%N%\np_transport.cpp" "%N%\np_wire.cpp" "%N%\np_rules.cpp" "%OUT%\monocypher.obj" "%OUT%\monocypher-ed25519.obj" ws2_32.lib iphlpapi.lib bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\rpo_carrier_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_carrier_host_test.exe"
