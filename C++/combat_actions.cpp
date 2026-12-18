#include "combat_actions.hpp"
#include "game_exceptions.hpp"

#include <iostream>

void InflictDirectHit(IDamageable& target, int amount)
{
    if (amount <= 0)
    {
        throw InvalidCombatActionError{ "урон должен быть положительным" };
    }
    if (!target.CanReceiveDamage())
    {
        throw TargetDefeatedError{ "объект не может принять урон" };
    }
    target.ReceiveDamage(amount);
}

void TryStrikeEnemy(BaseEnemy& enemy, int amount)
{
    auto* damageable = dynamic_cast<IDamageable*>(&enemy);
    if (damageable == nullptr)
    {
        std::cout << "  [RTTI] " << enemy.GetName() << " не реализует IDamageable\n";
        return;
    }
    InflictDirectHit(*damageable, amount);
}