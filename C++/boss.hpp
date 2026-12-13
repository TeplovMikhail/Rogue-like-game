#pragma once

#include "base_enemy.hpp"

class Boss final : public BaseEnemy
{
private:
    std::string m_title{ "Владыка" };
    int m_rageMultiplier{ 2 };

public:
    Boss(std::string_view name, int health, int damage, std::string_view title, int rageMultiplier, std::shared_ptr<Loot> loot);
    Boss();
    Boss(const Boss& other);
    Boss(Boss&& other) noexcept;
    Boss& operator=(const Boss& other);
    Boss& operator=(Boss&& other) noexcept;
    ~Boss() override;

    [[nodiscard]] int CalculateAttackDamage() const override;
    [[nodiscard]] std::unique_ptr<BaseEnemy> Clone() const override;
    [[nodiscard]] std::string Describe() const override;
};