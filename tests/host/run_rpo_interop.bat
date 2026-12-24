@echo off
rem Real online plan Task 13 Step 5 / Task 9 Step 2 (outside run_<name>_test.bat). Builds tests/host/rpo_interop.cpp
rem with clang-cl (no CMake) and runs either:
rem   run_rpo_interop.bat                                             (builds d4ro-server.exe and runs --self-test)
rem   run_rpo_interop.bat <server IPv4> <port> <server public key>    (runs against an already-started d4ro-server)
rem Last line: "interop PASSED" or "interop FAILED: <step>". Links ws2_32, iphlpapi, bcrypt.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_interop"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_interop.exe" del "%OUT%\rpo_interop.exe"
set "MONO=%~dp0..\..\third_party\monocypher"
set "MINIZ=%~dp0..\..\third_party\miniz"
set "R=%~dp0..\..\src\retail"
set "N=%~dp0..\..\src\net"
clang-cl /nologo /c /O2 /I"%MONO%" "%MONO%\monocypher.c" "%MONO%\monocypher-ed25519.c" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /c /O2 /DMINIZ_NO_STDIO /DMINIZ_NO_ARCHIVE_WRITING_APIS /DMINIZ_NO_TIME /I"%MINIZ%" "%MINIZ%\miniz.c" /Fo"%OUT%\miniz.obj"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++20 /EHsc /O2 /D_MSVC_STL_HARDENING=1 /D_WIN32_WINNT=0x0A00 /DWIN32_LEAN_AND_MEAN /DNOMINMAX /c "%N%\np_transport.cpp" "%N%\np_wire.cpp" "%N%\np_rules.cpp" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
rem Task 16a: the stats case encodes with rpo_stats.cpp (and rp_stats.cpp's title table); Task 16b (R155): rpo_stats.cpp's
rem Boards calls rpo_identity.cpp's SanitiseName (which calls rpo_addr.cpp)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DMINIZ_NO_STDIO /DMINIZ_NO_ARCHIVE_WRITING_APIS /DMINIZ_NO_TIME /I"%REXSDK_DIR%\include" /I"%MONO%" /I"%MINIZ%" "%~dp0rpo_interop.cpp" "%R%\rpo_economy.cpp" "%R%\rpo_stats.cpp" "%R%\rp_stats.cpp" "%R%\rpo_identity.cpp" "%R%\rpo_addr.cpp" "%R%\rpo_carrier.cpp" "%R%\rpo_max_ping.cpp" "%R%\rpo_match.cpp" "%R%\rpo_paths.cpp" "%R%\rpo_ping.cpp" "%R%\rpo_client.cpp" "%R%\rpo_wire.cpp" "%R%\rpo_crypto.cpp" "%OUT%\np_transport.obj" "%OUT%\np_wire.obj" "%OUT%\np_rules.obj" "%OUT%\monocypher.obj" "%OUT%\monocypher-ed25519.obj" "%OUT%\miniz.obj" ws2_32.lib iphlpapi.lib bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\rpo_interop.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
if "%~1"=="" goto selftest
"%OUT%\rpo_interop.exe" %1 %2 %3
exit /b %errorlevel%

:selftest
set "GO_BIN=%D4RO_GO%"
if "%GO_BIN%"=="" (
  where go >nul 2>&1
  if not errorlevel 1 set "GO_BIN=go"
)
if "%GO_BIN%"=="" if exist "C:\Users\fsop1\tools\go\bin\go.exe" set "GO_BIN=C:\Users\fsop1\tools\go\bin\go.exe"
if "%GO_BIN%"=="" (
  echo BUILD FAILED: no go binary on PATH or D4RO_GO
  exit /b 1
)
set "GOFLAGS=-mod=mod"
set "GOTOOLCHAIN=local"
set "GOPROXY=off"
set "GOTELEMETRY=off"
pushd "%~dp0..\..\server"
"%GO_BIN%" build -o "%OUT%\d4ro-server.exe" ./cmd/d4ro-server
set "GO_ERR=%errorlevel%"
popd
if not "%GO_ERR%"=="0" (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_interop.exe" --self-test "%OUT%\d4ro-server.exe" "%OUT%"
