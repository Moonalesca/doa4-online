@echo off
rem Builds and runs the runtime-switchable FPU dispatch host test (Option 1).
setlocal
if "%REXSDK_DIR%"=="" set "REXSDK_DIR=%~dp0..\..\..\sdk-0450"
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_fpu_dispatch_test"
if not exist "%OUT%" mkdir "%OUT%"
set "INC=-I%REXSDK_DIR%\include -I%REXSDK_DIR%\thirdparty\simde -I%REXSDK_DIR%\thirdparty\simde\simde -I%~dp0..\..\src"
clang-cl /nologo /std:c++latest /EHsc /O2 /clang:-march=x86-64-v3 /clang:-ffp-contract=off /clang:-fno-math-errno /clang:-fno-async-exceptions %INC% /c "%~dp0..\..\src\doa4_fpu_v3.cpp" /Fo"%OUT%\v3.obj"
if errorlevel 1 exit /b 1
clang-cl /nologo /std:c++latest /EHsc /O2 /clang:-march=x86-64-v2 /clang:-ffp-contract=off /clang:-fno-math-errno /clang:-fno-async-exceptions %INC% /c "%~dp0..\..\src\doa4_fpu_v2.cpp" /Fo"%OUT%\v2.obj"
if errorlevel 1 exit /b 1
clang-cl /nologo /std:c++latest /EHsc /O2 /clang:-march=x86-64-v2 /clang:-ffp-contract=off /clang:-fno-math-errno /clang:-fno-async-exceptions %INC% /c "%~dp0..\..\src\doa4_fpu_dispatch.cpp" /Fo"%OUT%\disp.obj"
if errorlevel 1 exit /b 1
clang-cl /nologo /std:c++latest /EHsc /O2 /clang:-march=x86-64-v2 /clang:-ffp-contract=off /clang:-fno-math-errno %INC% "%~dp0doa4_fpu_dispatch_host_test.cpp" "%OUT%\v3.obj" "%OUT%\v2.obj" "%OUT%\disp.obj" /Fo"%OUT%\\" /Fe"%OUT%\doa4_fpu_dispatch_host_test.exe"
if errorlevel 1 exit /b 1
"%OUT%\doa4_fpu_dispatch_host_test.exe"
