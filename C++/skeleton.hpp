#pragma once

#include "base_enemy.hpp"

class Skeleton : public BaseEnemy
{
private:
    int m_armor{ 0 };

public:
    Skeleton(
        std::string_view name,
        int health,
        int damage,
        int armor,
        std::shared_ptr<Loot> loot,
        std::unique_ptr<IAttackStrategy> strategy = nullptr);
    Skeleton(const Skeleton& other);
    Skeleton(Skeleton&& other) noexcept;
    Skeleton& operator=(const Skeleton& other);
    Skeleton& operator=(Skeleton&& other) noexcept;
    ~Skeleton() noexcept override;

    [[nodiscard]] int MitigateDamage(int rawDamage) const noexcept override;
    [[nodiscard]] int CalculateAttackDamage() const override;
    [[nodiscard]] std::unique_ptr<BaseEnemy> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] int GetArmor() const noexcept { return m_armor; }
};
