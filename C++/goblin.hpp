#pragma once

#include "base_enemy.hpp"
#include "i_damageable.hpp"

class Goblin : public BaseEnemy, public IDamageable
{
private:
    int m_agility{ 1 };

public:
    Goblin(
        std::string_view name,
        int health,
        int damage,
        int agility,
        std::shared_ptr<Loot> loot,
        std::unique_ptr<IAttackStrategy> strategy = nullptr);
    Goblin();
    Goblin(const Goblin& other);
    Goblin(Goblin&& other) noexcept;
    Goblin& operator=(const Goblin& other);
    Goblin& operator=(Goblin&& other) noexcept;
    ~Goblin() noexcept override;

    [[nodiscard]] int CalculateAttackDamage() const override;
    [[nodiscard]] std::unique_ptr<BaseEnemy> Clone() const override;
    [[nodiscard]] std::string Describe() const override;

    // Скрывает метод BaseEnemy::GetCategoryTag() для демонстрации раннего связывания
    [[nodiscard]] std::string GetCategoryTag() const { return "Goblin (скрыто от BaseEnemy)"; }

    void ReceiveDamage(int amount) override;
    [[nodiscard]] bool CanReceiveDamage() const noexcept override;

    [[nodiscard]] int GetAgility() const noexcept
    {
        return m_agility;
    }
};