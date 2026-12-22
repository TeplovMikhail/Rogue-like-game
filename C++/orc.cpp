#include "orc.hpp"

#include <algorithm>
#include <utility>

Orc::Orc(
    std::string_view name,
    int health,
    int damage,
    std::shared_ptr<Loot> loot,
    std::unique_ptr<IAttackStrategy> strategy)
    : BaseEnemy{ name, health, damage, std::move(loot), std::move(strategy) }
    , m_maxHealth{ GetMaxHealth() }
{}

Orc::Orc(const Orc& other)
    : BaseEnemy{ other }
    , m_maxHealth{ other.m_maxHealth }
{}

Orc::Orc(Orc&& other) noexcept
    : BaseEnemy{ std::move(other) }
    , m_maxHealth{ other.m_maxHealth }
{}

Orc& Orc::operator=(const Orc& other)
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(other);
    m_maxHealth = other.m_maxHealth;
    return *this;
}

Orc& Orc::operator=(Orc&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(std::move(other));
    m_maxHealth = other.m_maxHealth;
    return *this;
}

Orc::~Orc() noexcept = default;

int Orc::GetFuryBonus() const noexcept
{
    if (!IsAlive() || m_maxHealth <= 0)
    {
        return 0;
    }
    constexpr int kFuryDivisor = 4;
    constexpr int kMaxFuryBonus = 10;
    const int missing = m_maxHealth - GetHealth();
    return missing > 0 ? std::min(kMaxFuryBonus, missing / kFuryDivisor) : 0;
}

int Orc::CalculateAttackDamage() const
{
    return ComputeStrategyDamage(GetFuryBonus());
}

std::unique_ptr<BaseEnemy> Orc::Clone() const
{
    return std::make_unique<Orc>(*this);
}

std::string Orc::Describe() const
{
    return BaseEnemy::Describe()
           + ", класс: Орк (ярость: +" + std::to_string(GetFuryBonus())
           + " к урону, стратегия: " + GetStrategyName()
           + ", итоговый урон: " + std::to_string(CalculateAttackDamage()) + ")";
}
