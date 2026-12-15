#include "boss.hpp"

#include <iostream>
#include <utility>

Boss::Boss(
    std::string_view name,
    int health,
    int damage,
    std::string_view title,
    int rageMultiplier,
    std::shared_ptr<Loot> loot,
    std::unique_ptr<IAttackStrategy> strategy)
    : BaseEnemy{ name, health, damage, std::move(loot), std::move(strategy) }
    , m_title{ title.empty() ? "Владыка" : title }
    , m_rageMultiplier{ rageMultiplier > 0 ? rageMultiplier : 1 }
{
    std::cout << "  [Конструктор Boss] Титул: " << m_title << "\n";
}

Boss::Boss()
    : BaseEnemy{}
    , m_title{ "Безымянный босс" }
    , m_rageMultiplier{ 2 }
{
    std::cout << "  [Конструктор Boss по умолчанию]\n";
}

Boss::Boss(const Boss& other)
    : BaseEnemy{ other }
    , m_title{ other.m_title }
    , m_rageMultiplier{ other.m_rageMultiplier }
{
    std::cout << "  [Копирование Boss]\n";
}

Boss::Boss(Boss&& other) noexcept
    : BaseEnemy{ std::move(other) }
    , m_title{ std::move(other.m_title) }
    , m_rageMultiplier{ other.m_rageMultiplier }
{
    std::cout << "  [Перемещение Boss]\n";
}

Boss& Boss::operator=(const Boss& other)
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(other);
    m_title          = other.m_title;
    m_rageMultiplier = other.m_rageMultiplier;
    return *this;
}

Boss& Boss::operator=(Boss&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(std::move(other));
    m_title          = std::move(other.m_title);
    m_rageMultiplier = other.m_rageMultiplier;
    return *this;
}

Boss::~Boss() noexcept
{
    std::cout << "  [Деструктор ~Boss] #" << GetId() << "\n";
}

int Boss::CalculateAttackDamage() const
{
    return ComputeStrategyDamage(GetDamage() * (m_rageMultiplier - 1));
}

std::unique_ptr<BaseEnemy> Boss::Clone() const
{
    return std::make_unique<Boss>(*this);
}

std::string Boss::Describe() const
{
    return "=== БОСС === " + m_title + " | " + FormatHeader()
           + " | Ярость x" + std::to_string(m_rageMultiplier)
           + " | Стратегия: " + GetStrategyName()
           + " (удар: " + std::to_string(CalculateAttackDamage()) + ")";
}

void Boss::ReceiveDamage(int amount)
{
    TakeDamage(amount);
}

bool Boss::CanReceiveDamage() const noexcept
{
    return IsAlive();
}