# Fixed dark palette for metapad

This fork adds an initial fixed dark palette for the legacy Win32 (no Rich Edit) build. It uses metapad's existing system-color-based editor painting and provides dark replacements for common Win32 system-color queries; the colors are compile-time fixed and do not depend on Windows dark mode.

## Build with MinGW-w64 32-bit

From the repository root, with the i686 MinGW-w64 compiler and resource compiler on `PATH`, run:

```bat
build-dark.bat
```

The script checks that `gcc -dumpmachine` reports `i686-w64-mingw32`, compiles the resources, and produces `metapad-dark.exe`. It does not modify the original `metapad.exe` or the user's saved metapad settings.

The initial implementation focuses on the editor and Win32 surfaces whose colors metapad obtains through `GetSysColor`/`GetSysColorBrush`. This is not a full custom repaint of every native common control or the Windows non-client title bar; those need separate validation and treatment. The palette wrapper is isolated in `dark_theme.h` so it can be refined without importing the Windhawk hook code, which targets Windows Notepad rather than metapad.

This is a derivative of metapad, which is distributed under GPL-3.0-or-later. Preserve the applicable license notices when redistributing modified builds.
