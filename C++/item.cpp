#include "item.hpp"

#include <algorithm>
#include <array>
#include <utility>
#include <vector>

const char* ItemKindName(ItemKind kind) noexcept
{
    switch (kind)
    {
    case ItemKind::Weapon:     return "оружие";
    case ItemKind::Artifact:   return "артефакт";
    case ItemKind::Consumable: return "расходник";
    }
    return "предмет";
}

const char* ItemStateName(ItemState state) noexcept
{
    switch (state)
    {
    case ItemState::InRoom:      return "в комнате";
    case ItemState::InInventory: return "в инвентаре";
    case ItemState::InUse:       return "используется";
    case ItemState::Consumed:    return "использован";
    }
    return "неизвестно";
}

Item::Item(std::string name, std::string description, int value)
    : m_name{ name.empty() ? "Безымянный предмет" : std::move(name) }
    , m_description{ description.empty() ? "Без описания" : std::move(description) }
    , m_value{ value >= 0 ? value : 0 }
{}

std::string Item::Describe() const
{
    std::string text = m_name + " [" + ItemKindName(GetKind()) + "] — " + m_description;
    if (m_state == ItemState::InUse)
    {
        text += " (используется)";
    }
    return text;
}

Weapon::Weapon(std::string name, std::string description, int value, StatBonus bonus)
    : Item{ std::move(name), std::move(description), value }
    , m_bonus{ bonus }
{
    m_bonus.maxHealth = 0;
    m_bonus.moveSpeed = 0;
    m_bonus.lifestealPercent = 0;
    m_bonus.shieldAtCombatStart = 0;
    if (m_bonus.damage < 0)
    {
        m_bonus.damage = 0;
    }
    if (m_bonus.attackSpeed < 0)
    {
        m_bonus.attackSpeed = 0;
    }
}

std::string Weapon::Describe() const
{
    std::string text = m_name + " [" + ItemKindName(GetKind()) + "] — " + m_description
                       + " (+" + std::to_string(m_bonus.damage) + " к урону";
    if (m_bonus.attackSpeed > 0)
    {
        text += ", +" + std::to_string(m_bonus.attackSpeed) + " к скорости атаки";
    }
    text += ")";
    if (m_state == ItemState::InUse)
    {
        text += " (используется)";
    }
    return text;
}

Artifact::Artifact(std::string name, std::string description, int value, StatBonus bonus)
    : Item{ std::move(name), std::move(description), value }
    , m_bonus{ bonus }
{}

Consumable::Consumable(std::string name, std::string description, int value, ConsumableEffect effect, int power)
    : Item{ std::move(name), std::move(description), value }
    , m_effect{ effect }
    , m_power{ power > 0 ? power : 1 }
{}

namespace
{
    struct WeaponTemplate
    {
        const char* name;
        const char* description;
        int damageBonus;
        int value;
    };

    struct ArtifactTemplate
    {
        const char* name;
        const char* description;
        int value;
        StatBonus bonus;
    };

    const std::array<std::array<WeaponTemplate, 4>, 3> kWeapons{ {
        { {
            { "Короткий меч", "Надёжный клинок подземного наёмника.", 4, 30 },
            { "Боевой топор", "Тяжёлый, но сильно бьёт.", 5, 35 },
            { "Булава стражника", "Простая, зато безотказная.", 4, 30 },
            { "Копьё ополченца", "Держит врага на расстоянии.", 4, 30 },
        } },
        { {
            { "Рунный клинок", "На лезвии светятся древние знаки.", 8, 70 },
            { "Секира палача", "Повидала немало голов.", 9, 80 },
            { "Жезл пламени", "Выпускает сгустки огня.", 8, 70 },
            { "Клинок ветерана", "Оружие опытного бойца.", 8, 75 },
        } },
        { {
            { "Клинок зари", "Режет тьму, как рассвет.", 13, 130 },
            { "Молот титанов", "Сокрушает любую броню.", 15, 150 },
            { "Коса жнеца", "Собирает души врагов.", 13, 130 },
            { "Копьё дракона", "Пронзает даже каменную чешую.", 14, 140 },
        } },
    } };

