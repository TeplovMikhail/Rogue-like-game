#pragma once

#include "i_attack_strategy.hpp"

class StandardAttackStrategy final : public IAttackStrategy
{
public:
    [[nodiscard]] int ComputeDamage(int baseDamage, int bonus) const noexcept override;
    [[nodiscard]] const char* StrategyName() const noexcept override;
};

class BerserkAttackStrategy final : public IAttackStrategy
{
private:
    int m_multiplier{ 2 };

public:
    explicit BerserkAttackStrategy(int multiplier = 2) noexcept;
    [[nodiscard]] int ComputeDamage(int baseDamage, int bonus) const noexcept override;
    [[nodiscard]] const char* StrategyName() const noexcept override;
};
