#include "combat_actions.hpp"
#include "game_exceptions.hpp"

#include <algorithm>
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

const BaseEnemy* FindEnemy(const EnemyList& enemies, std::string_view name)
{
    const auto found = std::ranges::find_if(enemies, [name](const auto& enemy) {
        return enemy && enemy->GetName() == name;
    });
    return found != enemies.end() ? found->get() : nullptr;
}

const BaseEnemy* FindEnemy(const EnemyList& enemies, int id)
{
    const auto found = std::ranges::find_if(enemies, [id](const auto& enemy) {
        return enemy && enemy->GetId() == id;
    });
    return found != enemies.end() ? found->get() : nullptr;
}
