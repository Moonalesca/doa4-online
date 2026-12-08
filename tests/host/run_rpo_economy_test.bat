@echo off
rem Builds and runs the pure economy state, bounded miniz zlib codec, and profile hydration host test
rem (src/retail/rpo_economy.h, rpo_economy.cpp) with clang-cl (no CMake). Compiles third_party/miniz/miniz.c
rem in C mode with the exact defines used by CMake's doa4_miniz target. Needs nothing from the SDK and writes
rem no file and opens no socket.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_economy_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\miniz.obj" del /q "%OUT%\miniz.obj"
if exist "%OUT%\rpo_economy_host_test.exe" del /q "%OUT%\rpo_economy_host_test.exe"
set "MINIZ=%~dp0..\..\third_party\miniz"
clang-cl /nologo /c /O2 /DMINIZ_NO_STDIO /DMINIZ_NO_ARCHIVE_WRITING_APIS /DMINIZ_NO_TIME /I"%MINIZ%" "%MINIZ%\miniz.c" /Fo"%OUT%\miniz.obj"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /W4 /WX /D_MSVC_STL_HARDENING=1 /DMINIZ_NO_STDIO /DMINIZ_NO_ARCHIVE_WRITING_APIS /DMINIZ_NO_TIME /I"%MINIZ%" "%~dp0rpo_economy_host_test.cpp" "%~dp0..\..\src\retail\rpo_economy.cpp" "%OUT%\miniz.obj" /Fo"%OUT%\\" /Fe"%OUT%\rpo_economy_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_economy_host_test.exe"
