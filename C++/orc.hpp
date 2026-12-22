#pragma once

#include "base_enemy.hpp"

class Orc : public BaseEnemy
{
private:
    int m_maxHealth{ 1 };

public:
    Orc(
        std::string_view name,
        int health,
        int damage,
        std::shared_ptr<Loot> loot,
        std::unique_ptr<IAttackStrategy> strategy = nullptr);
    Orc(const Orc& other);
    Orc(Orc&& other) noexcept;
    Orc& operator=(const Orc& other);
    Orc& operator=(Orc&& other) noexcept;
    ~Orc() noexcept override;

    [[nodiscard]] int CalculateAttackDamage() const override;
    [[nodiscard]] std::unique_ptr<BaseEnemy> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] int GetFuryBonus() const noexcept;
    [[nodiscard]] int GetInitialHealth() const noexcept { return m_maxHealth; }
};
