@echo off
rem Builds and runs the Jukebox copyright-safe splash art decoder & cache host test with clang-cl (no CMake, no SDK).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_jukebox_art_test"
if not exist "%OUT%" mkdir "%OUT%"
set "MINIZ=%~dp0..\..\third_party\miniz"
if not exist "%OUT%\miniz.obj" (
  clang-cl /nologo /c /O2 /DMINIZ_NO_STDIO /DMINIZ_NO_ARCHIVE_WRITING_APIS /DMINIZ_NO_TIME /I"%MINIZ%" "%MINIZ%\miniz.c" /Fo"%OUT%\miniz.obj"
  if errorlevel 1 (
    echo BUILD FAILED
    exit /b 1
  )
)
clang-cl /nologo /std:c++latest /EHsc /O2 /W4 /WX /D_MSVC_STL_HARDENING=1 /DMINIZ_NO_STDIO /DMINIZ_NO_ARCHIVE_WRITING_APIS /DMINIZ_NO_TIME /I"%MINIZ%" ^
  "%~dp0jukebox_art_host_test.cpp" ^
  "%~dp0..\..\src\doa4_durable.cpp" ^
  "%~dp0..\..\src\doa4_xdvdfs.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_containers.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_catalog.cpp" ^
  "%~dp0..\..\src\doa4_achievements.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_art.cpp" ^
  "%OUT%\miniz.obj" ^
  /Fo"%OUT%\\" /Fe"%OUT%\jukebox_art_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\jukebox_art_host_test.exe" %*
