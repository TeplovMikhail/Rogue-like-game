#pragma once

#include "base_enemy.hpp"
#include "i_damageable.hpp"

void InflictDirectHit(IDamageable& target, int amount);
void TryStrikeEnemy(BaseEnemy& enemy, int amount);