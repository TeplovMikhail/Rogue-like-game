#pragma once

#include "base_enemy.hpp"
#include "i_damageable.hpp"

#include <memory>
#include <string_view>
#include <vector>

void InflictDirectHit(IDamageable& target, int amount);
void TryStrikeEnemy(BaseEnemy& enemy, int amount);

using EnemyList = std::vector<std::shared_ptr<BaseEnemy>>;

const BaseEnemy* FindEnemy(const EnemyList& enemies, std::string_view name);
const BaseEnemy* FindEnemy(const EnemyList& enemies, int id);