#include "combat_analytics.hpp"

#include <algorithm>
#include <iterator>
#include <numeric>

Gold TotalGold(std::span<const Gold> rewards)
{
    return std::accumulate(rewards.begin(), rewards.end(), Gold{});
}

const BaseEnemy* FindWeakestEnemy(const EnemyList& enemies)
{
    const auto found = std::ranges::min_element(enemies, [](const auto& left, const auto& right) {
        return left && right ? left->GetHealth() < right->GetHealth() : static_cast<bool>(left);
    });
    return found != enemies.end() && *found ? found->get() : nullptr;
}

const BaseEnemy* FindStrongestEnemy(const EnemyList& enemies)
{
    const auto found = std::ranges::max_element(enemies, [](const auto& left, const auto& right) {
        return left && right ? left->CalculateAttackDamage() < right->CalculateAttackDamage()
                             : static_cast<bool>(left);
    });
    return found != enemies.end() && *found ? found->get() : nullptr;
}

EnemyList CopyAliveEnemies(const EnemyList& enemies)
{
    EnemyList alive;
    std::ranges::copy_if(enemies, std::back_inserter(alive), [](const auto& enemy) {
        return enemy && enemy->IsAlive();
    });
    return alive;
}

bool HasWoundedEnemy(const EnemyList& enemies, int healthThreshold)
{
    return std::ranges::any_of(enemies, [healthThreshold](const auto& enemy) {
        return enemy && enemy->IsAlive() && enemy->GetHealth() < healthThreshold;
    });
}
