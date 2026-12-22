#pragma once

#include <memory>
#include <random>
#include <set>
#include <string>
#include <string_view>

enum class ItemKind
{
    Weapon,
    Artifact,
    Consumable
};

enum class ItemState
{
    InRoom,
    InInventory,
    InUse,
    Consumed
};

enum class ConsumableEffect
{
    Heal,
    Shield,
    Key
};

struct StatBonus
{
    int maxHealth{ 0 };
    int damage{ 0 };
    int moveSpeed{ 0 };
    int attackSpeed{ 0 };
    int lifestealPercent{ 0 };
    int shieldAtCombatStart{ 0 };

    StatBonus& operator+=(const StatBonus& other) noexcept
    {
        maxHealth += other.maxHealth;
        damage += other.damage;
        moveSpeed += other.moveSpeed;
        attackSpeed += other.attackSpeed;
        lifestealPercent += other.lifestealPercent;
        shieldAtCombatStart += other.shieldAtCombatStart;
        return *this;
    }
};

[[nodiscard]] inline StatBonus operator+(StatBonus left, const StatBonus& right) noexcept
{
    left += right;
    return left;
}

[[nodiscard]] const char* ItemKindName(ItemKind kind) noexcept;
[[nodiscard]] const char* ItemStateName(ItemState state) noexcept;

class Item
{
protected:
    std::string m_name;
    std::string m_description;
    int m_value{ 0 };
    ItemState m_state{ ItemState::InRoom };

public:
    Item(std::string name, std::string description, int value = 0);
    virtual ~Item() = default;

    [[nodiscard]] virtual ItemKind GetKind() const = 0;
    [[nodiscard]] virtual StatBonus GetBonus() const { return {}; }
    [[nodiscard]] virtual std::string GetActionName() const = 0;
    [[nodiscard]] virtual std::string Describe() const;

    [[nodiscard]] std::string_view GetName() const noexcept { return m_name; }
    [[nodiscard]] std::string_view GetDescription() const noexcept { return m_description; }
    [[nodiscard]] int GetValue() const noexcept { return m_value; }
    [[nodiscard]] ItemState GetState() const noexcept { return m_state; }
    void SetState(ItemState state) noexcept { m_state = state; }
    [[nodiscard]] bool IsInUse() const noexcept { return m_state == ItemState::InUse; }
};

class Weapon final : public Item
{
private:
    StatBonus m_bonus;

public:
    Weapon(std::string name, std::string description, int value, StatBonus bonus);

    [[nodiscard]] ItemKind GetKind() const override { return ItemKind::Weapon; }
    [[nodiscard]] StatBonus GetBonus() const override { return m_bonus; }
    [[nodiscard]] std::string GetActionName() const override { return "Экипировать"; }
    [[nodiscard]] std::string Describe() const override;
};

class Artifact final : public Item
{
private:
    StatBonus m_bonus;

public:
    Artifact(std::string name, std::string description, int value, StatBonus bonus);

    [[nodiscard]] ItemKind GetKind() const override { return ItemKind::Artifact; }
    [[nodiscard]] StatBonus GetBonus() const override { return m_bonus; }
    [[nodiscard]] std::string GetActionName() const override { return "Активировать"; }
};

class Consumable final : public Item
{
private:
    ConsumableEffect m_effect;
    int m_power{ 0 };

public:
    Consumable(std::string name, std::string description, int value, ConsumableEffect effect, int power);

    [[nodiscard]] ItemKind GetKind() const override { return ItemKind::Consumable; }
    [[nodiscard]] std::string GetActionName() const override { return "Использовать"; }
    [[nodiscard]] ConsumableEffect GetEffect() const noexcept { return m_effect; }
    [[nodiscard]] int GetPower() const noexcept { return m_power; }
};

class ItemFactory
{
private:
    std::mt19937& m_rng;
    std::set<std::string> m_generatedArtifacts;

public:
    explicit ItemFactory(std::mt19937& rng);

    void Reset();
    void MarkArtifactUsed(std::string_view name);

    [[nodiscard]] std::shared_ptr<Weapon> CreateWeapon(int level);
    [[nodiscard]] std::shared_ptr<Artifact> CreateArtifact();
    [[nodiscard]] std::shared_ptr<Consumable> CreateConsumable(bool allowKey = true);
    [[nodiscard]] std::shared_ptr<Item> CreateEquipment(int level, bool allowArtifact = true);
    [[nodiscard]] std::shared_ptr<Item> CreateTreasureItem(int level, bool elite = false);
    [[nodiscard]] std::shared_ptr<Item> CreateBossTrophy(int level);

    [[nodiscard]] std::shared_ptr<Consumable> CreateHealingPotion() const;
    [[nodiscard]] std::shared_ptr<Consumable> CreateShieldScroll() const;
    [[nodiscard]] std::shared_ptr<Consumable> CreateKey() const;
};
