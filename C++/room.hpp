#pragma once

#include "base_enemy.hpp"

#include <memory>

class Room
{
private:
    std::weak_ptr<BaseEnemy> m_enemy;

public:
    Room();
    ~Room();

    void SetEnemy(const std::shared_ptr<BaseEnemy>& enemy);
    void Describe() const;
    void AttackEnemy(int damage);
    void AnnounceVisitor(const BaseEnemy& visitor) const;
};