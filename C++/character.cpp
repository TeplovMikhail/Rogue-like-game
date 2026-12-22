#include "character.hpp"

#include <algorithm>
#include <utility>

Hero::Hero(
    HeroClass heroClass,
    std::string name,
    std::string description,
    CharacterBaseStats base,
    std::vector<std::shared_ptr<Item>> startingItems,
    std::size_t equippedWeaponIndex,
    std::size_t inventoryCapacity)
    : m_class{ heroClass }
    , m_name{ std::move(name) }
    , m_description{ std::move(description) }
    , m_base{ base }
    , m_health{ base.maxHealth > 0 ? base.maxHealth : 1 }
    , m_maxHealth{ base.maxHealth > 0 ? base.maxHealth : 1 }
    , m_damage{ base.damage }
    , m_moveSpeed{ base.moveSpeed }
    , m_attackSpeed{ base.attackSpeed }
    , m_inventory{ inventoryCapacity }
{
    if (!startingItems.empty() && equippedWeaponIndex < startingItems.size())
    {
        const auto& weapon = startingItems[equippedWeaponIndex];
        if (weapon && weapon->GetKind() == ItemKind::Weapon)
        {
            m_inventory.Add(weapon);
            weapon->SetState(ItemState::InUse);
            m_equippedWeapon = m_inventory.Size() - 1;
        }
    }

    for (std::size_t i = 0; i < startingItems.size(); ++i)
    {
        if (i == equippedWeaponIndex)
        {
            continue;
        }
        if (startingItems[i])
        {
            m_inventory.Add(startingItems[i]);
        }
    }

    RecalculateStats();
    m_health = m_maxHealth;
}

std::unique_ptr<Hero> Hero::CreateWarrior()
{
    auto sword = std::make_shared<Weapon>(
        "Стальной меч",
        "Надёжное оружие опытного воина.",
        40,
        StatBonus{ .damage = 5 });
    auto potion = std::make_shared<Consumable>(
        "Зелье лечения",
        "Восстанавливает 50% максимального здоровья.",
        25,
        ConsumableEffect::Heal,
        50);

    std::vector<std::shared_ptr<Item>> items{ sword, potion };
    return std::make_unique<Hero>(
        HeroClass::Warrior,
        "Воин",
        "Крепкий боец ближнего боя: много здоровья и высокий урон, но низкая скорость.",
        CharacterBaseStats{ .maxHealth = 130, .damage = 12, .moveSpeed = 2, .attackSpeed = 1 },
        std::move(items),
        0);
}

std::unique_ptr<Hero> Hero::CreateRogue()
{
    auto blades = std::make_shared<Weapon>(
        "Парные клинки",
        "Лёгкие клинки, позволяющие бить сериями.",
        35,
        StatBonus{ .damage = 3 });
    auto potion = std::make_shared<Consumable>(
        "Зелье лечения",
        "Восстанавливает 50% максимального здоровья.",
        25,
        ConsumableEffect::Heal,
        50);

    std::vector<std::shared_ptr<Item>> items{ blades, potion };
    return std::make_unique<Hero>(
        HeroClass::Rogue,
        "Разбойник",
        "Быстрый и ловкий: наносит два удара за раунд и легко уклоняется, но хрупок.",
        CharacterBaseStats{ .maxHealth = 90, .damage = 8, .moveSpeed = 6, .attackSpeed = 2 },
        std::move(items),
        0);
}

std::unique_ptr<Hero> Hero::CreateMage()
{
    auto staff = std::make_shared<Weapon>(
        "Посох огня",
        "Выпускает сгустки пламени по врагам.",
        40,
        StatBonus{ .damage = 5 });
    auto potion = std::make_shared<Consumable>(
        "Зелье лечения",
        "Восстанавливает 50% максимального здоровья.",
        25,
        ConsumableEffect::Heal,
        50);
    auto scroll = std::make_shared<Consumable>(
        "Свиток щита",
        "Окружает героя барьером на 35 единиц урона.",
        30,
        ConsumableEffect::Shield,
        35);

    std::vector<std::shared_ptr<Item>> items{ staff, potion, scroll };
    return std::make_unique<Hero>(
        HeroClass::Mage,
        "Маг",
        "Хрупкий, но обладает сокрушительной магией и запасом защитных свитков.",
        CharacterBaseStats{ .maxHealth = 80, .damage = 17, .moveSpeed = 3, .attackSpeed = 1 },
        std::move(items),
        0);
}

std::vector<HeroClass> Hero::AllClasses()
{
    return { HeroClass::Warrior, HeroClass::Rogue, HeroClass::Mage };
}

std::string Hero::ClassTitle(HeroClass heroClass)
{
    switch (heroClass)
    {
    case HeroClass::Warrior: return "Воин";
    case HeroClass::Rogue:   return "Разбойник";
    case HeroClass::Mage:    return "Маг";
    }
    return "Герой";
}

void Hero::RecalculateStats() noexcept
{
    StatBonus total{};
    for (const auto& item : m_inventory.Items())
    {
        if (item && item->IsInUse())
        {
            total += item->GetBonus();
        }
    }

    const int oldMaxHealth = m_maxHealth;
    m_maxHealth = std::clamp(m_base.maxHealth + total.maxHealth, 1, kMaxHealthCap);
    m_damage = std::clamp(m_base.damage + total.damage, 0, kDamageCap);
    m_moveSpeed = std::clamp(m_base.moveSpeed + total.moveSpeed, 1, kMoveSpeedCap);
    m_attackSpeed = std::clamp(m_base.attackSpeed + total.attackSpeed, 1, kAttackSpeedCap);
    m_lifestealPercent = std::clamp(total.lifestealPercent, 0, kLifestealCap);
    m_shieldAtCombatStart = std::max(0, total.shieldAtCombatStart);

    if (m_maxHealth > oldMaxHealth)
    {
        m_health += m_maxHealth - oldMaxHealth;
    }
    m_health = std::clamp(m_health, 0, m_maxHealth);
}

