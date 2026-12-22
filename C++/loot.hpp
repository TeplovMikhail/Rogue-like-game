#pragma once

#include <string>
#include <string_view>

class Loot
{
private:
    std::string m_title{ "Ничего" };
    int m_goldValue{ 0 };

public:
    Loot(std::string_view title, int goldValue);
    Loot() = default;
    Loot(const Loot& other) = default;
    Loot(Loot&& other) noexcept = default;
    Loot& operator=(const Loot& other) = default;
    Loot& operator=(Loot&& other) noexcept = default;
    ~Loot() = default;

    [[nodiscard]] std::string_view GetTitle() const
    {
        return m_title;
    }

    [[nodiscard]] int GetGoldValue() const
    {
        return m_goldValue;
    }

    void SetTitle(std::string_view title)
    {
        m_title = std::string(title);
    }

    void SetGoldValue(int goldValue)
    {
        m_goldValue = goldValue >= 0 ? goldValue : 0;
    }

    [[nodiscard]] std::string Describe() const;
};
