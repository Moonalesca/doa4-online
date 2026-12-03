@echo off
rem Builds and runs the repeated-input bundle codec's host test (src/retail/rpo_match.h, rpo_match.cpp; match-wait plan
rem Task 2) with clang-cl (no CMake). Needs nothing from the SDK; the only other file of the repository it includes is
rem src/retail/rpo_delay.h (rpo_match.cpp, for its constants: a header-only use, so no more file to compile); otherwise
rem standard library only. The test writes no file and opens no socket. Under a second when green.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "OUT=%TEMP%\doa4_rpo_match_test"
if not exist "%OUT%" mkdir "%OUT%"
if exist "%OUT%\rpo_match_host_test.exe" del "%OUT%\rpo_match_host_test.exe"
rem Keep /D_MSVC_STL_HARDENING=1: it alone pins rpo_match.cpp's memory-safety guards (a removed guard traps); dropping it silently unpins them.
rem Keep -fsanitize=undefined -fsanitize-trap=undefined (match-wait Task 5, ruling P5-3): undefined behaviour traps, e.g. a shift by the word's width (ArrivalTable::Note's window guard, Task 3's T5 mutant) or an index past a fixed array (NetmatchView::ids).
clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 -fsanitize=undefined -fsanitize-trap=undefined "%~dp0rpo_match_host_test.cpp" "%~dp0..\..\src\retail\rpo_match.cpp" /Fo"%OUT%\\" /Fe"%OUT%\rpo_match_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\rpo_match_host_test.exe"
