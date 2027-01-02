@echo off
rem Builds and runs the native unlocked FPS policy host test with clang-cl (no CMake).
rem Tests src/render/doa4_native_unlocked.h against <rex/gpu/unlocked/*.h>.
setlocal
if "%REXSDK_DIR%"=="" (
  if exist "%~dp0..\..\..\sdk-native-renderer-p3\include\rex\gpu\unlocked\mode.h" (
    set "REXSDK_DIR=%~dp0..\..\..\sdk-native-renderer-p3"
  ) else (
    set "REXSDK_DIR=%~dp0..\..\..\sdk-native-renderer"
  )
)
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_native_unlocked_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DREX_UNLOCKED_HOST_TEST=1 -I "%~dp0..\..\src" -I "%REXSDK_DIR%\include" "%~dp0native_unlocked_host_test.cpp" /Fo"%OUT%\\" /Fe"%OUT%\native_unlocked_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\native_unlocked_host_test.exe"
exit /b %ERRORLEVEL%
