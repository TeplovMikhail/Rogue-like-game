#pragma once

#include "gold.hpp"
#include "inventory.hpp"
#include "item.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

enum class HeroClass
{
    Warrior,
    Rogue,
    Mage
};

struct CharacterBaseStats
{
    int maxHealth{ 100 };
    int damage{ 10 };
    int moveSpeed{ 3 };
    int attackSpeed{ 1 };
};

struct DamageResult
{
    int absorbedByShield{ 0 };
    int healthLost{ 0 };
};

class Hero
{
public:
    static constexpr int kMaxHealthCap = 500;
    static constexpr int kDamageCap = 999;
    static constexpr int kMoveSpeedCap = 15;
    static constexpr int kAttackSpeedCap = 5;
    static constexpr int kLifestealCap = 75;
    static constexpr std::size_t kNoWeapon = static_cast<std::size_t>(-1);

private:
    HeroClass m_class;
    std::string m_name;
    std::string m_description;
    CharacterBaseStats m_base;

    int m_health{ 0 };
    int m_maxHealth{ 0 };
    int m_damage{ 0 };
    int m_moveSpeed{ 0 };
    int m_attackSpeed{ 0 };
    int m_lifestealPercent{ 0 };
    int m_shieldAtCombatStart{ 0 };
    int m_shield{ 0 };

    Inventory m_inventory;
    std::size_t m_equippedWeapon{ kNoWeapon };
    Gold m_gold{};

    void RecalculateStats() noexcept;
    void EraseItemAt(std::size_t index) noexcept;

public:
    Hero(
        HeroClass heroClass,
        std::string name,
        std::string description,
        CharacterBaseStats base,
        std::vector<std::shared_ptr<Item>> startingItems,
        std::size_t equippedWeaponIndex,
        std::size_t inventoryCapacity = 6);

    [[nodiscard]] static std::unique_ptr<Hero> CreateWarrior();
    [[nodiscard]] static std::unique_ptr<Hero> CreateRogue();
    [[nodiscard]] static std::unique_ptr<Hero> CreateMage();
    [[nodiscard]] static std::vector<HeroClass> AllClasses();
    [[nodiscard]] static std::string ClassTitle(HeroClass heroClass);

    [[nodiscard]] HeroClass GetClass() const noexcept { return m_class; }
    [[nodiscard]] std::string_view GetName() const noexcept { return m_name; }
    [[nodiscard]] std::string_view GetDescription() const noexcept { return m_description; }
    [[nodiscard]] const CharacterBaseStats& GetBaseStats() const noexcept { return m_base; }

    [[nodiscard]] int GetHealth() const noexcept { return m_health; }
    [[nodiscard]] int GetMaxHealth() const noexcept { return m_maxHealth; }
    [[nodiscard]] int GetDamage() const noexcept { return m_damage; }
    [[nodiscard]] int GetMoveSpeed() const noexcept { return m_moveSpeed; }
    [[nodiscard]] int GetAttackSpeed() const noexcept { return m_attackSpeed; }
    [[nodiscard]] int GetLifestealPercent() const noexcept { return m_lifestealPercent; }
    [[nodiscard]] int GetShield() const noexcept { return m_shield; }
    [[nodiscard]] int GetShieldAtCombatStart() const noexcept { return m_shieldAtCombatStart; }
    [[nodiscard]] const Gold& GetGold() const noexcept { return m_gold; }
    [[nodiscard]] bool IsAlive() const noexcept { return m_health > 0; }
    [[nodiscard]] int GetDodgeChance() const noexcept;
    [[nodiscard]] int GetFleeChance() const noexcept;
    [[nodiscard]] bool HasEquippedWeapon() const noexcept { return m_equippedWeapon != kNoWeapon; }

    [[nodiscard]] const Inventory& GetInventory() const noexcept { return m_inventory; }
    [[nodiscard]] std::shared_ptr<Item> GetItem(std::size_t index) const { return m_inventory.Get(index); }
    [[nodiscard]] bool IsItemActive(std::size_t index) const;
    [[nodiscard]] bool HasKey() const;

    bool PickUp(const std::shared_ptr<Item>& item);
    bool EquipWeapon(std::size_t index);
    bool ActivateArtifact(std::size_t index);

    void RemoveConsumedItem(std::size_t index);

    bool DiscardItem(std::size_t index);

    bool ConsumeKey();

    void AddGold(Gold amount);
    [[nodiscard]] bool CanAfford(const Gold& amount) const noexcept;
    bool TrySpendGold(const Gold& amount);
    void AddShield(int amount);
    void OnCombatStart();
    int Heal(int amount);
    int HealByPercent(int percent);
    DamageResult TakeHit(int incomingDamage);
};