    const std::array<ArtifactTemplate, 6> kArtifacts{ {
        { "Сердце титана", "Увеличивает максимальное здоровье на 30.", 80, StatBonus{ .maxHealth = 30 } },
        { "Кольцо силы", "Увеличивает урон на 5.", 75, StatBonus{ .damage = 5 } },
        { "Сапоги ветра", "Увеличивают скорость бега на 2.", 60, StatBonus{ .moveSpeed = 2 } },
        { "Перчатка берсерка", "Увеличивает скорость атаки на 1 — дополнительный удар в раунде.", 110, StatBonus{ .attackSpeed = 1 } },
        { "Кровавый амулет", "Даёт +2 к урону и восстанавливает 25% нанесённого урона.", 90, StatBonus{ .damage = 2, .lifestealPercent = 25 } },
        { "Оберег стойкости", "Даёт +20 к максимальному здоровью и 15 щита в начале каждого боя.", 85, StatBonus{ .maxHealth = 20, .shieldAtCombatStart = 15 } },
    } };
}

ItemFactory::ItemFactory(std::mt19937& rng)
    : m_rng{ rng }
{}

void ItemFactory::Reset()
{
    m_generatedArtifacts.clear();
}

void ItemFactory::MarkArtifactUsed(std::string_view name)
{
    m_generatedArtifacts.insert(std::string(name));
}

std::shared_ptr<Weapon> ItemFactory::CreateWeapon(int level)
{
    const int tier = std::clamp(level, 1, 3) - 1;
    const auto& row = kWeapons[static_cast<std::size_t>(tier)];
    std::uniform_int_distribution<std::size_t> pick(0, row.size() - 1);
    const WeaponTemplate& t = row[pick(m_rng)];

    StatBonus bonus;
    bonus.damage = t.damageBonus;
    return std::make_shared<Weapon>(t.name, t.description, t.value, bonus);
}

std::shared_ptr<Artifact> ItemFactory::CreateArtifact()
{
    std::vector<std::size_t> available;
    for (std::size_t i = 0; i < kArtifacts.size(); ++i)
    {
        if (m_generatedArtifacts.find(kArtifacts[i].name) == m_generatedArtifacts.end())
        {
            available.push_back(i);
        }
    }
    if (available.empty())
    {
        return nullptr;
    }

    std::uniform_int_distribution<std::size_t> pick(0, available.size() - 1);
    const ArtifactTemplate& t = kArtifacts[available[pick(m_rng)]];
    m_generatedArtifacts.insert(t.name);
    return std::make_shared<Artifact>(t.name, t.description, t.value, t.bonus);
}

std::shared_ptr<Consumable> ItemFactory::CreateHealingPotion() const
{
    return std::make_shared<Consumable>(
        "Зелье лечения",
        "Восстанавливает 50% максимального здоровья.",
        25,
        ConsumableEffect::Heal,
        50);
}

std::shared_ptr<Consumable> ItemFactory::CreateShieldScroll() const
{
    return std::make_shared<Consumable>(
        "Свиток щита",
        "Окружает героя барьером на 35 единиц урона.",
        30,
        ConsumableEffect::Shield,
        35);
}

std::shared_ptr<Consumable> ItemFactory::CreateKey() const
{
    return std::make_shared<Consumable>(
        "Ключ от сокровищницы",
        "Открывает запертую сокровищницу (тратится при входе).",
        20,
        ConsumableEffect::Key,
        1);
}

std::shared_ptr<Consumable> ItemFactory::CreateConsumable(bool allowKey)
{
    std::uniform_int_distribution<int> roll(0, 99);
    const int value = roll(m_rng);
    if (!allowKey)
    {
        return value < 60 ? CreateHealingPotion() : CreateShieldScroll();
    }
    if (value < 45)
    {
        return CreateHealingPotion();
    }
    if (value < 75)
    {
        return CreateShieldScroll();
    }
    return CreateKey();
}

std::shared_ptr<Item> ItemFactory::CreateEquipment(int level, bool allowArtifact)
{
    std::uniform_int_distribution<int> roll(0, 99);
    if (allowArtifact && roll(m_rng) < 50)
    {
        if (auto artifact = CreateArtifact())
        {
            return artifact;
        }
    }
    return CreateWeapon(level);
}

std::shared_ptr<Item> ItemFactory::CreateTreasureItem(int level, bool elite)
{
    std::uniform_int_distribution<int> roll(0, 99);
    const int equipmentChance = elite ? 70 : 55;
    if (roll(m_rng) < equipmentChance)
    {
        return CreateEquipment(level + (elite ? 1 : 0), true);
    }
    return CreateConsumable(true);
}

std::shared_ptr<Item> ItemFactory::CreateBossTrophy(int level)
{
    std::uniform_int_distribution<int> roll(0, 99);
    if (roll(m_rng) < 65)
    {
        return CreateEquipment(level + 1, true);
    }
    return CreateConsumable(true);
}
