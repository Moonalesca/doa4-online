@echo off
rem Builds and runs the host test of what can be pressed in the choice of the DOA2U stages' textures (DrawStageTextures in
rem src/doa4_doa2u_import_view.cpp) with clang-cl (no CMake) and ImGui of the ReXGlue SDK checkout beside this repo.
rem Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.
setlocal
if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=%ProgramFiles(x86)%\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=%ProgramFiles%\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"
set "IMGUI=%~dp0..\..\..\rexglue-sdk\thirdparty\imgui"
set "OUT=%TEMP%\doa4_doa2u_stage_view_test"
if not exist "%OUT%" mkdir "%OUT%"
call "%~dp0build_zstd_host.bat" MT
if errorlevel 1 exit /b 1
clang-cl /I"%~dp0..\..\third_party\zstd" /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 /I"%IMGUI%" "%~dp0doa2u_stage_view_host_test.cpp" "%~dp0..\..\src\doa4_doa2u_import_view.cpp" "%~dp0..\..\src\doa4_jukebox_catalog.cpp" "%~dp0..\..\src\doa4_jukebox_containers.cpp" "%~dp0..\..\src\doa4_durable.cpp" "%IMGUI%\imgui.cpp" "%IMGUI%\imgui_draw.cpp" "%IMGUI%\imgui_tables.cpp" "%IMGUI%\imgui_widgets.cpp" "%~dp0..\..\src\doa4_doa2u_stage_choice.cpp" "%~dp0..\..\src\doa4_doa2u_upscale_job.cpp" "%~dp0..\..\src\doa4_doa2u_import_flow.cpp" "%~dp0..\..\src\doa4_doa2u_import_runner.cpp" "%~dp0..\..\src\doa4_doa2u_importer_get.cpp" "%~dp0..\..\src\doa4_doa2u_import_swap.cpp" "%~dp0..\..\src\doa4_doa2u_stage_library.cpp" "%~dp0..\..\src\doa4_suit_pack.cpp" "%~dp0..\..\src\doa4_afs_overlay.cpp" "%~dp0..\..\src\doa4_gamefiles.cpp" "%~dp0..\..\src\doa4_xdvdfs.cpp" "%TEMP%\doa4_zstd_host_MT\doa4_zstd.lib" /Fo"%OUT%\\" /Fe"%OUT%\doa2u_stage_view_host_test.exe"
if errorlevel 1 (
  echo BUILD FAILED
  exit /b 1
)
"%OUT%\doa2u_stage_view_host_test.exe"
