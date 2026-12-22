#pragma once

#include <string>
#include <string_view>

namespace console
{
    inline bool g_colorEnabled = false;

    void EnableColor();
    [[nodiscard]] bool Enabled() noexcept;

    [[nodiscard]] inline const char* Reset() noexcept { return g_colorEnabled ? "\x1b[0m" : ""; }
    [[nodiscard]] inline const char* Bold() noexcept { return g_colorEnabled ? "\x1b[1m" : ""; }
    [[nodiscard]] inline const char* Dim() noexcept { return g_colorEnabled ? "\x1b[2m" : ""; }
    [[nodiscard]] inline const char* Gray() noexcept { return g_colorEnabled ? "\x1b[90m" : ""; }
    [[nodiscard]] inline const char* Red() noexcept { return g_colorEnabled ? "\x1b[91m" : ""; }
    [[nodiscard]] inline const char* Green() noexcept { return g_colorEnabled ? "\x1b[92m" : ""; }
    [[nodiscard]] inline const char* Yellow() noexcept { return g_colorEnabled ? "\x1b[93m" : ""; }
    [[nodiscard]] inline const char* Blue() noexcept { return g_colorEnabled ? "\x1b[94m" : ""; }
    [[nodiscard]] inline const char* Magenta() noexcept { return g_colorEnabled ? "\x1b[95m" : ""; }
    [[nodiscard]] inline const char* Cyan() noexcept { return g_colorEnabled ? "\x1b[96m" : ""; }
    [[nodiscard]] inline const char* White() noexcept { return g_colorEnabled ? "\x1b[97m" : ""; }
    [[nodiscard]] inline const char* Border() noexcept { return g_colorEnabled ? "\x1b[36m" : ""; }

    [[nodiscard]] inline std::string Paint(std::string_view text, const char* color, bool bold = false)
    {
        if (!g_colorEnabled)
        {
            return std::string(text);
        }
        std::string out;
        out.reserve(text.size() + 16);
        if (bold)
        {
            out += "\x1b[1m";
        }
        out += color;
        out += text;
        out += "\x1b[0m";
        return out;
    }

    [[nodiscard]] inline std::string BoldText(std::string_view text, const char* color)
    {
        return Paint(text, color, true);
    }
}
