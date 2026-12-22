#include "console_style.hpp"
#include "game.hpp"

#include <charconv>
#include <cstdint>
#include <iostream>
#include <string_view>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    std::uint32_t ParseSeed(std::string_view text)
    {
        std::uint32_t value = 0;
        const auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
        if (ec == std::errc{} && ptr == text.data() + text.size())
        {
            return value;
        }
        return 0;
    }
}

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    console::EnableColor();

    std::cout << std::boolalpha;

    std::uint32_t seed = 0;
    for (int i = 1; i < argc; ++i)
    {
        const std::string_view arg = argv[i];
        if (arg == "--seed" && i + 1 < argc)
        {
            seed = ParseSeed(argv[++i]);
        }
    }

    Game game(seed);
    game.Run();
    return 0;
}
