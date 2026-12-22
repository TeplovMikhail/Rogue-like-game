#include "loot.hpp"

Loot::Loot(std::string_view title, int goldValue)
    : m_title{ title.empty() ? "Хлам" : title }
    , m_goldValue{ goldValue >= 0 ? goldValue : 0 }
{}

std::string Loot::Describe() const
{
    return m_title + " (" + std::to_string(m_goldValue) + " зол.)";
}
