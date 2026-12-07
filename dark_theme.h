/*
 * Fixed dark palette for the legacy Win32 metapad build.
 *
 * This header is force-included when building metapad.c. It wraps the Win32
 * system-color queries used by metapad so its existing editor color handling
 * receives a dark palette without changing the saved color preferences.
 */
#ifndef METAPAD_DARK_THEME_H
#define METAPAD_DARK_THEME_H

/* Match metapad's legacy target before including Windows headers. */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifdef _WIN32_WINNT
#undef _WIN32_WINNT
#endif
#define _WIN32_WINNT 0x0400

#include <windows.h>

static COLORREF MetapadDarkThemeGetSysColor(int index)
{
    switch (index)
    {
    case COLOR_WINDOW:
        return RGB(30, 30, 30);
    case COLOR_WINDOWTEXT:
        return RGB(230, 230, 230);
    case COLOR_3DFACE:
        return RGB(43, 43, 43);
    case COLOR_BTNTEXT:
        return RGB(230, 230, 230);
    case COLOR_3DSHADOW:
        return RGB(65, 65, 65);
    case COLOR_3DHIGHLIGHT:
        return RGB(80, 80, 80);
    case COLOR_GRAYTEXT:
        return RGB(145, 145, 145);
    case COLOR_HIGHLIGHT:
        return RGB(55, 100, 150);
    case COLOR_HIGHLIGHTTEXT:
        return RGB(255, 255, 255);
    case COLOR_MENU:
        return RGB(37, 37, 38);
    case COLOR_MENUTEXT:
        return RGB(230, 230, 230);
    case COLOR_SCROLLBAR:
        return RGB(55, 55, 55);
    default:
        return GetSysColor(index);
    }
}

static HBRUSH MetapadDarkThemeGetSysColorBrush(int index)
{
    static HBRUSH windowBrush;
    static HBRUSH faceBrush;
    static HBRUSH menuBrush;
    static HBRUSH highlightBrush;
    COLORREF color;
    HBRUSH *cachedBrush = NULL;

    switch (index)
    {
    case COLOR_WINDOW:
        color = RGB(30, 30, 30);
        cachedBrush = &windowBrush;
        break;
    case COLOR_3DFACE:
        color = RGB(43, 43, 43);
        cachedBrush = &faceBrush;
        break;
    case COLOR_MENU:
        color = RGB(37, 37, 38);
        cachedBrush = &menuBrush;
        break;
    case COLOR_HIGHLIGHT:
        color = RGB(55, 100, 150);
        cachedBrush = &highlightBrush;
        break;
    default:
        return GetSysColorBrush(index);
    }

    if (!*cachedBrush)
        *cachedBrush = CreateSolidBrush(color);

    return *cachedBrush;
}

/* Replace subsequent system palette queries in metapad.c. */
#define GetSysColor MetapadDarkThemeGetSysColor
#define GetSysColorBrush MetapadDarkThemeGetSysColorBrush

#endif /* METAPAD_DARK_THEME_H */
