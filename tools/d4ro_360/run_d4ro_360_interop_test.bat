@echo off
rem Compiles the portable C89 Xbox 360 crossplay client (both strict Clang C89 AND MSVC /TC)
rem and runs a live end-to-end interop test against the real Go d4ro-server.exe over localhost TCP+UDP.
setlocal EnableDelayedExpansion
set "KIT=%~dp0"
if "%KIT:~-1%"=="\" set "KIT=%KIT:~0,-1%"
set "SRV_DIR=%KIT%\..\..\server"
set "OUT=%TEMP%\doa4_d4ro_360_interop"
if exist "%OUT%" rmdir /s /q "%OUT%"
mkdir "%OUT%"

if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1
if not defined DOA4_LLVM_BIN set "DOA4_LLVM_BIN=C:\Program Files\LLVM\bin"
set "PATH=%DOA4_LLVM_BIN%;%PATH%"

echo [1/4] Strict Clang C89 compile check (-std=c89 -pedantic-errors -Wno-comment -Wno-long-long)...
set "C89_FLAGS=-std=c89 -pedantic-errors -Wall -Wextra -Werror -Wno-unused-function -Wno-comment -Wno-long-long -Wdeclaration-after-statement -D_CRT_SECURE_NO_WARNINGS"
clang %C89_FLAGS% -c -I"%KIT%" -isystem "%KIT%\third_party" "%KIT%\d4ro_config.c" -o "%OUT%\d4ro_config_c89.o"
if errorlevel 1 exit /b 1
clang %C89_FLAGS% -c -I"%KIT%" -isystem "%KIT%\third_party" "%KIT%\d4ro_crypto.c" -o "%OUT%\d4ro_crypto_c89.o"
if errorlevel 1 exit /b 1
clang %C89_FLAGS% -c -I"%KIT%" -isystem "%KIT%\third_party" "%KIT%\d4ro_wire.c" -o "%OUT%\d4ro_wire_c89.o"
if errorlevel 1 exit /b 1
clang %C89_FLAGS% -c -I"%KIT%" -isystem "%KIT%\third_party" "%KIT%\d4ro_match_guard.c" -o "%OUT%\d4ro_match_guard_c89.o"
if errorlevel 1 exit /b 1
clang %C89_FLAGS% -c -I"%KIT%" -isystem "%KIT%\third_party" "%KIT%\d4ro_proto.c" -o "%OUT%\d4ro_proto_c89.o"
if errorlevel 1 exit /b 1
clang -std=c89 -pedantic-errors -Werror -Wno-comment -Wno-long-long -Wdeclaration-after-statement -c ^
  -I"%KIT%\third_party" "%KIT%\third_party\monocypher.c" -o "%OUT%\monocypher_c89.o"
if errorlevel 1 exit /b 1
clang -std=c89 -pedantic-errors -Werror -Wno-comment -Wno-long-long -Wdeclaration-after-statement -c ^
  -I"%KIT%\third_party" "%KIT%\third_party\monocypher-ed25519.c" -o "%OUT%\monocypher_ed25519_c89.o"
if errorlevel 1 exit /b 1
clang %C89_FLAGS% -DD4_TEST_XXH_BE -D_M_PPCBE -D_XBOX -c -I"%KIT%" -isystem "%KIT%\third_party" ^
  "%KIT%\d4ro_host_interop_test.c" -o "%OUT%\d4ro_xxh_be_c89.o"
if errorlevel 1 exit /b 1
clang %C89_FLAGS% -D_M_PPCBE -D_XBOX -c -I"%KIT%" -isystem "%KIT%\third_party" ^
  "%KIT%\d4ro_match_guard.c" -o "%OUT%\d4ro_match_guard_ppcbe_c89.o"
if errorlevel 1 exit /b 1

echo [2/4] MSVC strict /TC C89 build (Monocypher + d4ro_* all /TC /W3 for VS2010 XDK parity)...
cl /nologo /TC /c /O2 /W3 /D_CRT_SECURE_NO_WARNINGS ^
  /I"%KIT%\third_party" ^
  "%KIT%\third_party\monocypher.c" "%KIT%\third_party\monocypher-ed25519.c" ^
  /Fo"%OUT%\\"
if errorlevel 1 exit /b 1
cl /nologo /TC /c /W3 /O2 /D_CRT_SECURE_NO_WARNINGS /D_WINSOCK_DEPRECATED_NO_WARNINGS ^
  /I"%KIT%" /I"%KIT%\third_party" ^
  "%KIT%\d4ro_host_interop_test.c" ^
  "%KIT%\d4ro_config.c" ^
  "%KIT%\d4ro_crypto.c" ^
  "%KIT%\d4ro_wire.c" ^
  "%KIT%\d4ro_match_guard.c" ^
  "%KIT%\d4ro_proto.c" ^
  /Fo"%OUT%\\"
