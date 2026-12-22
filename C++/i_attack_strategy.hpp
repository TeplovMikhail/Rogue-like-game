#pragma once

class IAttackStrategy
{
public:
    virtual ~IAttackStrategy() noexcept = default;

    [[nodiscard]] virtual int ComputeDamage(int baseDamage, int bonus) const noexcept = 0;
    [[nodiscard]] virtual const char* StrategyName() const noexcept = 0;
};
