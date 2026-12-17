#pragma once

#include <concepts>
#include <stdexcept>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
[[nodiscard]] double CalculatePercent(T part, T whole)
{
    if (whole == static_cast<T>(0))
    {
        throw std::invalid_argument{ "CalculatePercent: делитель равен нулю" };
    }
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}