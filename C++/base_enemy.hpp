#pragma once

#include "loot.hpp"

#include <memory>
#include <string>
#include <string_view>

class Room;

class BaseEnemy
{
private:
    inline static int s_createdCount{ 0 };

    int m_id{};
    std::string m_name{ "Безымянный" };
    int m_health{ 1 };
    int m_damage{ 0 };
    std::shared_ptr<Loot> m_loot{};

protected:

    BaseEnemy(const BaseEnemy& other);
    BaseEnemy(BaseEnemy&& other) noexcept = default;
    BaseEnemy& operator=(const BaseEnemy& other);
    BaseEnemy& operator=(BaseEnemy&& other) noexcept = default;


    [[nodiscard]] std::string FormatHeader() const;

public:
    BaseEnemy(std::string_view name, int health, int damage, std::shared_ptr<Loot> loot);
    BaseEnemy();
    virtual ~BaseEnemy();

    [[nodiscard]] static int NextId()
    {
        return ++s_createdCount;
    }

    [[nodiscard]] static int GetTotalCreated()
    {
        return s_createdCount;
    }


    [[nodiscard]] virtual int CalculateAttackDamage() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseEnemy> Clone() const = 0;


    [[nodiscard]] virtual std::string Describe() const;

    void TakeDamage(int damage);
    void EnterRoom(Room& room) const;

    [[nodiscard]] bool IsAlive() const
    {
        return m_health > 0;
    }

    [[nodiscard]] int GetId() const
    {
        return m_id;
    }

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] int GetHealth() const
    {
        return m_health;
    }

    [[nodiscard]] int GetDamage() const
    {
        return m_damage;
    }

    [[nodiscard]] std::shared_ptr<Loot> GetLoot() const
    {
        return m_loot;
    }
};