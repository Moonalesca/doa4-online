@echo off
rem Builds and runs the session identity host test (M1 session identity round, R298): the SDK's session handles and
rem objects (rex/system/xam/session_handle.h, standard library only, from REXSDK_DIR: default sdk-ro beside this
rem worktree) and the stand-in's session table (src/retail/rpo_sessions.h, rpo_sessions.cpp) with clang-cl (no CMake).
rem The test writes no file and opens no socket.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-ro"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_sessions_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_sessions_host_test.exe" del "%OUT%\rpo_sessions_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%REXSDK_DIR%\include" "%~dp0rpo_sessions_host_test.cpp" "%~dp0..\..\src\retail\rpo_sessions.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_sessions_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_sessions_host_test.exe"
