#pragma once

#include "base_enemy.hpp"

class Boss : public BaseEnemy
{
private:
    std::string m_title{ "Владыка" };
    int m_rageMultiplier{ 2 };
    bool m_enraged{ false };

public:
    Boss(
        std::string_view name,
        int health,
        int damage,
        std::string_view title,
        int rageMultiplier,
        std::shared_ptr<Loot> loot,
        std::unique_ptr<IAttackStrategy> strategy = nullptr);
    Boss();
    Boss(const Boss& other);
    Boss(Boss&& other) noexcept;
    Boss& operator=(const Boss& other);
    Boss& operator=(Boss&& other) noexcept;
    ~Boss() noexcept override;

    [[nodiscard]] int CalculateAttackDamage() const override;
    [[nodiscard]] std::unique_ptr<BaseEnemy> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] bool TryEnrage();
    [[nodiscard]] bool IsEnraged() const noexcept { return m_enraged; }
    [[nodiscard]] int GetRageMultiplier() const noexcept { return m_rageMultiplier; }
    [[nodiscard]] std::string_view GetTitle() const noexcept { return m_title; }
};
