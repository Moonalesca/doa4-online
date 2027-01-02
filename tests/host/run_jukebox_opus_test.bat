@echo off
rem Builds and runs the Jukebox Ogg Opus encoder, windowed-sinc resampler, and seamless looping host test.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
call "%~dp0build_opus_host.bat"
if errorlevel 1 exit /b 1
set "OUT=%TEMP%\doa4_jukebox_opus_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /W4 /MD /D_MSVC_STL_HARDENING=1 ^
  /I"%~dp0..\..\third_party\opus\include" ^
  "%~dp0jukebox_opus_host_test.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_opus.cpp" ^
  "%TEMP%\doa4_opus_host\doa4_opus.lib" ^
  /Fo"%OUT%\\" /Fe"%OUT%\jukebox_opus_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\jukebox_opus_host_test.exe" %*
