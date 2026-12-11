@echo off
rem Builds and runs the rollback exe's flows host test with clang-cl (no CMake, no SDK): src/rollback/rb_fiber.cpp
rem (flows, SwitchTo, SaveFibers / LoadFibers; plan T13) and src/rollback/rb_fiber_switch.cpp (the naked Windows x64
rem switch routine), which call only Windows and the C++ library; after tarball/doa4-recomp runtime/game/fibers.cpp
rem (GPL-3.0, commit 6f21122). -march=x86-64-v2 as the product (no AVX, so no vzeroupper is ever inserted around the
rem test's naked register helper). The test starts itself again as child processes (group b).
rem Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line. Outside inputs: DOA4_VSDEVCMD, DOA4_LLVM_BIN
rem (defaults below), TEMP.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rb_fiber_test"
if not exist "%OUT%" mkdir "%OUT%"
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 -march=x86-64-v2 "%~dp0rb_fiber_host_test.cpp" "%~dp0..\..\src\rollback\rb_fiber.cpp" "%~dp0..\..\src\rollback\rb_fiber_switch.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rb_fiber_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rb_fiber_host_test.exe"
exit /b %ERRORLEVEL%
