#pragma once

#include "combat_actions.hpp"
#include "gold.hpp"

#include <span>
#include <vector>

[[nodiscard]] Gold TotalGold(std::span<const Gold> rewards);
[[nodiscard]] const BaseEnemy* FindWeakestEnemy(const EnemyList& enemies);
[[nodiscard]] const BaseEnemy* FindStrongestEnemy(const EnemyList& enemies);
[[nodiscard]] EnemyList CopyAliveEnemies(const EnemyList& enemies);
[[nodiscard]] bool HasWoundedEnemy(const EnemyList& enemies, int healthThreshold);
