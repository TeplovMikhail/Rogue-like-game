#include "level_generator.hpp"

#include "attack_strategies.hpp"
#include "boss.hpp"
#include "goblin.hpp"
#include "gold.hpp"
#include "loot.hpp"
#include "orc.hpp"
#include "skeleton.hpp"

#include <algorithm>
#include <array>
#include <random>
#include <string_view>
#include <utility>
#include <vector>

namespace
{
    struct LevelConfig
    {
        int roomCount;
        int combatRooms;
        int treasureRooms;
        int shrineRooms;
        int shopRooms;
        int minEnemies;
        int maxEnemies;
        int lockedTreasureChance;
    };

    LevelConfig GetConfig(int level)
    {
        switch (level)
        {
        case 1:  return LevelConfig{ 8, 3, 1, 1, 1, 1, 2, 0 };
        case 2:  return LevelConfig{ 9, 4, 1, 1, 1, 2, 2, 55 };
        default: return LevelConfig{ 10, 4, 2, 1, 1, 2, 2, 65 };
        }
    }

    const std::array<std::string_view, 6> kGoblinNames{ {
        "Гоблин-разведчик", "Гоблин-вор", "Гоблин-охотник",
        "Гоблин-громила", "Гоблин-берсерк", "Гоблин-костолом",
    } };

    const std::array<std::string_view, 5> kSkeletonNames{ {
        "Скелет-страж", "Скелет-воин", "Костяной лучник",
        "Скелет-рыцарь", "Скелет-палач",
    } };

    const std::array<std::string_view, 5> kOrcNames{ {
        "Орк-громила", "Орк-берсерк", "Орк-вожак",
        "Орк-палач", "Орк-костолом",
    } };

    const std::array<std::string_view, 5> kLootNames{ {
        "Кошель", "Кинжал", "Клык", "Амулет", "Обломок клинка",
    } };

    template <std::size_t N>
    std::string_view PickName(std::mt19937& rng, const std::array<std::string_view, N>& names)
    {
        std::uniform_int_distribution<std::size_t> pick(0, N - 1);
        return names[pick(rng)];
    }
}

LevelGenerator::LevelGenerator(std::mt19937& rng, ItemFactory& items)
    : m_rng{ rng }
    , m_items{ items }
{}

int LevelGenerator::RandomInt(int min, int max)
{
    if (max <= min)
    {
        return min;
    }
    std::uniform_int_distribution<int> dist(min, max);
    return dist(m_rng);
}

std::string LevelGenerator::GetLevelName(int levelNumber)
{
    switch (levelNumber)
    {
    case 1:  return "Забытые катакомбы";
    case 2:  return "Проклятые руины";
    default: return "Цитадель Моргота";
    }
}

std::string LevelGenerator::GetLevelIntro(int levelNumber)
{
    switch (levelNumber)
    {
    case 1:
        return "Вы спускаетесь в забытые катакомбы. Говорят, здесь спрятаны сокровища, "
               "но путь к ним преграждает вождь гоблинов Грызл.";
    case 2:
        return "За порталом начинаются проклятые руины. Здесь сильнее враги и больше ловушек, "
               "а в сердце руин вас ждёт хранитель Азгор.";
    default:
        return "Вы входите в цитадель Моргота. Это последний рубеж: только победив Владыку Тьмы, "
               "вы сможете завершить прохождение.";
    }
}

int LevelGenerator::GetShopPrice(const Item& item, int levelNumber)
{
    const int lvl = std::clamp(levelNumber, 1, 3);
    static constexpr std::array<int, 3> kConsumableMarkup{ 160, 260, 360 };
    static constexpr std::array<int, 3> kEquipmentMarkup{ 150, 200, 220 };
    const std::size_t index = static_cast<std::size_t>(lvl - 1);
    const int markup = item.GetKind() == ItemKind::Consumable
                           ? kConsumableMarkup[index]
                           : kEquipmentMarkup[index];
    const int raw = std::max(1, item.GetValue()) * markup / 100;
    return std::max(5, (raw + 2) / 5 * 5);
}

std::shared_ptr<BaseEnemy> LevelGenerator::CreateGoblin(int level)
{
    const int lvl = std::clamp(level, 1, 3);
    const std::string name{ PickName(m_rng, kGoblinNames) };
    const bool berserk = (lvl >= 2 && name == "Гоблин-берсерк");

    int health = 26 + (lvl - 1) * 13 + RandomInt(0, 3);
    int damage = 4 + (lvl - 1) * 3 + RandomInt(0, 1);
    const int agility = 4 + (lvl - 1) * 2 + RandomInt(0, 2);
    int gold = 8 + (lvl - 1) * 9 + RandomInt(0, 4);

    if (berserk)
    {

        const int normalDamage = damage + agility / 2;
        const int targetDamage = std::max(2, normalDamage * 14 / 10);
        damage = std::max(1, targetDamage / 2 - agility / 2);
    }

    auto loot = std::make_shared<Loot>(std::string(PickName(m_rng, kLootNames)), gold);
    std::unique_ptr<IAttackStrategy> strategy;
    if (berserk)
    {
        strategy = std::make_unique<BerserkAttackStrategy>(2);
    }
    return std::make_shared<Goblin>(name, health, damage, agility, loot, std::move(strategy));
}

