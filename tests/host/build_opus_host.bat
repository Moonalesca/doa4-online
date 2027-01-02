@echo off
rem Builds cached vendored libopus 1.5.2 static library for Jukebox host tests (%TEMP%\doa4_opus_host\doa4_opus.lib).
setlocal enabledelayedexpansion
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
if not defined LIB call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"

set "OPUS_OUT=%TEMP%\doa4_opus_host"
set "OPUS_LIB=%OPUS_OUT%\doa4_opus.lib"
set "OPUS_LOCK=%TEMP%\doa4_opus_host.lock"
:wait_lock
if exist "%OPUS_LIB%" exit /b 0
mkdir "%OPUS_LOCK%" 2>nul
if errorlevel 1 (
  ping -n 2 127.0.0.1 >nul
  goto wait_lock
)
if exist "%OPUS_LIB%" (
  rmdir "%OPUS_LOCK%" 2>nul
  exit /b 0
)

if not exist "%OPUS_OUT%" mkdir "%OPUS_OUT%"
set "OPUS_DIR=%~dp0..\..\third_party\opus"
set "SRCS_RSP=%OPUS_OUT%\srcs.rsp"
set "OBJS_RSP=%OPUS_OUT%\objs.rsp"
del /q "%SRCS_RSP%" "%OBJS_RSP%" 2>nul

for %%F in ("%OPUS_DIR%\src\*.c" "%OPUS_DIR%\celt\*.c" "%OPUS_DIR%\silk\*.c" "%OPUS_DIR%\silk\float\*.c") do (
  echo "%%~fF">>"%SRCS_RSP%"
)
echo "%OPUS_DIR%\celt\x86\pitch_sse.c">>"%SRCS_RSP%"
echo "%OPUS_DIR%\celt\x86\pitch_sse2.c">>"%SRCS_RSP%"
echo "%OPUS_DIR%\celt\x86\vq_sse2.c">>"%SRCS_RSP%"

clang-cl /nologo /c /O2 /w /MD ^
  /DOPUS_BUILD /DPACKAGE_VERSION=\"1.5.2\" /DENABLE_HARDENING /DDISABLE_DEBUG_FLOAT ^
  /DHAVE_LRINT /DHAVE_LRINTF /DUSE_ALLOCA /D_CRT_SECURE_NO_WARNINGS ^
  /DOPUS_X86_MAY_HAVE_SSE /DOPUS_X86_PRESUME_SSE /DOPUS_X86_MAY_HAVE_SSE2 /DOPUS_X86_PRESUME_SSE2 ^
  /I"%OPUS_DIR%\include" /I"%OPUS_DIR%" /I"%OPUS_DIR%\celt" /I"%OPUS_DIR%\silk" /I"%OPUS_DIR%\silk\float" ^
  @"%SRCS_RSP%" /Fo"%OPUS_OUT%\\"
if errorlevel 1 (
  echo OPUS COMPILE FAILED
  rmdir "%OPUS_LOCK%" 2>nul
  exit /b 1
)

for %%O in ("%OPUS_OUT%\*.obj") do (
  echo "%%~fO">>"%OBJS_RSP%"
)
llvm-lib /nologo /OUT:"%OPUS_OUT%\doa4_opus.tmp.lib" @"%OBJS_RSP%"
if errorlevel 1 (
  echo OPUS ARCHIVE FAILED
  rmdir "%OPUS_LOCK%" 2>nul
  exit /b 1
)
move /y "%OPUS_OUT%\doa4_opus.tmp.lib" "%OPUS_LIB%" >nul
rmdir "%OPUS_LOCK%" 2>nul
exit /b 0
