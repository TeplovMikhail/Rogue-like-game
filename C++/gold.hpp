#pragma once

#include <iomanip>
#include <ostream>

class Gold
{
private:
    long long m_copper{ 0 };

public:
    Gold() = default;
    explicit Gold(long long gold, int copper = 0) noexcept
        : m_copper{ gold * 100 + copper }
    {}

    [[nodiscard]] long long GetGoldPart() const noexcept { return m_copper / 100; }
    [[nodiscard]] long long GetCopperPart() const noexcept { return m_copper % 100; }
    [[nodiscard]] long long TotalCopper() const noexcept { return m_copper; }

    Gold& operator+=(Gold other) noexcept
    {
        m_copper += other.m_copper;
        return *this;
    }

    Gold& operator-=(Gold other) noexcept
    {
        m_copper -= other.m_copper;
        return *this;
    }

    Gold& operator*=(int multiplier) noexcept
    {
        m_copper *= multiplier;
        return *this;
    }

    friend Gold operator+(Gold left, Gold right) noexcept
    {
        left += right;
        return left;
    }

    friend Gold operator-(Gold left, Gold right) noexcept
    {
        left -= right;
        return left;
    }

    friend Gold operator*(Gold value, int multiplier) noexcept
    {
        value *= multiplier;
        return value;
    }

    friend Gold operator*(int multiplier, Gold value) noexcept
    {
        return value * multiplier;
    }

    auto operator<=>(const Gold&) const = default;

    friend std::ostream& operator<<(std::ostream& out, Gold money)
    {
        const long long absCopper = money.m_copper < 0 ? -money.m_copper : money.m_copper;
        if (money.m_copper < 0)
        {
            out << '-';
        }
        return out << (absCopper / 100) << ','
                   << std::setw(2) << std::setfill('0') << (absCopper % 100)
                   << std::setfill(' ') << " зол.";
    }
};