std::shared_ptr<BaseEnemy> LevelGenerator::CreateSkeleton(int level)
{
    const int lvl = std::clamp(level, 1, 3);
    const std::string name{ PickName(m_rng, kSkeletonNames) };
    const int health = 24 + (lvl - 1) * 15 + RandomInt(0, 4);
    const int damage = 5 + (lvl - 1) * 3 + RandomInt(0, 1);
    const int armor = 2 + (lvl - 1) * 1 + RandomInt(0, 1);
    const int gold = 9 + (lvl - 1) * 9 + RandomInt(0, 4);

    auto loot = std::make_shared<Loot>(std::string(PickName(m_rng, kLootNames)), gold);
    return std::make_shared<Skeleton>(name, health, damage, armor, loot);
}

std::shared_ptr<BaseEnemy> LevelGenerator::CreateOrc(int level)
{
    const int lvl = std::clamp(level, 1, 3);
    const std::string name{ PickName(m_rng, kOrcNames) };
    const int health = 34 + (lvl - 1) * 18 + RandomInt(0, 5);
    const int damage = 6 + (lvl - 1) * 3 + RandomInt(0, 1);
    const int gold = 12 + (lvl - 1) * 11 + RandomInt(0, 5);

    auto loot = std::make_shared<Loot>(std::string(PickName(m_rng, kLootNames)), gold);
    return std::make_shared<Orc>(name, health, damage, loot);
}

std::shared_ptr<BaseEnemy> LevelGenerator::CreateRandomEnemy(int level)
{
    const int lvl = std::clamp(level, 1, 3);
    const int roll = RandomInt(0, 99);
    const int goblinChance = lvl == 1 ? 50 : (lvl == 2 ? 35 : 25);
    const int skeletonChance = lvl == 1 ? 30 : 35;

    if (roll < goblinChance)
    {
        return CreateGoblin(lvl);
    }
    if (roll < goblinChance + skeletonChance)
    {
        return CreateSkeleton(lvl);
    }
    return CreateOrc(lvl);
}

std::shared_ptr<BaseEnemy> LevelGenerator::CreateBoss(int level)
{
    switch (std::clamp(level, 1, 3))
    {
    case 1:
        return std::make_shared<Boss>(
            "Грызл Кровожадный",
            95,
            4,
            "Вождь гоблинов",
            2,
            std::make_shared<Loot>("Трофейный топор", 60));
    case 2:
        return std::make_shared<Boss>(
            "Азгор",
            155,
            5,
            "Хранитель руин",
            2,
            std::make_shared<Loot>("Руна хранителя", 150));
    default:
        return std::make_shared<Boss>(
            "Моргот",
            260,
            6,
            "Владыка Тьмы",
            2,
            std::make_shared<Loot>("Корона Владыки", 400));
    }
}

void LevelGenerator::PopulateCombatRoom(Room& room, int level, int enemyCount)
{
    for (int i = 0; i < enemyCount; ++i)
    {
        room.AddEnemy(CreateRandomEnemy(level));
    }
}

void LevelGenerator::PopulateTreasureRoom(Room& room, int level, bool elite)
{
    if (elite)
    {
        room.AddItem(m_items.CreateEquipment(level + 1, true));
        room.AddItem(m_items.CreateTreasureItem(level, true));
        room.AddItem(m_items.CreateConsumable(true));
        room.SetGold(Gold{ 45 + level * 25, RandomInt(0, 99) });
    }
    else
    {
        room.AddItem(m_items.CreateEquipment(level, true));
        room.AddItem(m_items.CreateConsumable(true));
        room.SetGold(Gold{ 20 + level * 15, RandomInt(0, 99) });
    }
}

void LevelGenerator::PopulateShopRoom(Room& room, int level)
{
    std::vector<std::shared_ptr<Item>> goods;
    goods.push_back(m_items.CreateHealingPotion());
    goods.push_back(m_items.CreateShieldScroll());
    goods.push_back(m_items.CreateKey());
    goods.push_back(m_items.CreateWeapon(level));

    if (auto artifact = m_items.CreateArtifact())
    {
        goods.push_back(artifact);
    }
    else
    {
        auto extraWeapon = m_items.CreateWeapon(level);
        for (int attempt = 0; attempt < 4 && extraWeapon && goods[3]
             && extraWeapon->GetName() == goods[3]->GetName(); ++attempt)
        {
            extraWeapon = m_items.CreateWeapon(level);
        }
        goods.push_back(extraWeapon);
    }

    for (const auto& item : goods)
    {
        if (item)
        {
            room.AddShopOffer(item, Gold{ GetShopPrice(*item, level) });
        }
    }
}

