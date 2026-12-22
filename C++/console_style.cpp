#include "console_style.hpp"

#include <cstdlib>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace console
{
    void EnableColor()
    {
        g_colorEnabled = false;

        if (const char* noColor = std::getenv("NO_COLOR"); noColor != nullptr && noColor[0] != '\0')
        {
            return;
        }
        if (const char* forceColor = std::getenv("ROGUELIKE_COLOR"); forceColor != nullptr && forceColor[0] != '\0'
            && forceColor[0] != '0')
        {
            g_colorEnabled = true;
            return;
        }

#ifdef _WIN32
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (handle != INVALID_HANDLE_VALUE && GetConsoleMode(handle, &mode) != 0)
        {
            if (SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0)
            {
                g_colorEnabled = true;
            }
        }
#else
        g_colorEnabled = true;
#endif
    }

    bool Enabled() noexcept
    {
        return g_colorEnabled;
    }
}
