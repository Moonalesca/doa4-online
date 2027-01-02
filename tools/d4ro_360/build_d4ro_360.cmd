@echo off
rem Builds d4ro_360.xex (DOA4 Crossplay Step 3 standalone Xbox 360 Rev 1 plugin)
rem using the Microsoft Xbox 360 XDK (VS2010 PPCBE).
rem Run from an Xbox 360 XDK command prompt with %XEDK% set.
setlocal
if "%XEDK%"=="" (
    echo ERROR: XEDK environment variable is not set. Run from an Xbox 360 XDK prompt.
    exit /b 1
)
set "XEDK_DIR=%XEDK%"
if "%XEDK_DIR:~-1%"=="\" set "XEDK_DIR=%XEDK_DIR:~0,-1%"
set "XCL=%XEDK_DIR%\bin\win32\cl.exe"
set "XLINK=%XEDK_DIR%\bin\win32\link.exe"
set "XIMAGEXEX=%XEDK_DIR%\bin\win32\imagexex.exe"

if not exist obj mkdir obj

echo [1/3] Compiling Monocypher (Ed25519 / X25519 / SHA-512) with plain C89 /TC...
"%XCL%" /nologo /c /TC /O2 /W3 /MT /D_XBOX ^
    "/Ithird_party" "/Ithird_party\xdk_compat" "/I%XEDK_DIR%\include\xbox" ^
    third_party\monocypher.c third_party\monocypher-ed25519.c "/Foobj\\"
if errorlevel 1 exit /b 1

echo [2/3] Compiling d4ro_360 core + Xbox 360 hooks (plain C89 /TC)...
"%XCL%" /nologo /c /TC /O2 /W3 /MT /D_XBOX ^
    "/I." "/Ithird_party" "/Ithird_party\xdk_compat" "/I%XEDK_DIR%\include\xbox" ^
    d4ro_config.c d4ro_crypto.c d4ro_wire.c d4ro_match_guard.c d4ro_proto.c ^
    d4ro_360_net.c d4ro_360_hooks.c d4ro_360_main.c "/Foobj\\"
if errorlevel 1 exit /b 1

echo [3/3] Linking d4ro_360.dll and packing d4ro_360.xex...
"%XLINK%" /nologo /DLL /ENTRY:DllMain /NODEFAULTLIB /MACHINE:PPCBE ^
    "/LIBPATH:%XEDK_DIR%\lib\xbox" ^
    obj\monocypher.obj obj\monocypher-ed25519.obj ^
    obj\d4ro_config.obj obj\d4ro_crypto.obj obj\d4ro_wire.obj obj\d4ro_match_guard.obj obj\d4ro_proto.obj ^
    obj\d4ro_360_net.obj obj\d4ro_360_hooks.obj obj\d4ro_360_main.obj ^
    xboxkrnl.lib xapilib.lib libcmt.lib ^
    "/OUT:d4ro_360.dll"
if errorlevel 1 exit /b 1

"%XIMAGEXEX%" /nologo /config:xex_title.xml /out:d4ro_360.xex d4ro_360.dll
if errorlevel 1 exit /b 1

echo.
echo Built d4ro_360.xex cleanly!
echo Copy d4ro_360.xex beside DOA4 Rev 1 default.xex (NO doa4mods loaded).
echo Built-in defaults connect to doa4online.duckdns.org:7400 automatically; d4ro_360.ini is optional.
