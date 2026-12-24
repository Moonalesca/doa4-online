@echo off
rem Builds and runs the DOA ONLINE connection type classifier host test (src/retail/rpo_conn_type.{h,cpp}) with clang-cl.
rem Also syntax/compile-checks src/retail/rpo_conn_type_win.cpp (/c) against the Windows IP Helper API headers.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_conn_type_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_conn_type_win.obj" del "%OUT%\rpo_conn_type_win.obj"
if exist "%OUT%\rpo_conn_type_host_test.exe" del "%OUT%\rpo_conn_type_host_test.exe"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /DWIN32_LEAN_AND_MEAN /DNOMINMAX /c "%~dp0..\..\src\retail\rpo_conn_type_win.cpp" /Fo"%OUT%\rpo_conn_type_win.obj"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0rpo_conn_type_host_test.cpp" "%~dp0..\..\src\retail\rpo_conn_type.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_conn_type_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_conn_type_host_test.exe"