if errorlevel 1 exit /b 1
cl /nologo /TC /c /W3 /O2 /D_CRT_SECURE_NO_WARNINGS /DD4_TEST_XXH_BE /D_M_PPCBE /D_XBOX ^
  /I"%KIT%" /I"%KIT%\third_party" ^
  "%KIT%\d4ro_host_interop_test.c" ^
  /Fo"%OUT%\d4ro_xxh_be_test.obj"
if errorlevel 1 exit /b 1
cl /nologo /TC /c /W3 /O2 /D_CRT_SECURE_NO_WARNINGS /D_M_PPCBE /D_XBOX ^
  /I"%KIT%" /I"%KIT%\third_party" ^
  "%KIT%\d4ro_match_guard.c" ^
  /Fo"%OUT%\d4ro_match_guard_ppcbe.obj"
if errorlevel 1 exit /b 1
link /nologo ^
  "%OUT%\d4ro_host_interop_test.obj" ^
  "%OUT%\d4ro_xxh_be_test.obj" ^
  "%OUT%\d4ro_config.obj" ^
  "%OUT%\d4ro_crypto.obj" ^
  "%OUT%\d4ro_wire.obj" ^
  "%OUT%\d4ro_match_guard.obj" ^
  "%OUT%\d4ro_proto.obj" ^
  "%OUT%\monocypher.obj" ^
  "%OUT%\monocypher-ed25519.obj" ^
  ws2_32.lib bcrypt.lib ^
  /OUT:"%OUT%\d4ro_host_interop_test.exe"
if errorlevel 1 exit /b 1

echo [3/4] Building real d4ro-server.exe from wt-crossplay\server...
set "GO_BIN=C:\Users\fsop1\tools\go\bin\go.exe"
set "GOFLAGS=-mod=mod"
set "GOTOOLCHAIN=local"
set "GOPROXY=off"
set "GOTELEMETRY=off"
pushd "%SRV_DIR%"
"%GO_BIN%" build -o "%OUT%\d4ro-server.exe" ./cmd/d4ro-server
set "GO_ERR=%errorlevel%"
popd
if not "%GO_ERR%"=="0" exit /b 1

echo [4/4] Running live C89 client vs d4ro-server.exe interop test...
powershell -NoProfile -ExecutionPolicy Bypass -Command ^
  "$out = '%OUT%'; $srv = Join-Path $out 'd4ro-server.exe'; $tst = Join-Path $out 'd4ro_host_interop_test.exe';" ^
  "$pub = (& $srv keygen -out $out).Trim();" ^
  "if ($LASTEXITCODE -ne 0 -or $pub.Length -ne 64) { Write-Error 'keygen failed'; exit 1 }" ^
  "$cfg = @{ listen_tcp='127.0.0.1:0'; listen_udp='127.0.0.1:0'; data_dir=(Join-Path $out 'data'); key_file=(Join-Path $out 'server.key'); builds=@(@{id='pc-rev1-1';refuse_text='';crossplay_group='rev1-1'},@{id='360-rev1-1';refuse_text='';crossplay_group='rev1-1';console=$true}) } | ConvertTo-Json -Depth 4;" ^
  "$cfgPath = Join-Path $out 'd4ro.json'; [IO.File]::WriteAllText($cfgPath, $cfg);" ^
  "$logOut = Join-Path $out 'srv_out.log'; $logErr = Join-Path $out 'srv_err.log';" ^
  "$p = Start-Process -FilePath $srv -ArgumentList @('-config', $cfgPath) -RedirectStandardOutput $logOut -RedirectStandardError $logErr -PassThru -WindowStyle Hidden;" ^
  "try {" ^
  "  $port = 0;" ^
  "  for ($i = 0; $i -lt 100; $i++) {" ^
  "    Start-Sleep -Milliseconds 50;" ^
  "    $txt = '';" ^
  "    if (Test-Path $logOut) { $txt += (Get-Content -Raw -ErrorAction SilentlyContinue $logOut) }" ^
  "    if (Test-Path $logErr) { $txt += (Get-Content -Raw -ErrorAction SilentlyContinue $logErr) }" ^
  "    if ($txt -match 'listening tcp 127\.0\.0\.1:(\d+)') { $port = [int]$Matches[1]; break }" ^
  "  }" ^
  "  if ($port -le 0) { Write-Error 'server did not start'; exit 1 }" ^
  "  & $tst '127.0.0.1' $port $pub;" ^
  "  exit $LASTEXITCODE" ^
  "} finally { if ($p -and -not $p.HasExited) { Stop-Process -Id $p.Id -Force } }"
exit /b %errorlevel%