std::shared_ptr<Level> LevelGenerator::Generate(int levelNumber)
{
    const int level = std::clamp(levelNumber, 1, LevelGenerator::GetTotalLevels());
    const LevelConfig cfg = GetConfig(level);
    const int roomCount = cfg.roomCount;

    std::vector<std::pair<int, int>> edges;
    std::vector<int> depth(static_cast<std::size_t>(roomCount), 0);
    std::vector<int> childCount(static_cast<std::size_t>(roomCount), 0);

    for (int i = 1; i < roomCount; ++i)
    {
        int parent = 0;
        if (RandomInt(0, 99) < 45)
        {
            parent = i - 1;
        }
        else
        {
            parent = RandomInt(0, i - 1);
        }
        edges.emplace_back(parent, i);
        depth[static_cast<std::size_t>(i)] = depth[static_cast<std::size_t>(parent)] + 1;
        ++childCount[static_cast<std::size_t>(parent)];
    }

    std::vector<int> bossCandidates;
    for (int i = 1; i < roomCount; ++i)
    {
        if (childCount[static_cast<std::size_t>(i)] == 0 && depth[static_cast<std::size_t>(i)] >= 2)
        {
            bossCandidates.push_back(i);
        }
    }

    int bossRoom = 1;
    if (!bossCandidates.empty())
    {
        std::uniform_int_distribution<std::size_t> pick(0, bossCandidates.size() - 1);
        bossRoom = bossCandidates[pick(m_rng)];
    }
    else
    {
        int bestDepth = -1;
        for (int i = 1; i < roomCount; ++i)
        {
            if (depth[static_cast<std::size_t>(i)] > bestDepth)
            {
                bestDepth = depth[static_cast<std::size_t>(i)];
                bossRoom = i;
            }
        }
    }

    auto areNeighbors = [&edges](int a, int b)
    {
        for (const auto& [u, v] : edges)
        {
            if ((u == a && v == b) || (u == b && v == a))
            {
                return true;
            }
        }
        return false;
    };

    int extraEdges = level == 1 ? 1 : 2;
    for (int attempt = 0; attempt < 80 && extraEdges > 0; ++attempt)
    {
        const int a = RandomInt(0, roomCount - 1);
        const int b = RandomInt(0, roomCount - 1);
        if (a == b || areNeighbors(a, b))
        {
            continue;
        }
        const bool entranceToBoss = (a == 0 && b == bossRoom) || (b == 0 && a == bossRoom);
        if (entranceToBoss)
        {
            continue;
        }
        edges.emplace_back(a, b);
        --extraEdges;
    }

    std::vector<RoomType> types(static_cast<std::size_t>(roomCount), RoomType::Combat);
    types[0] = RoomType::Entrance;
    types[static_cast<std::size_t>(bossRoom)] = RoomType::Boss;

    std::vector<int> freeRooms;
    for (int i = 1; i < roomCount; ++i)
    {
        if (i != bossRoom)
        {
            freeRooms.push_back(i);
        }
    }
    std::shuffle(freeRooms.begin(), freeRooms.end(), m_rng);

    std::size_t cursor = 0;
    std::vector<int> treasureRooms;
    for (int i = 0; i < cfg.treasureRooms && cursor < freeRooms.size(); ++i)
    {
        const int index = freeRooms[cursor++];
        types[static_cast<std::size_t>(index)] = RoomType::Treasure;
        treasureRooms.push_back(index);
    }
    for (int i = 0; i < cfg.shrineRooms && cursor < freeRooms.size(); ++i)
    {
        types[static_cast<std::size_t>(freeRooms[cursor++])] = RoomType::Shrine;
    }
    for (int i = 0; i < cfg.shopRooms && cursor < freeRooms.size(); ++i)
    {
        types[static_cast<std::size_t>(freeRooms[cursor++])] = RoomType::Shop;
    }

    std::vector<int> lockCandidates;
    for (const int treasure : treasureRooms)
    {
        if (childCount[static_cast<std::size_t>(treasure)] == 0)
        {
            lockCandidates.push_back(treasure);
        }
    }

    std::vector<bool> locked(static_cast<std::size_t>(roomCount), false);
    if (!lockCandidates.empty() && RandomInt(0, 99) < cfg.lockedTreasureChance)
    {
        std::uniform_int_distribution<std::size_t> pick(0, lockCandidates.size() - 1);
        locked[static_cast<std::size_t>(lockCandidates[pick(m_rng)])] = true;
    }

    const std::vector<std::string_view> combatNames = [level]()
    {
        if (level == 1)
        {
            return std::vector<std::string_view>{ "Зал костей", "Тёмный коридор", "Казарма гоблинов",
                                                  "Затопленный подвал", "Кладбище искателей", "Оружейная" };
        }
        if (level == 2)
        {
            return std::vector<std::string_view>{ "Руины башни", "Зал падших", "Проклятая галерея",
                                                  "Осквернённый двор", "Костяной склеп", "Заросший переход" };
        }
        return std::vector<std::string_view>{ "Зал стражи", "Тронная галерея", "Оружейная тьмы",
                                              "Темница душ", "Врата бездны", "Зал пепла" };
    }();

    std::vector<std::string_view> shuffledNames = combatNames;
    std::shuffle(shuffledNames.begin(), shuffledNames.end(), m_rng);
    std::size_t nameCursor = 0;

    const std::string bossName = [level]()
    {
        switch (level)
        {
        case 1:  return std::string("Грызл Кровожадный");
        case 2:  return std::string("Азгор");
        default: return std::string("Моргот");
        }
    }();

    auto levelPtr = std::make_shared<Level>(GetLevelName(level), level);
    levelPtr->SetStartRoom(0);
    levelPtr->SetBossRoom(bossRoom);
    levelPtr->SetBossName(bossName);

    for (int i = 0; i < roomCount; ++i)
    {
        const RoomType type = types[static_cast<std::size_t>(i)];
        std::string name;
        std::string description;

        switch (type)
        {
        case RoomType::Entrance:
            name = "Вход";
            description = "Начало уровня. Отсюда расходятся коридоры в неизвестность.";
            break;
        case RoomType::Combat:
            name = nameCursor < shuffledNames.size()
                       ? std::string(shuffledNames[nameCursor++])
                       : "Комната " + std::to_string(i + 1);
            description = level == 1
                              ? "Сырой каменный зал. Эхо шагов теряется во тьме, а из тени уже слышится рычание."
                              : (level == 2
                                     ? "Древние стены покрыты трещинами и светящимися рунами. Здесь явно кто-то есть."
                                     : "Мрачный зал цитадели. Воздух тяжёлый от пепла и чужой злобы.");
            break;
        case RoomType::Shrine:
            name = level == 1 ? "Источник у развилки" : (level == 2 ? "Алтарь очищения" : "Чаша света");
            description = "В центре комнаты мерцает источник целительной силы. Он поможет лишь однажды.";
            break;
        case RoomType::Treasure:
            name = locked[static_cast<std::size_t>(i)] ? "Запертая сокровищница" : "Забытая сокровищница";
            description = locked[static_cast<std::size_t>(i)]
                              ? "Дверь в комнату заперта на массивный замок. Понадобится ключ."
                              : "Здесь свалены в кучу сундуки и старые вещи искателей приключений.";
            break;
        case RoomType::Shop:
            name = level == 1 ? "Лавка скупщика" : (level == 2 ? "Лавка руин" : "Лавка теней");
            description = level == 1
                              ? "Под сводами приютилась лавка предприимчивого скупщика. За звонкую монету здесь можно разжиться припасами и снаряжением."
                              : (level == 2
                                     ? "Среди проклятых развалин держит лавку торговец-отшельник. Он не задаёт вопросов, но и не торгуется."
                                     : "В тени цитадели притаилась лавка контрабандистов. Здесь продают всё, что нужно для последнего рывка к трону.");
            break;
        case RoomType::Boss:
            name = level == 1 ? "Логово вождя" : (level == 2 ? "Сердце руин" : "Тронный зал");
            description = "Огромный зал. Из темноты навстречу выходит " + bossName + ".";
            break;
        }

        auto room = std::make_shared<Room>(std::move(name), std::move(description), type);
        room->SetLocked(locked[static_cast<std::size_t>(i)]);
        levelPtr->AddRoom(std::move(room));
    }

    for (const auto& [a, b] : edges)
    {
        levelPtr->LinkRooms(a, b);
    }

    for (int i = 0; i < roomCount; ++i)
    {
        Room& room = levelPtr->GetRoom(i);
        switch (room.GetType())
        {
        case RoomType::Entrance:
            room.MarkVisited();
            room.SetCleared(true);
            break;
        case RoomType::Combat:
        {
            const int enemyCount = RandomInt(cfg.minEnemies, cfg.maxEnemies);
            PopulateCombatRoom(room, level, enemyCount);
            break;
        }
        case RoomType::Treasure:
            PopulateTreasureRoom(room, level, locked[static_cast<std::size_t>(i)]);
            break;
        case RoomType::Shrine:
            break;
        case RoomType::Shop:
            PopulateShopRoom(room, level);
            break;
        case RoomType::Boss:
            room.AddEnemy(CreateBoss(level));
            break;
        }
    }

    return levelPtr;
}
