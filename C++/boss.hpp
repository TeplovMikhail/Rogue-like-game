#pragma once

#include "base_enemy.hpp"
#include "i_damageable.hpp"

class Boss : public BaseEnemy, public IDamageable
{
private:
    std::string m_title{ "Владыка" };
    int m_rageMultiplier{ 2 };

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

    // Скрывает метод BaseEnemy::GetCategoryTag() для демонстрации раннего связывания
    [[nodiscard]] std::string GetCategoryTag() const { return "Boss (скрыто от BaseEnemy)"; }

    void ReceiveDamage(int amount) override;
    [[nodiscard]] bool CanReceiveDamage() const noexcept override;
};