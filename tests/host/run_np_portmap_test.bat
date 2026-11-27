@echo off
rem Builds and runs the PCP / NAT-PMP packet host test with clang-cl (no CMake): np_portmap_pure.cpp (request bytes,
rem reply checks, reason texts, method choice, the Linux default-route read) under the test. Pure code: no socket, no
rem Windows header. /std:c++20: the product builds at C++23 (CMakeLists.txt:8); the runner holds the pure file to C++20.
rem _MSVC_STL_HARDENING makes an out-of-range index fast-fail.
rem NP_PORTMAP_OUT (optional) names the output folder; the mutation probes use it so that they never share one.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
if not defined NP_PORTMAP_OUT set "NP_PORTMAP_OUT=%TEMP%\doa4_np_portmap_test"
set "OUT=%NP_PORTMAP_OUT%"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\np_portmap_host_test.exe" del "%OUT%\np_portmap_host_test.exe"
clang-cl /nologo /std:c++20 /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0np_portmap_host_test.cpp" "%~dp0..\..\src\net\np_portmap_pure.cpp" /Fo"%OUT%\\" /Fe"%OUT%\np_portmap_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\np_portmap_host_test.exe" %*