void Hero::EraseItemAt(std::size_t index) noexcept
{
    if (!m_inventory.RemoveAt(index))
    {
        return;
    }
    if (m_equippedWeapon != kNoWeapon)
    {
        if (m_equippedWeapon == index)
        {
            m_equippedWeapon = kNoWeapon;
        }
        else if (m_equippedWeapon > index)
        {
            --m_equippedWeapon;
        }
    }
}

int Hero::GetDodgeChance() const noexcept
{
    return std::min(35, m_moveSpeed * 4);
}

int Hero::GetFleeChance() const noexcept
{
    return std::min(85, 25 + m_moveSpeed * 8);
}

bool Hero::IsItemActive(std::size_t index) const
{
    const auto item = m_inventory.Get(index);
    return item && item->IsInUse();
}

bool Hero::HasKey() const
{
    for (const auto& item : m_inventory.Items())
    {
        if (item && item->GetKind() == ItemKind::Consumable)
        {
            const auto consumable = std::static_pointer_cast<Consumable>(item);
            if (consumable->GetEffect() == ConsumableEffect::Key && consumable->GetState() != ItemState::Consumed)
            {
                return true;
            }
        }
    }
    return false;
}

bool Hero::PickUp(const std::shared_ptr<Item>& item)
{
    if (!item || item->GetState() != ItemState::InRoom)
    {
        return false;
    }
    return m_inventory.Add(item);
}

bool Hero::EquipWeapon(std::size_t index)
{
    const auto item = m_inventory.Get(index);
    if (!item || item->GetKind() != ItemKind::Weapon || item->IsInUse())
    {
        return false;
    }

    if (m_equippedWeapon != kNoWeapon)
    {
        if (auto oldWeapon = m_inventory.Get(m_equippedWeapon))
        {
            oldWeapon->SetState(ItemState::InInventory);
        }
    }

    item->SetState(ItemState::InUse);
    m_equippedWeapon = index;
    RecalculateStats();
    return true;
}

bool Hero::ActivateArtifact(std::size_t index)
{
    const auto item = m_inventory.Get(index);
    if (!item || item->GetKind() != ItemKind::Artifact || item->IsInUse())
    {
        return false;
    }
    item->SetState(ItemState::InUse);
    RecalculateStats();
    return true;
}

void Hero::RemoveConsumedItem(std::size_t index)
{
    const auto item = m_inventory.Get(index);
    if (!item)
    {
        return;
    }
    item->SetState(ItemState::Consumed);
    EraseItemAt(index);
}

bool Hero::DiscardItem(std::size_t index)
{
    const auto item = m_inventory.Get(index);
    if (!item)
    {
        return false;
    }
    if (m_equippedWeapon == index)
    {
        m_equippedWeapon = kNoWeapon;
    }
    item->SetState(ItemState::Consumed);
    EraseItemAt(index);
    RecalculateStats();
    return true;
}

bool Hero::ConsumeKey()
{
    const auto& items = m_inventory.Items();
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        if (items[i] && items[i]->GetKind() == ItemKind::Consumable)
        {
            const auto consumable = std::static_pointer_cast<Consumable>(items[i]);
            if (consumable->GetEffect() == ConsumableEffect::Key)
            {
                consumable->SetState(ItemState::Consumed);
                EraseItemAt(i);
                return true;
            }
        }
    }
    return false;
}

void Hero::AddGold(Gold amount)
{
    m_gold += amount;
}

bool Hero::CanAfford(const Gold& amount) const noexcept
{
    return m_gold.TotalCopper() >= amount.TotalCopper();
}

bool Hero::TrySpendGold(const Gold& amount)
{
    if (amount.TotalCopper() < 0 || !CanAfford(amount))
    {
        return false;
    }
    m_gold -= amount;
    return true;
}

void Hero::AddShield(int amount)
{
    if (amount > 0)
    {
        m_shield += amount;
    }
}

void Hero::OnCombatStart()
{
    if (m_shieldAtCombatStart > 0)
    {
        m_shield += m_shieldAtCombatStart;
    }
}

int Hero::Heal(int amount)
{
    if (amount <= 0 || m_health >= m_maxHealth)
    {
        return 0;
    }
    const int healed = std::min(amount, m_maxHealth - m_health);
    m_health += healed;
    return healed;
}

int Hero::HealByPercent(int percent)
{
    if (percent <= 0)
    {
        return 0;
    }
    const int amount = std::max(1, m_maxHealth * percent / 100);
    return Heal(amount);
}

DamageResult Hero::TakeHit(int incomingDamage)
{
    if (incomingDamage <= 0)
    {
        return {};
    }
    const int absorbed = std::min(m_shield, incomingDamage);
    m_shield -= absorbed;
    const int remaining = incomingDamage - absorbed;
    const int healthBefore = m_health;
    m_health = std::max(0, m_health - remaining);
    return DamageResult{ absorbed, healthBefore - m_health };
}
