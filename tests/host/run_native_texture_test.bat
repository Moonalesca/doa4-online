@echo off
rem Builds and runs the native guest texture decoder host test with clang-cl (no CMake).
rem Compiles src/render/doa4_native_texture.cpp against rex::xenos sources from REXSDK_DIR
rem (default sdk-native-renderer beside this worktree's folder).
rem Outside inputs: REXSDK_DIR, DOA4_VSDEVCMD, DOA4_LLVM_BIN (defaults below), TEMP.
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-native-renderer"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_native_texture_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DREX_PHYSICAL_OFFSET_IN_CODE=0 -I "%~dp0..\..\src" /I"%REXSDK_DIR%\include" /I"%REXSDK_DIR%\src" /I"%REXSDK_DIR%\thirdparty\xxHash" /I"%REXSDK_DIR%\thirdparty\simde" "%~dp0native_texture_host_test.cpp" "%~dp0..\..\src\render\doa4_native_texture.cpp" "%REXSDK_DIR%\src\xenos\texture_info.cpp" "%REXSDK_DIR%\src\xenos\texture_info_format.cpp" "%REXSDK_DIR%\src\xenos\texture_extent.cpp" "%REXSDK_DIR%\src\xenos\texture_layout.cpp" "%REXSDK_DIR%\src\xenos\texture_conversion.cpp" "%REXSDK_DIR%\src\base\byte_swap.cpp" /Fo"%OUT%\\" /Fe"%OUT%\native_texture_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\native_texture_host_test.exe"
exit /b %ERRORLEVEL%
