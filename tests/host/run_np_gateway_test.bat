@echo off
rem Builds and runs the real-gateway host test with clang-cl (no CMake): np_gateway.cpp (detail::RealGateway: the
rem default gateway's address, one UDP socket to its port 5351, the PCP nonce) and np_portmap_pure.cpp, linked with
rem ws2_32, iphlpapi and bcrypt. The test binds 127.0.0.1:5351 and loopback ports only; Find reads this PC's route table
rem (no packet is sent). /std:c++20 as run_np_transport's compile of np_upnp.cpp. _MSVC_STL_HARDENING makes an
rem out-of-range index fast-fail.
rem NP_GATEWAY_OUT (optional) names the output folder; the mutation probes use it so that they never share one.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
if not defined NP_GATEWAY_OUT set "NP_GATEWAY_OUT=%TEMP%\doa4_np_gateway_test"
set "OUT=%NP_GATEWAY_OUT%"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\np_gateway_host_test.exe" del "%OUT%\np_gateway_host_test.exe"
clang-cl /nologo /std:c++20 /EHsc /O2 /D_MSVC_STL_HARDENING=1 /D_WIN32_WINNT=0x0A00 /DWIN32_LEAN_AND_MEAN /DNOMINMAX "%~dp0np_gateway_host_test.cpp" "%~dp0..\..\src\net\np_gateway.cpp" "%~dp0..\..\src\net\np_portmap_pure.cpp" /Fo"%OUT%\\" /Fe"%OUT%\np_gateway_host_test.exe" ws2_32.lib iphlpapi.lib bcrypt.lib
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\np_gateway_host_test.exe" %*
