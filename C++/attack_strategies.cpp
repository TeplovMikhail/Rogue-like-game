#include "attack_strategies.hpp"

int StandardAttackStrategy::ComputeDamage(int baseDamage, int bonus) const noexcept
{
    const int safeBase  = baseDamage > 0 ? baseDamage : 0;
    const int safeBonus = bonus > 0 ? bonus : 0;
    return safeBase + safeBonus;
}

const char* StandardAttackStrategy::StrategyName() const noexcept
{
    return "Обычная атака";
}

BerserkAttackStrategy::BerserkAttackStrategy(int multiplier) noexcept
    : m_multiplier{ multiplier > 0 ? multiplier : 2 }
{}

int BerserkAttackStrategy::ComputeDamage(int baseDamage, int bonus) const noexcept
{
    const int safeBase  = baseDamage > 0 ? baseDamage : 0;
    const int safeBonus = bonus > 0 ? bonus : 0;
    return (safeBase + safeBonus) * m_multiplier;
}

const char* BerserkAttackStrategy::StrategyName() const noexcept
{
    return "Ярость берсерка";
}
