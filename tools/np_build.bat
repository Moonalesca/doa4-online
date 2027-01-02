@echo off
rem Builds the netplay worktree this script lives in (docs/BUILDING.md section 6), with the SDK from DOA4_SDK
rem (default: sdk-np1 beside this worktree, in forward slashes as docs/BUILDING.md section 6 asks).
rem Usage: np_build.bat configure | build [snapshot-tag] | configure-rpo-test | build-rpo-test [snapshot-tag]
rem        | configure-rpo-release | build-rpo-release [snapshot-tag] | configure-pgo-gen | build-pgo-gen [snapshot-tag]
rem With a tag, the exe and its two DLLs are copied to out\build\win-amd64-release\np_bin\<tag>\.
rem No errorlevel variable is read inside a parenthesised block: cmd expands it when the block is read.
rem PGO (docs/PGO.md), configure only. DOA4_PGO unset: tools\pgo_source_id.py check decides (pgo\doa4.profdata is
rem used when pgo\source.txt names this tree and the SDK checkout's HEAD; neither file: a plain build; anything else:
rem refused). DOA4_PGO=off: a plain build. DOA4_PGO=gen:<folder>: the instrumented build, which writes its profiles
rem into <folder> (never timed or shipped). Every configure passes all four compiler and linker flag variables, so
rem none keeps a value cached by an earlier configure of the same build folder. Both profile modes pass
rem -mllvm -static-func-full-module-prefix=false: a file-local function's profile name is then <file name>;<function>
rem instead of <absolute path>;<function>, so a profile made here matches a build at any other path (CI). The two
rem -fmacro-prefix-map flags (game root to /doa4, SDK root to /rexglue-sdk) do the same for anonymous-namespace names,
rem whose ?A0x hash clang takes from the source file's name; they also make __FILE__ read /doa4/... in these builds.
rem Real online Task 22 (rulings R282, R283): "configure-rpo-test" and "build-rpo-test [snapshot-tag]" do the same for
rem the two-PC test build (the DOA4_RPO_TEST_BUILD define) in its own folder out\build\win-amd64-rpo-test (preset
rem win-amd64-rpo-test, configured with --fresh every time, so nothing of an earlier configure is kept; its snapshots go
rem to that folder's np_bin\<tag>\). The define never reaches the shared win-amd64-release folder: a CMake option is
rem kept in a folder's cache, and CMakeLists.txt refuses it ON in any other folder (that refused configure still leaves
rem it ON in the cache, so the shared configure passes -DDOA4_RPO_TEST_BUILD=OFF every time; the test configure passes
rem no value, its preset sets ON). Release plan Task 2: "configure-rpo-release" and "build-rpo-release [snapshot-tag]" do
rem the same for the release build (the DOA4_RPO_RELEASE option: unset DOA4_RP is online, built-in server, build id
rem DOA4_NETPLAY_VERSION) in out\build\win-amd64-rpo-release (preset win-amd64-rpo-release, --fresh every time: the
rem version is a cached value, so a reused folder would keep an old one; snapshots to that folder's np_bin\<tag>\, never
rem the shared folder's np_bin that the suites and pair tools pick from). Each configure clears the option its preset
rem does not set: the shared one passes -DDOA4_RPO_TEST_BUILD=OFF -DDOA4_RPO_RELEASE=OFF, the test one
rem -DDOA4_RPO_RELEASE=OFF, the release one -DDOA4_RPO_TEST_BUILD=OFF (never a value for its own option, which a -D
rem would override). NP_PRESET, NP_FRESH and NP_RPO_OFF are set here from the verb only, never taken from the caller's
rem environment. Any other verb (none included) is refused before anything runs.
rem Every configure also passes -DDOA4_DOA2U_TEST_NP=OFF -DDOA4_DOA2U_EYE_COUNTERS=OFF -DDOA4_DOA2U_PORTRAIT_TEST=OFF
rem -DDOA4_STAGES_TEST_NP=OFF (DOA2U fix 4, fix 5's portrait option, the DOA2U stages' option: no preset sets them
rem and nothing marks the exe, so a cached ON would reach every later build of the folder). A test build with one of
rem them: cmake -D<option>=ON <build folder> after the configure.
rem Rollback exe (rollback savestate core, plan R-1): DOA4_ROLLBACK_TARGET=1 configures the second target
rem dead_or_alive_4_rb (-DDOA4_ROLLBACK_TARGET=ON; any other value or none passes OFF explicitly, since the CMake
rem cache would keep ON from an earlier configure of the same folder), and "build <tag>" then also copies
rem rollback\dead_or_alive_4.exe and its DLLs to np_bin\<tag>_rb\. Refused on configure-rpo-release/build-rpo-release.
set "NP_PRESET=win-amd64-release"
set "NP_FRESH="
set "NP_RPO_OFF= -DDOA4_RPO_TEST_BUILD=OFF -DDOA4_RPO_RELEASE=OFF"
set "NP_PGO_GEN_VERB="
set "NP_VERB=%~1"
if "%NP_VERB%"=="configure-rpo-test" set "NP_PRESET=win-amd64-rpo-test"
if "%NP_VERB%"=="configure-rpo-test" set "NP_FRESH= --fresh"
if "%NP_VERB%"=="configure-rpo-test" set "NP_RPO_OFF= -DDOA4_RPO_RELEASE=OFF"
if "%NP_VERB%"=="configure-rpo-test" set "NP_VERB=configure"
if "%NP_VERB%"=="build-rpo-test" set "NP_PRESET=win-amd64-rpo-test"
if "%NP_VERB%"=="build-rpo-test" set "NP_VERB=build"
if "%NP_VERB%"=="configure-rpo-release" set "NP_PRESET=win-amd64-rpo-release"
if "%NP_VERB%"=="configure-rpo-release" set "NP_FRESH= --fresh"
if "%NP_VERB%"=="configure-rpo-release" set "NP_RPO_OFF= -DDOA4_RPO_TEST_BUILD=OFF"
if "%NP_VERB%"=="configure-rpo-release" set "NP_VERB=configure"
if "%NP_VERB%"=="build-rpo-release" set "NP_PRESET=win-amd64-rpo-release"
if "%NP_VERB%"=="build-rpo-release" set "NP_VERB=build"
if "%NP_VERB%"=="configure-pgo-gen" set "NP_PRESET=win-amd64-pgo-gen"
if "%NP_VERB%"=="configure-pgo-gen" set "NP_PGO_GEN_VERB=1"
if "%NP_VERB%"=="configure-pgo-gen" set "NP_VERB=configure"
if "%NP_VERB%"=="build-pgo-gen" set "NP_PRESET=win-amd64-pgo-gen"
if "%NP_VERB%"=="build-pgo-gen" set "NP_VERB=build"
if not "%NP_VERB%"=="configure" if not "%NP_VERB%"=="build" goto bad_verb
set "RB_TARGET=OFF"
if "%DOA4_ROLLBACK_TARGET%"=="1" set "RB_TARGET=ON"
if "%NP_PRESET%"=="win-amd64-rpo-release" if "%RB_TARGET%"=="ON" goto rb_release_refused
set "PGO_GEN_DIR="
set "PGO_GEN_ENV="
if defined NP_PGO_GEN_VERB set "PGO_GEN_ENV=1"
if not defined DOA4_PGO goto pgo_dir_done
if /i "%DOA4_PGO%"=="gen" set "PGO_GEN_ENV=1"
if /i not "%DOA4_PGO:~0,4%"=="gen:" goto pgo_dir_done
set "PGO_GEN_DIR=%DOA4_PGO:~4%"
if not defined PGO_GEN_DIR goto pgo_dir_done
for %%I in ("%PGO_GEN_DIR%") do set "PGO_GEN_DIR=%%~fI"
set "PGO_GEN_DIR=%PGO_GEN_DIR:\=/%"
:pgo_dir_done
if not defined DOA4_SDK set "DOA4_SDK=%~dp0..\..\sdk-np1"
rem One spelling whatever the caller gave: absolute, forward slashes, no trailing slash. The profile modes' SDK map is
rem matched against CMake's forward-slash compile paths and fails silently on any other spelling (names review R3-1).
for %%I in ("%DOA4_SDK%") do set "DOA4_SDK=%%~fI"
set "DOA4_SDK=%DOA4_SDK:\=/%"
if "%DOA4_SDK:~-1%"=="/" set "DOA4_SDK=%DOA4_SDK:~0,-1%"
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat" -arch=amd64 -host_arch=amd64 >nul
set "PATH=C:\Program Files\LLVM\bin;%PATH%"
cd /d "%~dp0.."
set "PGO_ROOT=%CD:\=/%"
if not "%NP_VERB%"=="configure" goto build
set "PGO_C="
set "PGO_SHLINK="
if defined PGO_GEN_DIR goto pgo_gen
if defined PGO_GEN_ENV goto pgo_gen
if not defined DOA4_PGO goto pgo_check
if /i "%DOA4_PGO%"=="off" goto pgo_off
echo pgo: refused: DOA4_PGO=%DOA4_PGO% is not off, gen, or gen:^<folder^>
exit /b 1
:pgo_off
echo pgo: off (DOA4_PGO=off: a plain build)
goto pgo_ready
:pgo_gen
set "PGO_GEN_OPT="
if defined PGO_GEN_DIR set "PGO_GEN_OPT==%PGO_GEN_DIR%"
set "PGO_C= -fprofile-generate%PGO_GEN_OPT% -DDOA4_PGO_DUMP -mllvm -static-func-full-module-prefix=false -fmacro-prefix-map=%PGO_ROOT%=/doa4 -fmacro-prefix-map=%DOA4_SDK%=/rexglue-sdk"
set "PGO_SHLINK=-Wl,/force:unresolved -Wl,/export:__llvm_profile_dump"
if defined PGO_GEN_DIR echo pgo: gen %PGO_GEN_DIR% (the instrumented build: never timed, gated or shipped)
if not defined PGO_GEN_DIR echo pgo: gen env (LLVM_PROFILE_FILE controls output; instrumented build: never timed, gated or shipped)
goto pgo_ready
:pgo_check
if not exist out mkdir out
py -3 -I "%CD%\tools\pgo_source_id.py" check --sdk-from "worktree:%DOA4_SDK%" > out\pgo_check.txt
set "PGO_RC=%errorlevel%"
type out\pgo_check.txt
if not "%PGO_RC%"=="0" exit /b 1
for /f "usebackq tokens=1,2,*" %%a in ("out\pgo_check.txt") do if "%%a %%b"=="pgo: use" set "PGO_C= -fprofile-use=%%c -mllvm -static-func-full-module-prefix=false -fmacro-prefix-map=%PGO_ROOT%=/doa4 -fmacro-prefix-map=%DOA4_SDK%=/rexglue-sdk"
rem The guard: findstr reads the check's file apart from the for /f, so a 'pgo: use' line that set no flag stops here.
set "PGO_USE_LINE="
findstr /b /l /c:"pgo: use " out\pgo_check.txt >nul && set "PGO_USE_LINE=1"
if defined PGO_USE_LINE if not defined PGO_C echo pgo: use line read but no flag set
if defined PGO_USE_LINE if not defined PGO_C exit /b 1
:pgo_ready
cmake --preset %NP_PRESET%%NP_FRESH%%NP_RPO_OFF% -DDOA4_DOA2U_TEST_NP=OFF -DDOA4_DOA2U_EYE_COUNTERS=OFF -DDOA4_DOA2U_PORTRAIT_TEST=OFF -DDOA4_STAGES_TEST_NP=OFF "-DREXSDK_DIR=%DOA4_SDK%" "-DCMAKE_C_FLAGS=-march=x86-64-v2%PGO_C%" "-DCMAKE_CXX_FLAGS=-march=x86-64-v2%PGO_C%" "-DCMAKE_EXE_LINKER_FLAGS=" "-DCMAKE_SHARED_LINKER_FLAGS=%PGO_SHLINK%" "-DDOA4_RELEASE_CHANNEL=alpha" "-DDOA4_ROLLBACK_TARGET=%RB_TARGET%"
if errorlevel 1 exit /b 1
exit /b 0
:build
rem T10b fix 1, F2 (review m1): "build" follows the folder's cache, not the environment, so the two must agree before
rem anything is built or copied: DOA4_ROLLBACK_TARGET=1 needs DOA4_ROLLBACK_TARGET:BOOL=ON in the cache (else the
rem rollback exe would be a stale one from an earlier configure), and without it the cache must not hold ON (a plain
rem build would also build the second target). A mismatch is refused: run configure first. With no cache, a rollback
rem build (DOA4_ROLLBACK_TARGET=1) is refused as a mismatch; a plain one is not (no cache reads as OFF, the switch unset).
set "RB_CACHE=%CD%\out\build\%NP_PRESET%\CMakeCache.txt"
set "RB_CACHED=OFF"
findstr /b /l /c:"DOA4_ROLLBACK_TARGET:BOOL=ON" "%RB_CACHE%" >nul 2>&1 && set "RB_CACHED=ON"
if not "%RB_CACHED%"=="%RB_TARGET%" goto rb_mismatch
if "%NP_PRESET%"=="win-amd64-pgo-gen" cmake --build --preset %NP_PRESET% --target rexbase rexppc rexkernel rexapp rexfilesystem rexapu rexhid rexui rexgpu rexxam rexxbdm rexgpu-xenos-null rexgpu-xenos-vulkan rexgpu-xenos-d3d12 rexapu-sdl3 rexhid-sdl3 rexui-sdl3 rexhid-xinput dead_or_alive_4
if not "%NP_PRESET%"=="win-amd64-pgo-gen" cmake --build --preset %NP_PRESET%
if errorlevel 1 exit /b 1
if "%2"=="" exit /b 0
set "BIN=%CD%\out\build\%NP_PRESET%"
if exist "%BIN%\np_bin\%2" goto exists
if "%RB_TARGET%"=="ON" if exist "%BIN%\np_bin\%2_rb" goto exists_rb
mkdir "%BIN%\np_bin\%2"
for %%F in (dead_or_alive_4.exe SDL3.dll TracyClient.dll rexapp.dll rexapu-sdl3.dll rexapu.dll rexbase.dll rexfilesystem.dll rexgpu-xenos-d3d12.dll rexgpu-xenos-null.dll rexgpu-xenos-vulkan.dll rexgpu.dll rexhid-sdl3.dll rexhid-xinput.dll rexhid.dll rexkernel.dll rexppc.dll rexui-sdl3.dll rexui.dll rexxam.dll rexxbdm.dll) do call :copy_snap "%%F" "%BIN%" "%BIN%\np_bin\%2" || exit /b 1
echo snapshot %BIN%\np_bin\%2
if not "%RB_TARGET%"=="ON" exit /b 0
mkdir "%BIN%\np_bin\%2_rb"
for %%F in (dead_or_alive_4.exe SDL3.dll TracyClient.dll rexapp.dll rexapu-sdl3.dll rexapu.dll rexbase.dll rexfilesystem.dll rexgpu-xenos-d3d12.dll rexgpu-xenos-null.dll rexgpu-xenos-vulkan.dll rexgpu.dll rexhid-sdl3.dll rexhid-xinput.dll rexhid.dll rexkernel.dll rexppc.dll rexui-sdl3.dll rexui.dll rexxam.dll rexxbdm.dll) do call :copy_snap "%%F" "%BIN%\rollback" "%BIN%\np_bin\%2_rb" || exit /b 1
echo snapshot %BIN%\np_bin\%2_rb
exit /b 0
:copy_snap
copy /y "%~2\%~1" "%~3\" >nul
exit /b %errorlevel%
:exists
echo snapshot %2 exists
exit /b 1
:bad_verb
echo np_build: refused: unknown verb "%~1" (configure, build [snapshot-tag], configure-rpo-test, build-rpo-test [snapshot-tag], configure-rpo-release, build-rpo-release [snapshot-tag], configure-pgo-gen, build-pgo-gen [snapshot-tag])
exit /b 2
:exists_rb
echo snapshot %2_rb exists
exit /b 1
:rb_mismatch
echo build: refused: DOA4_ROLLBACK_TARGET asks for the rollback target %RB_TARGET%, the folder's cache %RB_CACHE% holds %RB_CACHED%: run configure first
exit /b 1
:rb_release_refused
echo np_build: refused: DOA4_ROLLBACK_TARGET=1 is not allowed with %~1 (a release build never carries the rollback target)
exit /b 1
