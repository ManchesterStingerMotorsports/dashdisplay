@echo off
setlocal

if not "%~2"=="" goto usage
if not "%~1"=="" if /i not "%~1"=="build" if /i not "%~1"=="preview" if /i not "%~1"=="once" goto usage

if not defined FSDASH_MSYS2_ROOT (
    set "FSDASH_MSYS2_ROOT=C:\msys64"
    if exist "C:\msys64-dashdisplay\ucrt64\bin\g++.exe" set "FSDASH_MSYS2_ROOT=C:\msys64-dashdisplay"
)
if not exist "%FSDASH_MSYS2_ROOT%\usr\bin\bash.exe" goto missing_tools
set "MSYSTEM=UCRT64"
set "FSDASH_BIN=%FSDASH_MSYS2_ROOT%\ucrt64\bin"
if not exist "%FSDASH_BIN%\g++.exe" (
    set "MSYSTEM=MINGW64"
    set "FSDASH_BIN=%FSDASH_MSYS2_ROOT%\mingw64\bin"
)
if not exist "%FSDASH_BIN%\g++.exe" goto missing_tools
if not exist "%FSDASH_MSYS2_ROOT%\usr\bin\make.exe" if not exist "%~dp0deps\preview-tools\usr\bin\make.exe" goto missing_tools
if not exist "%FSDASH_BIN%\SDL2.dll" (
    if not exist "%~dp0deps\preview-tools\mingw64\bin\SDL2.dll" goto missing_tools
    set "SDL2_ROOT=deps/preview-tools/mingw64"
)

if not exist "%~dp0deps\lvgl\lvgl.h" goto missing_deps
if not exist "%~dp0deps\lv_drivers\sdl\sdl.c" goto missing_deps

pushd "%~dp0" || exit /b 1
set "CHERE_INVOKING=1"
"%FSDASH_MSYS2_ROOT%\usr\bin\bash.exe" -lc "PATH=$PATH:$PWD/deps/preview-tools/usr/bin make -j$(nproc)"
set "result=%errorlevel%"
if not "%result%"=="0" goto done
if /i "%~1"=="build" goto done

set "PATH=%FSDASH_BIN%;%~dp0deps\preview-tools\mingw64\bin;%PATH%"
set "preview_arg=--preview"
if /i "%~1"=="once" set "preview_arg=--preview-once"
"%~dp0build\fsdash.exe" %preview_arg%
set "result=%errorlevel%"

:done
popd
exit /b %result%

:missing_tools
echo MSYS2 UCRT64 or MINGW64 with Make, GCC and SDL2 is required. 1>&2
echo Set FSDASH_MSYS2_ROOT if it is installed in a different folder. 1>&2
exit /b 1

:missing_deps
echo Place LVGL 8.3.11 in deps\lvgl and lv_drivers in deps\lv_drivers. 1>&2
exit /b 1

:usage
echo Usage: dash.cmd [build ^| preview ^| once] 1>&2
exit /b 1
