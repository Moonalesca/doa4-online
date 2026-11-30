@echo off
rem Builds and runs the real-online stats rows and stats write host test (src/retail/rpo_stats.h, rpo_stats.cpp; plan
rem Task 16a) with clang-cl (no CMake). rpo_stats uses the proof's title table and sum (rp_stats.cpp), the wire codec
rem (rpo_wire.cpp) and OsRandom (rpo_crypto.cpp over the vendored Monocypher 4.0.2: third_party/monocypher's two .c
rem files compiled as C in a separate step). REXSDK_DIR (default sdk-ro beside this worktree) only for rpo_wire.h's
rem include path, as the other rpo runners. Links bcrypt.lib (OsRandom). The test writes no file and opens no socket.
rem Task 16b (R155): the boards cache's names pass rpo_identity.cpp's SanitiseName (which calls rpo_addr.cpp).
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_stats_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_stats_host_test.exe" del "%OUT%\rpo_stats_host_test.exe"
set "MONO=%~dp0..\..\third_party\monocypher"
clang-cl /nologo /c /O2 /I"%MONO%" "%MONO%\monocypher.c" "%MONO%\monocypher-ed25519.c" /Fo"%OUT%\\"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" /I"%MONO%" "%~dp0rpo_stats_host_test.cpp" "%~dp0..\..\src\retail\rpo_stats.cpp" "%~dp0..\..\src\retail\rp_stats.cpp" "%~dp0..\..\src\retail\rpo_identity.cpp" "%~dp0..\..\src\retail\rpo_addr.cpp" "%~dp0..\..\src\retail\rpo_wire.cpp" "%~dp0..\..\src\retail\rpo_crypto.cpp" "%OUT%\monocypher.obj" "%OUT%\monocypher-ed25519.obj" bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\rpo_stats_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_stats_host_test.exe"
