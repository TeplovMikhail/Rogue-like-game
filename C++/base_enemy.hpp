#pragma once

#include "i_attack_strategy.hpp"
#include "loot.hpp"

#include <memory>
#include <ostream>
#include <string>
#include <string_view>

class BaseEnemy
{
private:
    inline static int s_createdCount{ 0 };

    int m_id{};
    std::string m_name{ "Безымянный" };
    int m_health{ 1 };
    int m_maxHealth{ 1 };
    int m_damage{ 0 };
    std::shared_ptr<Loot> m_loot{};
    std::unique_ptr<IAttackStrategy> m_strategy{};

protected:
    [[nodiscard]] int ComputeStrategyDamage(int bonus) const noexcept;
    BaseEnemy(const BaseEnemy& other);
    BaseEnemy(BaseEnemy&& other) noexcept = default;
    BaseEnemy& operator=(const BaseEnemy& other);
    BaseEnemy& operator=(BaseEnemy&& other) noexcept = default;

    [[nodiscard]] std::string FormatHeader() const;

public:
    BaseEnemy(
        std::string_view name,
        int health,
        int damage,
        std::shared_ptr<Loot> loot,
        std::unique_ptr<IAttackStrategy> strategy = nullptr);
    BaseEnemy();
    virtual ~BaseEnemy() noexcept;

    [[nodiscard]] static int NextId() noexcept { return ++s_createdCount; }
    [[nodiscard]] static int GetTotalCreated() noexcept { return s_createdCount; }

    [[nodiscard]] virtual int CalculateAttackDamage() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseEnemy> Clone() const = 0;
    [[nodiscard]] virtual std::string Describe() const;

    void SetAttackStrategy(std::unique_ptr<IAttackStrategy> strategy);
    [[nodiscard]] const char* GetStrategyName() const noexcept;

    [[nodiscard]] virtual int MitigateDamage(int rawDamage) const noexcept;
    void TakeDamage(int damage);

    [[nodiscard]] bool IsAlive() const noexcept { return m_health > 0; }
    [[nodiscard]] int GetId() const noexcept { return m_id; }
    [[nodiscard]] std::string_view GetName() const noexcept { return m_name; }
    [[nodiscard]] int GetHealth() const noexcept { return m_health; }
    [[nodiscard]] int GetMaxHealth() const noexcept { return m_maxHealth; }
    [[nodiscard]] int GetDamage() const noexcept { return m_damage; }
    [[nodiscard]] std::shared_ptr<Loot> GetLoot() const noexcept { return m_loot; }

    [[nodiscard]] bool operator==(const BaseEnemy& other) const noexcept { return m_id == other.m_id; }
    [[nodiscard]] auto operator<=>(const BaseEnemy& other) const noexcept { return m_id <=> other.m_id; }
};

std::ostream& operator<<(std::ostream& out, const BaseEnemy& enemy);
