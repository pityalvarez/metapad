@echo off
setlocal

rem Build the legacy, no-Rich-Edit metapad variant with the fixed dark palette.
rem Run this batch file from the repository root, next to metapad.c.

where gcc >nul 2>nul
if errorlevel 1 (
    echo ERROR: gcc was not found on PATH. Add your MinGW bin folder to PATH.
    exit /b 1
)

where windres >nul 2>nul
if errorlevel 1 (
    echo ERROR: windres was not found on PATH. Install MinGW binutils and add its bin folder to PATH.
    exit /b 1
)

where powershell.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: Windows PowerShell was not found; it is required to prepare the legacy source for GCC.
    exit /b 1
)

for /f %%T in ('gcc -dumpmachine') do set TARGET=%%T
echo MinGW target: %TARGET%
if not "%TARGET%"=="i686-w64-mingw32" (
    echo ERROR: This legacy source requires the 32-bit i686-w64-mingw32 compiler.
    echo Open the MSYS2 MinGW 32-bit terminal or put C:\msys64\mingw32\bin first on PATH.
    exit /b 1
)

powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0prepare-dark-build.ps1"
if errorlevel 1 exit /b 1

windres -DNO_RICH_EDIT metapad.rc -O coff -o metapad-res.o
if errorlevel 1 exit /b 1

gcc -include dark_theme.h -DNO_RICH_EDIT -DWIN32 -D_WINDOWS -O2 -mwindows metapad-dark.c cencode.c cdecode.c metapad-res.o -o metapad-dark.exe -lcomctl32 -lcomdlg32 -ladvapi32 -lshell32 -lgdi32 -luser32
if errorlevel 1 exit /b 1

echo.
echo Build succeeded: metapad-dark.exe
