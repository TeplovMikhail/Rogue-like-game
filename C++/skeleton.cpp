#include "skeleton.hpp"

#include <algorithm>
#include <utility>

Skeleton::Skeleton(
    std::string_view name,
    int health,
    int damage,
    int armor,
    std::shared_ptr<Loot> loot,
    std::unique_ptr<IAttackStrategy> strategy)
    : BaseEnemy{ name, health, damage, std::move(loot), std::move(strategy) }
    , m_armor{ armor >= 0 ? armor : 0 }
{}

Skeleton::Skeleton(const Skeleton& other)
    : BaseEnemy{ other }
    , m_armor{ other.m_armor }
{}

Skeleton::Skeleton(Skeleton&& other) noexcept
    : BaseEnemy{ std::move(other) }
    , m_armor{ other.m_armor }
{}

Skeleton& Skeleton::operator=(const Skeleton& other)
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(other);
    m_armor = other.m_armor;
    return *this;
}

Skeleton& Skeleton::operator=(Skeleton&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(std::move(other));
    m_armor = other.m_armor;
    return *this;
}

Skeleton::~Skeleton() noexcept = default;

int Skeleton::MitigateDamage(int rawDamage) const noexcept
{
    return std::max(1, rawDamage - m_armor);
}

int Skeleton::CalculateAttackDamage() const
{
    return ComputeStrategyDamage(m_armor / 2);
}

std::unique_ptr<BaseEnemy> Skeleton::Clone() const
{
    return std::make_unique<Skeleton>(*this);
}

std::string Skeleton::Describe() const
{
    return BaseEnemy::Describe()
           + ", класс: Скелет (броня: " + std::to_string(m_armor)
           + ", стратегия: " + GetStrategyName()
           + ", итоговый урон: " + std::to_string(CalculateAttackDamage()) + ")";
}
