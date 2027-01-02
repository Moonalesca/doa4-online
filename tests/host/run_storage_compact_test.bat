@echo off
rem Builds and runs the unified storage compactor host test (src/doa4_storage_compact.cpp).
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_storage_compact_test"
if not exist "%OUT%" mkdir "%OUT%"
call "%~dp0build_opus_host.bat"
if errorlevel 1 exit /b 1
call "%~dp0build_zstd_host.bat" MD
if errorlevel 1 exit /b 1
clang-cl /nologo /std:c++latest /EHsc /O2 /MD /D_CRT_SECURE_NO_WARNINGS ^
  /I"%~dp0..\..\third_party\opus\include" /I"%~dp0..\..\third_party\zstd" ^
  "%~dp0storage_compact_host_test.cpp" ^
  "%~dp0..\..\src\doa4_storage_compact.cpp" ^
  "%~dp0..\..\src\doa4_suit_pack.cpp" ^
  "%~dp0..\..\src\doa4_afs_overlay.cpp" ^
  "%~dp0..\..\src\doa4_gamefiles.cpp" ^
  "%~dp0..\..\src\doa4_durable.cpp" ^
  "%~dp0..\..\src\doa4_xdvdfs.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_adx.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_opus.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_loudness.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_containers.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_catalog.cpp" ^
  "%~dp0..\..\src\doa4_jukebox_import.cpp" ^
  "%TEMP%\doa4_opus_host\doa4_opus.lib" ^
  "%TEMP%\doa4_zstd_host_MD\doa4_zstd.lib" ^
  bcrypt.lib /Fo"%OUT%\\" /Fe"%OUT%\storage_compact_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\storage_compact_host_test.exe"
