@echo off
rem Builds cached vendored libzstd 1.6.0 static library for costume pack host tests.
rem Usage: build_zstd_host.bat [MT|MD]  (default: MT, matching standard host test bats)
setlocal enabledelayedexpansion
set "CRT=%~1"
if "%CRT%"=="" set "CRT=MT"

if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
if not defined LIB call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"

set "ZSTD_OUT=%TEMP%\doa4_zstd_host_%CRT%"
set "ZSTD_LIB=%ZSTD_OUT%\doa4_zstd.lib"
set "ZSTD_LOCK=%TEMP%\doa4_zstd_host_%CRT%.lock"
:wait_lock
if exist "%ZSTD_LIB%" exit /b 0
mkdir "%ZSTD_LOCK%" 2>nul
if errorlevel 1 (
  ping -n 2 127.0.0.1 >nul
  goto wait_lock
)
if exist "%ZSTD_LIB%" (
  rmdir "%ZSTD_LOCK%" 2>nul
  exit /b 0
)

if not exist "%ZSTD_OUT%" mkdir "%ZSTD_OUT%"
set "ZSTD_DIR=%~dp0..\..\third_party\zstd"
set "SRCS_RSP=%ZSTD_OUT%\srcs.rsp"
set "OBJS_RSP=%ZSTD_OUT%\objs.rsp"
del /q "%SRCS_RSP%" "%OBJS_RSP%" 2>nul

for %%F in ("%ZSTD_DIR%\common\*.c" "%ZSTD_DIR%\compress\*.c" "%ZSTD_DIR%\decompress\*.c") do (
  echo "%%~fF">>"%SRCS_RSP%"
)

clang-cl /nologo /c /O2 /w /%CRT% ^
  /DZSTD_DISABLE_ASM /DZSTD_LEGACY_SUPPORT=0 /D_CRT_SECURE_NO_WARNINGS ^
  /I"%ZSTD_DIR%" /I"%ZSTD_DIR%\common" ^
  @"%SRCS_RSP%" /Fo"%ZSTD_OUT%\\"
if errorlevel 1 (
  echo ZSTD COMPILE FAILED
  rmdir "%ZSTD_LOCK%" 2>nul
  exit /b 1
)

for %%O in ("%ZSTD_OUT%\*.obj") do (
  echo "%%~fO">>"%OBJS_RSP%"
)
llvm-lib /nologo /OUT:"%ZSTD_OUT%\doa4_zstd.tmp.lib" @"%OBJS_RSP%"
if errorlevel 1 (
  echo ZSTD ARCHIVE FAILED
  rmdir "%ZSTD_LOCK%" 2>nul
  exit /b 1
)
move /y "%ZSTD_OUT%\doa4_zstd.tmp.lib" "%ZSTD_LIB%" >nul
rmdir "%ZSTD_LOCK%" 2>nul
exit /b 0
