#include "game.hpp"

#include "boss.hpp"
#include "console_style.hpp"
#include "orc.hpp"
#include "skeleton.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <charconv>
#include <chrono>
#include <iostream>
#include <random>
#include <sstream>
#include <string_view>
#include <utility>

namespace
{
    struct InputClosed {};

    constexpr int kLineWidth = 64;

    void PrintLine(char symbol = '=', const char* color = nullptr)
    {
        if (color != nullptr)
        {
            std::cout << color;
        }
        std::cout << std::string(kLineWidth, symbol);
        if (color != nullptr)
        {
            std::cout << console::Reset();
        }
        std::cout << "\n";
    }

    const char* HealthColor(int current, int maximum)
    {
        if (maximum <= 0)
        {
            return console::Gray();
        }
        const int percent = current * 100 / maximum;
        if (percent <= 25)
        {
            return console::Red();
        }
        if (percent <= 50)
        {
            return console::Yellow();
        }
        return console::Green();
    }

    std::string HealthBar(int current, int maximum, int width = 14)
    {
        const int safeMax = std::max(1, maximum);
        const int filled = std::clamp(current * width / safeMax, 0, width);
        const std::string hashes(static_cast<std::size_t>(filled), '#');
        const std::string dashes(static_cast<std::size_t>(width - filled), '-');
        return "[" + console::Paint(hashes, HealthColor(current, maximum), true)
               + console::Paint(dashes, console::Gray()) + "]";
    }

    const char* ItemKindColor(ItemKind kind)
    {
        switch (kind)
        {
        case ItemKind::Weapon:     return console::Yellow();
        case ItemKind::Artifact:   return console::Cyan();
        case ItemKind::Consumable: return console::Green();
        }
        return console::White();
    }

    const char* RoomStatusColor(std::string_view status)
    {
        if (status == "заперта" || status == "враги внутри")
        {
            return console::Red();
        }
        if (status == "не исследована" || status == "товары раскуплены")
        {
            return console::Gray();
        }
        if (status == "зачищена" || status == "источник иссяк" || status == "опустошена")
        {
            return console::Green();
        }
        if (status == "торговец ждёт")
        {
            return console::Yellow();
        }
        return console::Cyan();
    }

    const char* RoomTypeColor(RoomType type)
    {
        switch (type)
        {
        case RoomType::Entrance: return console::Cyan();
        case RoomType::Combat:   return console::Red();
        case RoomType::Treasure: return console::Yellow();
        case RoomType::Shrine:   return console::Green();
        case RoomType::Shop:     return console::Blue();
        case RoomType::Boss:     return console::Magenta();
        }
        return console::White();
    }

    void PrintMenuItem(const std::string& key, std::string_view text, const char* color = nullptr)
    {
        std::cout << "  " << console::Paint(key, console::Yellow(), true) << ". ";
        if (color != nullptr)
        {
            std::cout << color;
        }
        std::cout << text;
        if (color != nullptr)
        {
            std::cout << console::Reset();
        }
        std::cout << "\n";
    }

    std::string Trim(std::string_view text)
    {
        std::size_t begin = 0;
        std::size_t end = text.size();
        while (begin < end && std::isspace(static_cast<unsigned char>(text[begin])) != 0)
        {
            ++begin;
        }
        while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0)
        {
            --end;
        }
        return std::string(text.substr(begin, end - begin));
    }

    std::string PromptLine(const std::string& prompt)
    {
        if (!prompt.empty())
        {
            std::cout << console::Bold() << console::Cyan() << prompt << console::Reset();
        }
        std::cout << std::flush;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            throw InputClosed{};
        }

        if (line.size() >= 3
            && static_cast<unsigned char>(line[0]) == 0xEF
            && static_cast<unsigned char>(line[1]) == 0xBB
            && static_cast<unsigned char>(line[2]) == 0xBF)
        {
            line.erase(0, 3);
        }
        return Trim(line);
    }

    int PromptInt(const std::string& prompt, int minValue, int maxValue)
    {
        while (true)
        {
            const std::string line = PromptLine(prompt);
            if (!line.empty())
            {
                int value = 0;
                const auto [ptr, ec] = std::from_chars(line.data(), line.data() + line.size(), value);
                if (ec == std::errc{} && ptr == line.data() + line.size()
                    && value >= minValue && value <= maxValue)
                {
                    return value;
                }
            }
            std::cout << console::Red() << "  Некорректный ввод. Введите число от " << minValue
                      << " до " << maxValue << "." << console::Reset() << "\n";
        }
    }

    bool PromptConfirm(const std::string& question)
    {
        std::cout << console::Bold() << console::Yellow() << question << console::Reset()
                  << console::Gray() << " (1 — да, 0 — нет): " << console::Reset() << std::flush;
        return PromptInt("", 0, 1) == 1;
    }

    std::string GoldToString(const Gold& gold)
    {
        std::ostringstream out;
        out << gold;
        return out.str();
    }

    std::string FormatEnemyLine(const BaseEnemy& enemy)
    {
        std::string line = std::string(enemy.GetName())
                           + " — HP " + std::to_string(enemy.GetHealth()) + "/" + std::to_string(enemy.GetMaxHealth())
                           + ", атака " + std::to_string(enemy.CalculateAttackDamage())
                           + ", стратегия: " + enemy.GetStrategyName();

        if (const auto* boss = dynamic_cast<const Boss*>(&enemy))
        {
            line += ", титул: «" + std::string(boss->GetTitle()) + "»";
            if (boss->IsEnraged())
            {
                line += " [ЯРОСТЬ]";
            }
        }
        else if (const auto* skeleton = dynamic_cast<const Skeleton*>(&enemy))
        {
            line += ", броня: " + std::to_string(skeleton->GetArmor());
        }
        else if (const auto* orc = dynamic_cast<const Orc*>(&enemy))
        {
            line += ", ярость: +" + std::to_string(orc->GetFuryBonus());
        }
        return line;
    }

    std::string RoomStatusLabel(const Room& room)
    {
        if (room.IsLocked())
        {
            return "заперта";
        }
        if (!room.IsVisited())
        {
            return "не исследована";
        }
        switch (room.GetType())
        {
        case RoomType::Entrance:
            return "исследована";
        case RoomType::Combat:
        case RoomType::Boss:
            return room.HasLivingEnemies() ? "враги внутри" : "зачищена";
        case RoomType::Treasure:
            return (room.GetItems().empty() && !room.HasGold()) ? "опустошена" : "исследована";
        case RoomType::Shrine:
            return room.IsCleared() ? "источник иссяк" : "исследована";
        case RoomType::Shop:
            return room.GetShopOffers().empty() ? "товары раскуплены" : "торговец ждёт";
        }
        return "исследована";
    }
}

std::uint32_t Game::ResolveSeed(std::uint32_t seed)
{
    if (seed != 0)
    {
        return seed;
    }
    std::random_device rd;
    const auto timePart = static_cast<std::uint32_t>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    const std::uint32_t mixed = rd() ^ timePart;
    return (mixed & 0x7fffffffU) | 1U;
}

Game::Game(std::uint32_t seed)
    : m_baseSeed{ seed }
    , m_seed{ ResolveSeed(seed) }
    , m_rng{ m_seed }
    , m_itemFactory{ m_rng }
    , m_generator{ m_rng, m_itemFactory }
{}

void Game::Run()
{
    try
    {
        RunMainMenu();
    }
    catch (const InputClosed&)
    {
        std::cout << console::Gray() << "\nВвод завершён. Выход из игры." << console::Reset() << "\n";
    }
}

void Game::RunMainMenu()
{
    while (true)
    {
        std::cout << "\n";
        PrintLine('=', console::Border());
        std::cout << console::Bold() << console::Cyan()
                  << "              ROGUE-LIKE: ПОДЗЕМЕЛЬЕ АЗГОРА\n"
                  << console::Reset();
        PrintLine('=', console::Border());
        PrintMenuItem("1", "Новая игра", console::White());
        PrintMenuItem("2", "Правила и управление", console::White());
        PrintMenuItem("0", "Выход", console::Gray());

        const int choice = PromptInt("Ваш выбор: ", 0, 2);
        switch (choice)
        {
        case 1:
            if (ChooseHero())
            {
                PlayRun();
            }
            break;
        case 2:
            ShowRules();
            break;
        case 0:
            std::cout << console::Green() << "До свидания! Удачи в следующих подземельях."
                      << console::Reset() << "\n";
            return;
        }
    }
}

void Game::ShowRules() const
{
    std::cout << "\n";
    PrintLine('-', console::Border());
    std::cout << console::Bold() << console::Cyan() << "ПРАВИЛА И УПРАВЛЕНИЕ\n" << console::Reset();
    PrintLine('-', console::Border());
    std::cout << console::White()
              << "Цель: пройти три уровня подземелья и победить финального босса Моргота.\n"
              << "Каждый уровень состоит из случайно соединённых комнат:\n"
              << console::Reset()
              << "  " << console::Cyan() << "[Вход]" << console::Reset()
              << "         — старт уровня;\n"
              << "  " << console::Red() << "[Бой]" << console::Reset()
              << "          — противники, за победу дают золото и иногда предметы;\n"
              << "  " << console::Yellow() << "[Сокровищница]" << console::Reset()
              << " — предметы и золото (бывает заперта, нужен ключ);\n"
              << "  " << console::Green() << "[Источник]" << console::Reset()
              << "     — один раз восстанавливает 60% здоровья;\n"
              << "  " << console::Blue() << "[Магазин]" << console::Reset()
              << "      — товары за золото: зелья, свитки, ключи, оружие и артефакты;\n"
              << "  " << console::Magenta() << "[Логово босса]" << console::Reset()
              << " — после победы над боссом открывается портал дальше.\n"
              << "Золото падает с врагов и лежит в сокровищницах — тратьте его в магазине.\n\n"
              << console::Bold() << console::Yellow() << "Характеристики героя:\n" << console::Reset()
              << "  Здоровье      — при 0 герой погибает, прохождение окончено;\n"
              << "  Урон          — урон одного удара (с учётом оружия и артефактов);\n"
              << "  Скорость атаки — сколько ударов герой делает за один раунд боя;\n"
              << "  Скорость бега — повышает шанс уклонения и успешного побега из боя.\n\n"
              << console::Bold() << console::Yellow() << "Предметы:\n" << console::Reset()
              << "  " << console::Yellow() << "Оружие" << console::Reset()
              << "        — экипируется (активно только одно), меняет урон;\n"
              << "  " << console::Cyan() << "Артефакты" << console::Reset()
              << "     — активируются и навсегда меняют характеристики;\n"
              << "                  одинаковые артефакты за прохождение не повторяются;\n"
              << "  " << console::Green() << "Расходники" << console::Reset()
              << "    — зелье лечения (50% HP), свиток щита (+35 щита),\n"
              << "                  ключ от сокровищницы (тратится при входе в запертую комнату).\n"
              << "  Инвентарь вмещает 6 предметов; лишнее можно выбросить в меню инвентаря.\n"
              << "  Щит поглощает урон до здоровья и сохраняется между боями.\n\n"
              << console::Bold() << console::Yellow() << "Управление:" << console::Reset()
              << " вводите номер пункта меню и нажимайте Enter.\n"
              << "Бой: 1 — атака, 2 — предмет/снаряжение, 3 — побег, 4 — справка, 0 — сдаться.\n"
              << "В меню комнаты: 6 — подобрать все предметы, 7 — вернуться к входу уровня.\n"
              << console::Green() << "После победы над боссом не забудьте войти в портал (пункт 8 в меню комнаты).\n"
              << console::Reset();
    PrintLine('-', console::Border());
}

bool Game::ChooseHero()
{
    std::cout << "\n";
    PrintLine('=', console::Border());
    std::cout << console::Bold() << console::Cyan() << "ВЫБОР ПЕРСОНАЖА\n" << console::Reset();
    PrintLine('=', console::Border());
    std::cout << console::White() << "У каждого героя свои характеристики и стартовое снаряжение.\n\n"
              << console::Reset();

    std::array<std::unique_ptr<Hero>, 3> candidates{
        Hero::CreateWarrior(),
        Hero::CreateRogue(),
        Hero::CreateMage()
    };

    for (std::size_t i = 0; i < candidates.size(); ++i)
    {
        const Hero& hero = *candidates[i];
        std::cout << "  [" << console::Bold() << console::Yellow() << (i + 1) << console::Reset()
                  << "] " << console::Bold() << console::White() << hero.GetName() << console::Reset() << "\n";
        std::cout << console::Gray() << "      " << hero.GetDescription() << "\n" << console::Reset();
        std::cout << console::Gray() << "      Здоровье: " << console::Green() << hero.GetMaxHealth()
                  << console::Gray() << " | Урон: " << console::Red() << hero.GetDamage()
                  << console::Gray() << " | Скорость бега: " << console::Cyan() << hero.GetMoveSpeed()
                  << console::Gray() << " | Скорость атаки: " << console::Yellow() << hero.GetAttackSpeed()
                  << console::Reset() << "\n";
        std::cout << console::Gray() << "      Уклонение: " << console::Cyan() << hero.GetDodgeChance() << "%"
                  << console::Gray() << " | Шанс побега: " << console::Cyan() << hero.GetFleeChance() << "%"
                  << console::Reset() << "\n";
        std::cout << console::Gray() << "      Снаряжение: " << console::Reset();
        const auto& items = hero.GetInventory().Items();
        for (std::size_t j = 0; j < items.size(); ++j)
        {
            if (j > 0)
            {
                std::cout << console::Gray() << ", " << console::Reset();
            }
            std::cout << ItemKindColor(items[j]->GetKind()) << items[j]->GetName() << console::Reset();
            if (items[j]->GetKind() == ItemKind::Weapon)
            {
                const StatBonus bonus = items[j]->GetBonus();
                std::cout << console::Yellow() << " (+" << bonus.damage << " к урону)" << console::Reset();
            }
        }
        std::cout << "\n\n";
    }

    const int choice = PromptInt("Выберите персонажа (0 — назад в меню): ", 0, 3);
    if (choice == 0)
    {
        return false;
    }

    m_hero = std::move(candidates[static_cast<std::size_t>(choice - 1)]);
    m_itemFactory.Reset();
    m_kills = 0;
    m_rounds = 0;

    if (m_baseSeed != 0)
    {
        m_seed = m_baseSeed + m_runIndex;
    }
    else
    {
        m_seed = ResolveSeed(0);
    }
    ++m_runIndex;
    m_rng.seed(m_seed);
    return true;
}

void Game::PlayRun()
{
    if (!m_hero)
    {
        return;
    }

    std::cout << "\n";
    PrintLine('*', console::Green());
    std::cout << console::Bold() << console::Green() << "НОВОЕ ПРОХОЖДЕНИЕ\n" << console::Reset();
    std::cout << console::Gray() << "Герой: " << console::Bold() << console::White() << m_hero->GetName()
              << console::Reset() << console::Gray() << " | Сид генерации: " << console::Cyan() << m_seed
              << console::Reset() << "\n";
    PrintLine('*', console::Green());

    m_levelNumber = 1;
    EnterLevel(m_levelNumber);

    while (true)
    {
        const RunOutcome outcome = ExploreCurrentLevel();
        if (outcome == RunOutcome::NextLevel)
        {
            ++m_levelNumber;
            EnterLevel(m_levelNumber);
            continue;
        }
        if (outcome == RunOutcome::Victory)
        {
            ShowVictory();
            break;
        }
        if (outcome == RunOutcome::Defeat)
        {
            ShowDefeat();
            break;
        }
        std::cout << console::Gray() << "\nВы покидаете прохождение и возвращаетесь в главное меню."
                  << console::Reset() << "\n";
        break;
    }

    m_level.reset();
    m_hero.reset();
}

void Game::EnterLevel(int levelNumber)
{
    m_levelNumber = levelNumber;
    m_level = m_generator.Generate(levelNumber);
    m_currentRoom = m_level->GetStartRoom();
    m_previousRoom = -1;

    Room& start = m_level->GetRoom(m_currentRoom);
    start.MarkVisited();
    start.SetCleared(true);

    std::cout << "\n";
    PrintLine('=', console::Border());
    std::cout << console::Bold() << console::Cyan() << "УРОВЕНЬ " << levelNumber << "/"
              << LevelGenerator::GetTotalLevels() << ": " << m_level->GetName() << "\n"
              << console::Reset();
    PrintLine('=', console::Border());
    std::cout << console::White() << LevelGenerator::GetLevelIntro(levelNumber) << "\n\n" << console::Reset();
    std::cout << console::Bold() << console::Yellow() << "Цель уровня: " << console::Reset()
              << console::Red() << "победить босса — " << m_level->GetBossName() << ".\n" << console::Reset();
    std::cout << console::Gray() << "Комнат на уровне: " << console::Cyan() << m_level->GetRoomCount()
              << console::Gray() << ". Портал на следующий уровень откроется после победы над боссом.\n"
              << console::Reset();
}

bool Game::IsPortalAvailable(const Room& room) const
{
    return room.GetType() == RoomType::Boss
           && room.IsCleared()
           && !room.HasLivingEnemies()
           && m_levelNumber < LevelGenerator::GetTotalLevels();
}

void Game::ShowHudLine() const
{
    std::cout << console::Cyan() << "Герой: " << console::Bold() << console::White() << m_hero->GetName()
              << console::Reset() << " " << HealthBar(m_hero->GetHealth(), m_hero->GetMaxHealth())
              << console::Gray() << " HP " << HealthColor(m_hero->GetHealth(), m_hero->GetMaxHealth())
              << m_hero->GetHealth() << console::Gray() << "/" << m_hero->GetMaxHealth()
              << console::Gray() << " | " << console::Cyan() << "Щит " << m_hero->GetShield()
              << console::Gray() << " | " << console::Yellow() << "Урон " << m_hero->GetDamage()
              << " (x" << m_hero->GetAttackSpeed() << ")"
              << console::Gray() << " | " << console::Cyan() << "Бег " << m_hero->GetMoveSpeed()
              << console::Gray() << " | " << console::Yellow() << "Золото " << GoldToString(m_hero->GetGold())
              << console::Gray() << " | " << console::White() << "Инвентарь " << m_hero->GetInventory().Size()
              << "/" << m_hero->GetInventory().GetCapacity()
              << console::Reset() << "\n";
}

void Game::PrintInventory() const
{
    const auto& inventory = m_hero->GetInventory();
    std::cout << console::Bold() << console::Cyan() << "Инвентарь (" << inventory.Size() << "/"
              << inventory.GetCapacity() << "):" << console::Reset() << "\n";
    if (inventory.IsEmpty())
    {
        std::cout << console::Gray() << "  (пусто)" << console::Reset() << "\n";
        return;
    }
    for (std::size_t i = 0; i < inventory.Items().size(); ++i)
    {
        const auto& item = inventory.Items()[i];
        std::cout << "  " << console::Bold() << console::Yellow() << "[" << (i + 1) << "]" << console::Reset()
                  << " " << console::Paint(item->Describe(), ItemKindColor(item->GetKind()), item->IsInUse()) << "\n";
    }
}

void Game::ShowExits(const Room& room) const
{
    const auto& neighbors = room.GetNeighbors();
    if (neighbors.empty())
    {
        std::cout << console::Gray() << "Выходов нет." << console::Reset() << "\n";
        return;
    }
    std::cout << console::Bold() << console::Cyan() << "Выходы: " << console::Reset();
    for (std::size_t i = 0; i < neighbors.size(); ++i)
    {
        const int index = neighbors[i];
        const Room& next = m_level->GetRoom(index);
        if (i > 0)
        {
            std::cout << console::Gray() << " | " << console::Reset();
        }
        const std::string status = RoomStatusLabel(next);
        std::cout << console::Yellow() << "[" << (i + 1) << "]" << console::Reset()
                  << " Комната " << console::Bold() << console::White() << (index + 1) << console::Reset()
                  << " «" << console::Bold() << console::White() << next.GetName() << console::Reset()
                  << "» " << RoomTypeColor(next.GetType()) << "[" << RoomTypeName(next.GetType()) << "]"
                  << console::Reset() << " — " << RoomStatusColor(status) << status << console::Reset();
    }
    std::cout << "\n";
}

void Game::ShowRoomStatus(const Room& room) const
{
    std::cout << "\n";
    PrintLine('-', console::Border());
    std::cout << console::Bold() << console::Cyan() << "Комната " << (m_currentRoom + 1) << "/"
              << m_level->GetRoomCount() << ": " << room.GetName() << console::Reset()
              << " " << RoomTypeColor(room.GetType()) << "[" << RoomTypeName(room.GetType()) << "]"
              << console::Reset() << "\n";
    std::cout << console::Gray() << "Осмотр: " << console::White() << room.GetDescription()
              << console::Reset() << "\n";

    if (room.GetType() == RoomType::Boss)
    {
        if (room.HasLivingEnemies())
        {
            std::cout << console::Bold() << console::Red() << "Здесь ждёт босс: " << m_level->GetBossName()
                      << "." << console::Reset() << "\n";
        }
        else if (IsPortalAvailable(room))
        {
            std::cout << console::Bold() << console::Green()
                      << "Босс повержен. В центре комнаты мерцает портал на следующий уровень."
                      << console::Reset() << "\n";
        }
    }

    const auto& items = room.GetItems();
    if (!items.empty())
    {
        std::cout << console::Bold() << console::Yellow() << "Предметы в комнате: " << console::Reset();
        for (std::size_t i = 0; i < items.size(); ++i)
        {
            if (i > 0)
            {
                std::cout << console::Gray() << "; " << console::Reset();
            }
            std::cout << console::Yellow() << "[" << (i + 1) << "]" << console::Reset() << " "
                      << ItemKindColor(items[i]->GetKind()) << items[i]->GetName() << console::Reset();
        }
        std::cout << "\n";
    }

    if (room.GetType() == RoomType::Shop)
    {
        const auto& offers = room.GetShopOffers();
        if (offers.empty())
        {
            std::cout << console::Gray() << "Полки магазина пусты — все товары раскуплены." << console::Reset()
                      << "\n";
        }
        else
        {
            std::cout << console::Bold() << console::Yellow() << "Товары в магазине: " << console::Reset();
            for (std::size_t i = 0; i < offers.size(); ++i)
            {
                if (i > 0)
                {
                    std::cout << console::Gray() << "; " << console::Reset();
                }
                std::cout << console::Yellow() << "[" << (i + 1) << "]" << console::Reset() << " "
                          << ItemKindColor(offers[i].item->GetKind()) << offers[i].item->GetName()
                          << console::Reset() << console::Gray() << " (" << console::Yellow()
                          << GoldToString(offers[i].price) << console::Gray() << ")" << console::Reset();
            }
            std::cout << "\n";
        }
    }

    std::cout << console::Gray() << "Уровень " << m_levelNumber << "/" << LevelGenerator::GetTotalLevels()
              << " «" << console::Cyan() << m_level->GetName() << console::Gray() << "» | Цель: победить "
              << console::Red() << m_level->GetBossName() << console::Gray() << "." << console::Reset() << "\n";
    ShowExits(room);
    ShowHudLine();
}

void Game::ShowRoomDetails(const Room& room) const
{
    std::cout << "\n";
    PrintLine('-', console::Border());
    std::cout << console::Bold() << console::Cyan() << "Комната " << (m_currentRoom + 1) << "/"
              << m_level->GetRoomCount() << ": " << room.GetName() << console::Reset()
              << " " << RoomTypeColor(room.GetType()) << "[" << RoomTypeName(room.GetType()) << "]"
              << console::Reset() << "\n";
    std::cout << console::White() << room.GetDescription() << console::Reset() << "\n";

    if (room.GetType() == RoomType::Shrine)
    {
        std::cout << (room.IsCleared() ? console::Green() : console::Cyan())
                  << (room.IsCleared() ? "Источник уже иссяк." : "Источник ещё полон сил.")
                  << console::Reset() << "\n";
    }
    if (room.GetType() == RoomType::Boss)
    {
        std::cout << console::Bold() << console::Magenta() << "Босс: " << m_level->GetBossName()
                  << (room.HasLivingEnemies() ? " (ещё жив)" : " (повержен)") << "."
                  << console::Reset() << "\n";
    }

    const auto& enemies = room.GetEnemies();
    if (!enemies.empty())
    {
        std::cout << console::Bold() << console::Red() << "Противники:\n" << console::Reset();
        for (const auto& enemy : enemies)
        {
            const bool alive = enemy->IsAlive();
            const bool boss = dynamic_cast<const Boss*>(enemy.get()) != nullptr;
            std::cout << "  - " << console::Paint(FormatEnemyLine(*enemy),
                                                   boss ? console::Magenta() : console::Red(),
                                                   boss || !alive)
                      << (alive ? "" : " [повержен]") << "\n";
        }
    }

    const auto& items = room.GetItems();
    if (!items.empty())
    {
        std::cout << console::Bold() << console::Yellow() << "Предметы в комнате:\n" << console::Reset();
        for (std::size_t i = 0; i < items.size(); ++i)
        {
            std::cout << "  " << console::Yellow() << "[" << (i + 1) << "]" << console::Reset() << " "
                      << ItemKindColor(items[i]->GetKind()) << items[i]->Describe() << console::Reset() << "\n";
        }
    }
    else if (room.GetType() == RoomType::Treasure || room.GetType() == RoomType::Combat)
    {
        std::cout << console::Gray() << "Предметов в комнате нет." << console::Reset() << "\n";
    }

    if (room.GetType() == RoomType::Shop)
    {
        const auto& offers = room.GetShopOffers();
        if (offers.empty())
        {
            std::cout << console::Gray() << "Полки магазина пусты — все товары раскуплены." << console::Reset()
                      << "\n";
        }
        else
        {
            std::cout << console::Bold() << console::Yellow() << "Товары в магазине:\n" << console::Reset();
            for (std::size_t i = 0; i < offers.size(); ++i)
            {
                std::cout << "  " << console::Yellow() << "[" << (i + 1) << "]" << console::Reset() << " "
                          << ItemKindColor(offers[i].item->GetKind()) << offers[i].item->Describe()
                          << console::Reset() << " — " << console::Bold() << console::Yellow()
                          << GoldToString(offers[i].price) << console::Reset() << "\n";
            }
        }
    }

    ShowExits(room);
}

void Game::ShowCharacterSheet() const
{
    std::cout << "\n";
    PrintLine('-', console::Border());
    std::cout << console::Bold() << console::Cyan() << "ПЕРСОНАЖ: " << m_hero->GetName()
              << " (" << Hero::ClassTitle(m_hero->GetClass()) << ")" << console::Reset() << "\n";
    std::cout << console::Gray() << m_hero->GetDescription() << console::Reset() << "\n";
    std::cout << console::Bold() << console::Green() << "  Здоровье: " << m_hero->GetHealth() << "/"
              << m_hero->GetMaxHealth() << console::Reset() << " " << HealthBar(m_hero->GetHealth(), m_hero->GetMaxHealth())
              << console::Cyan() << " | Щит: " << m_hero->GetShield() << console::Reset() << "\n";
    std::cout << console::Yellow() << "  Урон: " << m_hero->GetDamage()
              << console::Gray() << " | Ударов за раунд: " << console::Yellow() << m_hero->GetAttackSpeed()
              << console::Gray() << " | Вампиризм: " << console::Magenta() << m_hero->GetLifestealPercent()
              << "%" << console::Reset() << "\n";
    std::cout << console::Cyan() << "  Скорость бега: " << m_hero->GetMoveSpeed()
              << console::Gray() << " (уклонение " << console::Cyan() << m_hero->GetDodgeChance() << "%"
              << console::Gray() << ", побег " << console::Cyan() << m_hero->GetFleeChance() << "%"
              << console::Gray() << ")" << console::Reset() << "\n";
    std::cout << console::Gray() << "  Золото: " << console::Yellow() << GoldToString(m_hero->GetGold())
              << console::Reset() << "\n";
    std::cout << console::Gray() << "  Пределы характеристик: HP до " << Hero::kMaxHealthCap
              << ", урон до " << Hero::kDamageCap
              << ", бег до " << Hero::kMoveSpeedCap
              << ", скорость атаки до " << Hero::kAttackSpeedCap << console::Reset() << "\n";
    PrintInventory();

    std::cout << console::Bold() << console::Cyan() << "Активные предметы: " << console::Reset();
    bool anyActive = false;
    for (const auto& item : m_hero->GetInventory().Items())
    {
        if (item && item->IsInUse())
        {
            if (anyActive)
            {
                std::cout << console::Gray() << ", " << console::Reset();
            }
            std::cout << ItemKindColor(item->GetKind()) << item->GetName() << console::Reset();
            anyActive = true;
        }
    }
    if (!anyActive)
    {
        std::cout << console::Gray() << "нет" << console::Reset();
    }
    std::cout << "\n";
    PrintLine('-', console::Border());
}

void Game::ShowEnemies(const std::vector<std::shared_ptr<BaseEnemy>>& enemies) const
{
    std::cout << console::Bold() << console::Red() << "Противники:\n" << console::Reset();
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        const bool boss = dynamic_cast<const Boss*>(enemies[i].get()) != nullptr;
        const bool enraged = boss && static_cast<const Boss*>(enemies[i].get())->IsEnraged();
        std::cout << "  " << console::Bold() << console::Yellow() << "[" << (i + 1) << "]" << console::Reset()
                  << " " << console::Paint(FormatEnemyLine(*enemies[i]),
                                            enraged ? console::Red() : (boss ? console::Magenta() : console::Red()),
                                            true) << "\n";
    }
}

int Game::ChooseTarget(const std::vector<std::shared_ptr<BaseEnemy>>& enemies)
{
    std::cout << console::Bold() << console::Yellow() << "Выберите цель:\n" << console::Reset();
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        std::cout << "  " << console::Yellow() << (i + 1) << "." << console::Reset() << " "
                  << console::White() << enemies[i]->GetName() << console::Reset()
                  << " " << HealthBar(enemies[i]->GetHealth(), enemies[i]->GetMaxHealth())
                  << console::Gray() << " (HP " << HealthColor(enemies[i]->GetHealth(), enemies[i]->GetMaxHealth())
                  << enemies[i]->GetHealth() << console::Gray() << "/" << enemies[i]->GetMaxHealth() << ")"
                  << console::Reset() << "\n";
    }
    return PromptInt("Цель (0 — отмена): ", 0, static_cast<int>(enemies.size()));
}

bool Game::UseInventoryItem(std::size_t index)
{
    const auto item = m_hero->GetItem(index);
    if (!item)
    {
        return false;
    }

    const char* const kindColor = ItemKindColor(item->GetKind());
    if (item->GetKind() == ItemKind::Weapon)
    {
        if (item->IsInUse())
        {
            std::cout << console::Gray() << "Это оружие уже экипировано." << console::Reset() << "\n";
            return false;
        }
        std::string oldWeaponName;
        for (const auto& owned : m_hero->GetInventory().Items())
        {
            if (owned && owned->GetKind() == ItemKind::Weapon && owned->IsInUse())
            {
                oldWeaponName = std::string(owned->GetName());
                break;
            }
        }
        if (m_hero->EquipWeapon(index))
        {
            if (!oldWeaponName.empty())
            {
                std::cout << console::Gray() << "Снято оружие: " << console::Yellow() << oldWeaponName
                          << console::Gray() << ". " << console::Reset();
            }
            std::cout << console::Green() << "Экипировано оружие: " << console::Bold() << kindColor
                      << item->GetName() << console::Reset() << console::Green() << ". Урон героя теперь "
                      << console::Bold() << console::Yellow() << m_hero->GetDamage() << console::Reset()
                      << console::Green() << "." << console::Reset() << "\n";
            return true;
        }
        return false;
    }

    if (item->GetKind() == ItemKind::Artifact)
    {
        if (item->IsInUse())
        {
            std::cout << console::Gray() << "Этот артефакт уже активирован." << console::Reset() << "\n";
            return false;
        }
        if (m_hero->ActivateArtifact(index))
        {
            std::cout << console::Bold() << console::Cyan() << "Артефакт активирован: " << console::Reset()
                      << kindColor << item->Describe() << console::Reset() << "\n";
            std::cout << console::Cyan() << "  Теперь: HP " << console::Green() << m_hero->GetHealth() << "/"
                      << m_hero->GetMaxHealth() << console::Cyan() << ", урон " << console::Yellow()
                      << m_hero->GetDamage() << console::Cyan() << ", скорость бега " << console::White()
                      << m_hero->GetMoveSpeed() << console::Cyan() << ", скорость атаки " << console::White()
                      << m_hero->GetAttackSpeed() << console::Cyan() << ", вампиризм " << console::Magenta()
                      << m_hero->GetLifestealPercent() << "%" << console::Reset() << ".\n";
            if (m_hero->GetShieldAtCombatStart() > 0)
            {
                std::cout << console::Cyan() << "  В начале каждого боя герой будет получать "
                          << console::Bold() << m_hero->GetShieldAtCombatStart() << " щита."
                          << console::Reset() << "\n";
            }
            return true;
        }
        return false;
    }

    const auto consumable = std::static_pointer_cast<Consumable>(item);
    switch (consumable->GetEffect())
    {
    case ConsumableEffect::Heal:
    {
        if (m_hero->GetHealth() >= m_hero->GetMaxHealth())
        {
            std::cout << console::Gray() << "Здоровье уже максимальное — зелье не потрачено."
                      << console::Reset() << "\n";
            return false;
        }
        const int power = consumable->GetPower();
        const int healed = m_hero->HealByPercent(power);
        const std::string itemName(consumable->GetName());
        m_hero->RemoveConsumedItem(index);
        std::cout << console::Green() << "Вы используете «" << console::Bold() << console::Green() << itemName
                  << console::Reset() << console::Green() << "» и восстанавливаете " << console::Bold()
                  << healed << " HP" << console::Reset() << console::Green() << ". HP: " << m_hero->GetHealth()
                  << "/" << m_hero->GetMaxHealth() << "." << console::Reset() << "\n";
        return true;
    }
    case ConsumableEffect::Shield:
    {
        const int power = consumable->GetPower();
        const std::string itemName(consumable->GetName());
        m_hero->AddShield(power);
        m_hero->RemoveConsumedItem(index);
        std::cout << console::Cyan() << "Вы читаете «" << console::Bold() << console::Cyan() << itemName
                  << console::Reset() << console::Cyan() << "»: щит увеличен на " << console::Bold() << power
                  << console::Reset() << console::Cyan() << ". Текущий щит: " << console::Bold()
                  << m_hero->GetShield() << console::Reset() << console::Cyan() << "." << console::Reset() << "\n";
        return true;
    }
    case ConsumableEffect::Key:
        std::cout << console::Gray() << "Ключ используется автоматически при входе в запертую сокровищницу."
                  << console::Reset() << "\n";
        return false;
    }
    return false;
}

void Game::DropItemFromInventory(std::size_t index)
{
    const auto item = m_hero->GetItem(index);
    if (!item)
    {
        return;
    }
    const std::string itemName(item->GetName());
    const bool wasActive = item->IsInUse();
    if (m_hero->DiscardItem(index))
    {
        std::cout << console::Gray() << "Предмет «" << console::Bold() << console::White() << itemName
                  << console::Reset() << console::Gray() << "» выброшен навсегда." << console::Reset() << "\n";
        if (wasActive)
        {
            std::cout << console::Cyan() << "Активные эффекты пересчитаны: HP " << console::Green()
                      << m_hero->GetHealth() << "/" << m_hero->GetMaxHealth()
                      << console::Cyan() << ", урон " << console::Yellow() << m_hero->GetDamage()
                      << console::Cyan() << ", скорость бега " << console::White() << m_hero->GetMoveSpeed()
                      << console::Cyan() << ", скорость атаки " << console::White() << m_hero->GetAttackSpeed()
                      << console::Reset() << ".\n";
        }
    }
}

void Game::InventoryMenu()
{
    while (true)
    {
        std::cout << "\n";
        PrintLine('-', console::Border());
        std::cout << console::Bold() << console::Cyan() << "ИНВЕНТАРЬ И СНАРЯЖЕНИЕ\n" << console::Reset();
        PrintInventory();
        const int size = static_cast<int>(m_hero->GetInventory().Size());
        if (size == 0)
        {
            return;
        }

        const int choice = PromptInt("Выберите предмет для действия (0 — назад): ", 0, size);
        if (choice == 0)
        {
            return;
        }
        const std::size_t index = static_cast<std::size_t>(choice - 1);
        const auto item = m_hero->GetItem(index);
        if (!item)
        {
            continue;
        }

        std::cout << "\n" << ItemKindColor(item->GetKind()) << item->Describe() << console::Reset() << "\n";
        PrintMenuItem("1", item->GetActionName(), console::Green());
        if (item->IsInUse())
        {
            std::cout << console::Gray() << "     (уже используется)" << console::Reset() << "\n";
        }
        PrintMenuItem("2", "Выбросить предмет", console::Red());
        PrintMenuItem("0", "Назад", console::Gray());

        const int action = PromptInt("Действие: ", 0, 2);
        if (action == 0)
        {
            continue;
        }
        if (action == 1)
        {
            UseInventoryItem(index);
        }
        else
        {
            const std::string itemName(item->GetName());
            if (PromptConfirm("Выбросить «" + itemName + "» навсегда?"))
            {
                DropItemFromInventory(index);
            }
        }
    }
}

void Game::PickUpMenu()
{
    Room& room = m_level->GetRoom(m_currentRoom);
    const auto& items = room.GetItems();
    if (items.empty())
    {
        std::cout << console::Gray() << "\nВ комнате нет предметов для подбора." << console::Reset() << "\n";
        return;
    }

    std::cout << "\n" << console::Bold() << console::Yellow() << "Предметы в комнате:\n" << console::Reset();
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        std::cout << "  " << console::Yellow() << "[" << (i + 1) << "]" << console::Reset() << " "
                  << ItemKindColor(items[i]->GetKind()) << items[i]->Describe() << console::Reset() << "\n";
    }
    const int choice = PromptInt("Что подобрать? (0 — отмена): ", 0, static_cast<int>(items.size()));
    if (choice == 0)
    {
        return;
    }
    const std::size_t index = static_cast<std::size_t>(choice - 1);
    const auto item = room.GetItem(index);
    if (!item)
    {
        return;
    }

    if (m_hero->GetInventory().IsFull())
    {
        std::cout << console::Red() << "Инвентарь заполнен (" << m_hero->GetInventory().Size() << "/"
                  << m_hero->GetInventory().GetCapacity()
                  << "). Подобрать предмет нельзя — освободите место в инвентаре." << console::Reset() << "\n";
        return;
    }

    if (m_hero->PickUp(item))
    {
        room.RemoveItemAt(index);
        std::cout << console::Green() << "Подобран предмет: " << console::Reset()
                  << ItemKindColor(item->GetKind()) << item->Describe() << console::Reset() << "\n";
        if (item->GetKind() == ItemKind::Artifact)
        {
            std::cout << console::Cyan()
                      << "  Артефакт лежит в инвентаре — активируйте его в меню «Инвентарь и снаряжение»."
                      << console::Reset() << "\n";
        }
        else if (item->GetKind() == ItemKind::Weapon)
        {
            std::cout << console::Cyan() << "  Оружие можно экипировать в меню «Инвентарь и снаряжение»."
                      << console::Reset() << "\n";
        }
        else
        {
            std::cout << console::Cyan()
                      << "  Расходник можно использовать в меню «Инвентарь и снаряжение» или прямо в бою."
                      << console::Reset() << "\n";
        }
    }
}

int Game::PickUpAllItems()
{
    Room& room = m_level->GetRoom(m_currentRoom);
    if (room.GetItems().empty())
    {
        std::cout << console::Gray() << "В комнате нет предметов для подбора." << console::Reset() << "\n";
        return 0;
    }

    int picked = 0;
    int artifacts = 0;
    int weapons = 0;
    int consumables = 0;
    while (!room.GetItems().empty() && !m_hero->GetInventory().IsFull())
    {
        const auto item = room.GetItem(0);
        if (!item || !m_hero->PickUp(item))
        {
            break;
        }
        room.RemoveItemAt(0);
        ++picked;
        switch (item->GetKind())
        {
        case ItemKind::Artifact:   ++artifacts; break;
        case ItemKind::Weapon:     ++weapons; break;
        case ItemKind::Consumable: ++consumables; break;
        }
        std::cout << console::Green() << "Подобран предмет: " << console::Reset()
                  << ItemKindColor(item->GetKind()) << item->Describe() << console::Reset() << "\n";
    }

    if (picked == 0)
    {
        std::cout << console::Red() << "Инвентарь заполнен (" << m_hero->GetInventory().Size() << "/"
                  << m_hero->GetInventory().GetCapacity()
                  << "). Подобрать предметы нельзя — освободите место в инвентаре." << console::Reset() << "\n";
        return 0;
    }

    std::cout << console::Bold() << console::Green() << "Подобрано предметов: " << picked << "."
              << console::Reset() << "\n";
    if (artifacts > 0)
    {
        std::cout << console::Cyan()
                  << "  Артефакты лежат в инвентаре — активируйте их в меню «Инвентарь и снаряжение»."
                  << console::Reset() << "\n";
    }
    if (weapons > 0)
    {
        std::cout << console::Cyan() << "  Оружие можно экипировать в меню «Инвентарь и снаряжение»."
                  << console::Reset() << "\n";
    }
    if (consumables > 0)
    {
        std::cout << console::Cyan()
                  << "  Расходники можно использовать в меню «Инвентарь и снаряжение» или прямо в бою."
                  << console::Reset() << "\n";
    }
    if (!room.GetItems().empty())
    {
        std::cout << console::Red() << "Инвентарь заполнен (" << m_hero->GetInventory().Size() << "/"
                  << m_hero->GetInventory().GetCapacity() << "). В комнате осталось предметов: "
                  << room.GetItems().size() << "." << console::Reset() << "\n";
    }
    return picked;
}

void Game::ShopMenu()
{
    while (true)
    {
        Room& room = m_level->GetRoom(m_currentRoom);
        std::cout << "\n";
        PrintLine('-', console::Border());
        std::cout << console::Bold() << console::Blue() << "МАГАЗИН" << console::Reset() << " — "
                  << console::White() << room.GetName() << console::Reset() << "\n";
        std::cout << console::Gray() << "Золото в кошельке: " << console::Bold() << console::Yellow()
                  << GoldToString(m_hero->GetGold()) << console::Reset() << "\n";

        const auto& offers = room.GetShopOffers();
        if (offers.empty())
        {
            std::cout << console::Gray() << "Все товары раскуплены. Торговец провожает вас взглядом."
                      << console::Reset() << "\n";
            return;
        }

        std::cout << console::Bold() << console::Yellow() << "Товары:\n" << console::Reset();
        for (std::size_t i = 0; i < offers.size(); ++i)
        {
            std::cout << "  " << console::Bold() << console::Yellow() << "[" << (i + 1) << "]" << console::Reset()
                      << " " << ItemKindColor(offers[i].item->GetKind()) << offers[i].item->Describe()
                      << console::Reset() << " — " << console::Bold() << console::Yellow()
                      << GoldToString(offers[i].price) << console::Reset() << "\n";
        }
        PrintMenuItem("0", "Уйти из магазина", console::Gray());

        const int choice = PromptInt("Что купить? (0 — уйти): ", 0, static_cast<int>(offers.size()));
        if (choice == 0)
        {
            std::cout << console::Gray() << "Вы покидаете прилавок." << console::Reset() << "\n";
            return;
        }
        const std::size_t index = static_cast<std::size_t>(choice - 1);
        const auto item = room.GetShopOfferItem(index);
        if (!item)
        {
            continue;
        }
        const Gold price = room.GetShopOffers()[index].price;
        if (m_hero->GetInventory().IsFull())
        {
            std::cout << console::Red() << "Инвентарь заполнен (" << m_hero->GetInventory().Size() << "/"
                      << m_hero->GetInventory().GetCapacity()
                      << "). Покупка невозможна — освободите место в инвентаре." << console::Reset() << "\n";
            continue;
        }
        if (!m_hero->CanAfford(price))
        {
            const Gold missing = price - m_hero->GetGold();
            std::cout << console::Red() << "Недостаточно золота: нужно " << GoldToString(price) << ", у вас "
                      << GoldToString(m_hero->GetGold()) << " (не хватает " << GoldToString(missing) << ")."
                      << console::Reset() << "\n";
            continue;
        }
        if (!m_hero->PickUp(item))
        {
            std::cout << console::Red() << "Покупка не удалась." << console::Reset() << "\n";
            continue;
        }
        m_hero->TrySpendGold(price);
        room.RemoveShopOfferAt(index);
        std::cout << console::Bold() << console::Green() << "Куплено: " << console::Reset()
                  << ItemKindColor(item->GetKind()) << item->Describe() << console::Reset() << console::Gray()
                  << " Цена: " << console::Bold() << console::Yellow() << GoldToString(price) << console::Reset()
                  << console::Gray() << "." << console::Reset() << "\n";
        std::cout << console::Gray() << "Осталось золота: " << console::Yellow()
                  << GoldToString(m_hero->GetGold()) << console::Reset() << "\n";
        if (item->GetKind() == ItemKind::Artifact)
        {
            std::cout << console::Cyan()
                      << "  Артефакт лежит в инвентаре — активируйте его в меню «Инвентарь и снаряжение»."
                      << console::Reset() << "\n";
        }
        else if (item->GetKind() == ItemKind::Weapon)
        {
            std::cout << console::Cyan() << "  Оружие можно экипировать в меню «Инвентарь и снаряжение»."
                      << console::Reset() << "\n";
        }
        else
        {
            std::cout << console::Cyan()
                      << "  Расходник можно использовать в меню «Инвентарь и снаряжение» или прямо в бою."
                      << console::Reset() << "\n";
        }
    }
}

void Game::MoveMenu()
{
    Room& room = m_level->GetRoom(m_currentRoom);
    const auto& neighbors = room.GetNeighbors();
    if (neighbors.empty())
    {
        std::cout << console::Gray() << "\nИз этой комнаты нет выходов." << console::Reset() << "\n";
        return;
    }

    std::cout << "\n" << console::Bold() << console::Yellow() << "Куда идти?" << console::Reset() << "\n";
    for (std::size_t i = 0; i < neighbors.size(); ++i)
    {
        const int index = neighbors[i];
        const Room& next = m_level->GetRoom(index);
        const std::string status = RoomStatusLabel(next);
        std::cout << "  " << console::Bold() << console::Yellow() << (i + 1) << "." << console::Reset()
                  << " Комната " << console::Bold() << console::White() << (index + 1) << console::Reset()
                  << " «" << console::Bold() << console::White() << next.GetName() << console::Reset()
                  << "» " << RoomTypeColor(next.GetType()) << "[" << RoomTypeName(next.GetType()) << "]"
                  << console::Reset() << " — " << RoomStatusColor(status) << status << console::Reset() << "\n";
    }

    const int choice = PromptInt("Выберите выход (0 — остаться): ", 0, static_cast<int>(neighbors.size()));
    if (choice == 0)
    {
        return;
    }
    MoveToRoom(neighbors[static_cast<std::size_t>(choice - 1)]);
}

bool Game::MoveToRoom(int roomIndex)
{
    if (!m_level->IsValidRoom(roomIndex))
    {
        return false;
    }
    Room& room = m_level->GetRoom(roomIndex);

    bool unlockedNow = false;
    if (room.IsLocked())
    {
        if (!m_hero->HasKey())
        {
            std::cout << console::Bold() << console::Red() << "\nДверь в комнату «" << room.GetName()
                      << "» заперта. Нужен ключ от сокровищницы." << console::Reset() << "\n";
            return false;
        }
        m_hero->ConsumeKey();
        room.SetLocked(false);
        room.SetName("Богатая сокровищница");
        room.SetDescription("За тяжёлой дверью скрыта богатая сокровищница: сундуки, оружие и древние реликвии.");
        unlockedNow = true;
        std::cout << console::Bold() << console::Yellow() << "\nВы отпираете дверь ключом. Ключ от сокровищницы потрачен."
                  << console::Reset() << "\n";
    }

    const int oldRoom = m_currentRoom;
    m_previousRoom = oldRoom;
    m_currentRoom = roomIndex;

    if (!room.IsVisited())
    {
        room.MarkVisited();
        std::cout << console::Bold() << console::Cyan() << "\nВы входите в комнату «" << room.GetName()
                  << "» " << console::Reset() << RoomTypeColor(room.GetType()) << "["
                  << RoomTypeName(room.GetType()) << "]" << console::Reset() << ".\n";
        if (unlockedNow)
        {
            std::cout << console::Yellow() << "За тяжёлой дверью оказывается богатая сокровищница."
                      << console::Reset() << "\n";
        }
        else
        {
            std::cout << console::White() << room.GetDescription() << console::Reset() << "\n";
        }

        if (room.GetType() == RoomType::Shrine)
        {
            const int healed = m_hero->HealByPercent(60);
            room.SetCleared(true);
            if (healed > 0)
            {
                std::cout << console::Bold() << console::Green() << "Целебный источник восстанавливает " << healed
                          << " HP" << console::Reset() << console::Green() << ". HP: " << m_hero->GetHealth()
                          << "/" << m_hero->GetMaxHealth() << "." << console::Reset() << "\n";
            }
            else
            {
                std::cout << console::Gray() << "Здоровье уже полное — источник иссякает впустую."
                          << console::Reset() << "\n";
            }
        }

        if (room.HasGold())
        {
            const Gold found = room.GetGold();
            m_hero->AddGold(found);
            room.ClearGold();
            std::cout << console::Bold() << console::Yellow() << "Вы находите " << found << console::Reset() << "\n";
        }
    }
    else
    {
        std::cout << console::Gray() << "\nВы возвращаетесь в комнату «" << console::White() << room.GetName()
                  << console::Gray() << "»." << console::Reset() << "\n";
    }

    if (room.HasLivingEnemies())
    {
        std::cout << console::Bold() << console::Red() << "В комнате враги (" << room.CountLivingEnemies()
                  << ")! Приготовьтесь к бою." << console::Reset() << "\n";
    }
    return true;
}

Game::RunOutcome Game::ExploreCurrentLevel()
{
    while (true)
    {
        Room& room = m_level->GetRoom(m_currentRoom);

        if (room.HasLivingEnemies())
        {
            const CombatResult result = RunCombat(room);
            if (result == CombatResult::Died)
            {
                return RunOutcome::Defeat;
            }
            if (result == CombatResult::FinalVictory)
            {
                return RunOutcome::Victory;
            }
            if (result == CombatResult::Quit)
            {
                return RunOutcome::Quit;
            }
            if (result == CombatResult::Won)
            {
                room.SetCleared(true);
            }

            continue;
        }

        ShowRoomStatus(room);
        const bool portal = IsPortalAvailable(room);
        const bool isShop = room.GetType() == RoomType::Shop;
        std::cout << console::Bold() << console::Yellow() << "Действия:" << console::Reset() << "\n";
        PrintMenuItem("1", "Перейти в соседнюю комнату", console::White());
        PrintMenuItem("2", "Осмотреть комнату", console::White());
        if (isShop)
        {
            PrintMenuItem("3", "Магазин (купить товар)", console::Yellow());
        }
        else
        {
            PrintMenuItem("3", "Подобрать предмет", console::White());
        }
        PrintMenuItem("4", "Инвентарь и снаряжение", console::White());
        PrintMenuItem("5", "Характеристики персонажа", console::White());
        PrintMenuItem("6", "Подобрать все предметы", console::White());
        PrintMenuItem("7", "Вернуться к входу уровня", console::White());
        if (portal)
        {
            std::cout << "  " << console::Bold() << console::Yellow() << "8" << console::Reset()
                      << ". " << console::Bold() << console::Green() << "Войти в портал (уровень "
                      << (m_levelNumber + 1) << ")" << console::Reset() << "\n";
        }
        PrintMenuItem("0", "Выйти в главное меню (сдаться)", console::Gray());

        const int choice = PromptInt("Ваш выбор: ", 0, portal ? 8 : 7);
        switch (choice)
        {
        case 1:
            MoveMenu();
            break;
        case 2:
            ShowRoomDetails(room);
            break;
        case 3:
            if (isShop)
            {
                ShopMenu();
            }
            else
            {
                PickUpMenu();
            }
            break;
        case 4:
            InventoryMenu();
            break;
        case 5:
            ShowCharacterSheet();
            break;
        case 6:
            if (isShop)
            {
                std::cout << console::Gray()
                          << "В магазине товары продаются за золото — откройте магазин (пункт 3)."
                          << console::Reset() << "\n";
            }
            else
            {
                PickUpAllItems();
            }
            break;
        case 7:
            if (m_currentRoom == m_level->GetStartRoom())
            {
                std::cout << console::Gray() << "Вы уже находитесь у входа на уровень." << console::Reset()
                          << "\n";
            }
            else
            {
                MoveToRoom(m_level->GetStartRoom());
            }
            break;
        case 8:
            if (portal)
            {
                return RunOutcome::NextLevel;
            }
            break;
        case 0:
            if (PromptConfirm("Покинуть прохождение? Прогресс не сохраняется."))
            {
                return RunOutcome::Quit;
            }
            break;
        default:
            break;
        }
    }
}

bool Game::CombatItemMenu()
{
    std::cout << "\n";
    PrintInventory();
    const int size = static_cast<int>(m_hero->GetInventory().Size());
    if (size == 0)
    {
        std::cout << console::Gray() << "Инвентарь пуст." << console::Reset() << "\n";
        return false;
    }

    const int choice = PromptInt("Выберите предмет (0 — назад): ", 0, size);
    if (choice == 0)
    {
        return false;
    }
    const std::size_t index = static_cast<std::size_t>(choice - 1);
    const auto item = m_hero->GetItem(index);
    if (!item)
    {
        return false;
    }

    std::cout << "\n" << ItemKindColor(item->GetKind()) << item->Describe() << console::Reset() << "\n";
    PrintMenuItem("1", item->GetActionName(), console::Green());
    if (item->IsInUse())
    {
        std::cout << console::Gray() << "     (уже используется)" << console::Reset() << "\n";
    }
    PrintMenuItem("0", "Назад", console::Gray());

    const int action = PromptInt("Действие: ", 0, 1);
    if (action == 0)
    {
        return false;
    }
    return UseInventoryItem(index);
}

void Game::PerformPlayerAttack(Room& room, std::shared_ptr<BaseEnemy> target)
{
    const int strikes = std::max(1, m_hero->GetAttackSpeed());

    for (int strike = 0; strike < strikes; ++strike)
    {
        if (!target || !target->IsAlive())
        {
            const auto living = room.GetLivingEnemies();
            if (living.empty())
            {
                break;
            }
            target = living.front();
            std::cout << console::Bold() << console::Cyan() << "  Следующий удар обрушивается на "
                      << target->GetName() << "!" << console::Reset() << "\n";
        }

        const int rawDamage = std::max(1, m_hero->GetDamage());
        const int finalDamage = std::max(1, target->MitigateDamage(rawDamage));
        target->TakeDamage(rawDamage);

        std::cout << "  " << console::Bold() << console::Cyan() << "Удар " << (strike + 1) << "/" << strikes
                  << console::Reset() << ": " << console::Bold() << console::White() << target->GetName()
                  << console::Reset() << " получает " << console::Bold() << console::Red() << finalDamage
                  << " урона" << console::Reset();
        if (finalDamage < rawDamage)
        {
            std::cout << console::Gray() << " (броня поглотила " << (rawDamage - finalDamage) << ")"
                      << console::Reset();
        }
        std::cout << ". HP: " << console::Bold() << HealthColor(target->GetHealth(), target->GetMaxHealth())
                  << target->GetHealth() << console::Gray() << "/" << target->GetMaxHealth() << console::Reset()
                  << ".\n";

        if (m_hero->GetLifestealPercent() > 0)
        {
            const int healAmount = std::max(1, finalDamage * m_hero->GetLifestealPercent() / 100);
            const int healed = m_hero->Heal(healAmount);
            if (healed > 0)
            {
                std::cout << console::Green() << "  Вампиризм: восстановлено " << console::Bold() << healed
                          << " HP" << console::Reset() << console::Green() << "." << console::Reset() << "\n";
            }
        }

        if (target->IsAlive())
        {
            continue;
        }

        std::cout << console::Bold() << console::Green() << "  " << target->GetName() << " повержен!"
                  << console::Reset() << "\n";
        ++m_kills;

        if (const auto loot = target->GetLoot())
        {
            const Gold gold{ loot->GetGoldValue() };
            m_hero->AddGold(gold);
            std::cout << console::Yellow() << "  Добыча («" << loot->GetTitle() << "»): +" << gold
                      << console::Reset() << "\n";
        }

        const bool isBoss = dynamic_cast<const Boss*>(target.get()) != nullptr;
        if (isBoss)
        {
            if (const auto trophy = m_itemFactory.CreateBossTrophy(m_levelNumber))
            {
                std::cout << console::Bold() << console::Magenta() << "  Босс оставил трофей: " << console::Reset()
                          << ItemKindColor(trophy->GetKind()) << trophy->Describe() << console::Reset() << "\n";
                std::cout << console::Yellow() << "  Трофей лежит в комнате — не забудьте подобрать его."
                          << console::Reset() << "\n";
                room.AddItem(trophy);
            }
        }
        else
        {
            const int roll = std::uniform_int_distribution<int>(0, 99)(m_rng);
            if (roll < 25)
            {
                if (const auto drop = m_itemFactory.CreateConsumable(true))
                {
                    std::cout << console::Cyan() << "  С врага выпал предмет: " << console::Reset()
                              << ItemKindColor(drop->GetKind()) << drop->Describe() << console::Reset() << "\n";
                    std::cout << console::Gray() << "  Предмет лежит в комнате — его можно подобрать после боя."
                              << console::Reset() << "\n";
                    room.AddItem(drop);
                }
            }
        }
    }
}

void Game::EnemyTurn(Room& room)
{
    const auto enemies = room.GetLivingEnemies();

    for (const auto& enemy : enemies)
    {
        if (auto* boss = dynamic_cast<Boss*>(enemy.get()))
        {
            if (boss->TryEnrage())
            {
                std::cout << console::Bold() << console::Red() << "  !!! " << boss->GetName()
                          << " впадает в ярость! Стратегия: " << boss->GetStrategyName()
                          << ", атака теперь " << boss->CalculateAttackDamage() << "!" << console::Reset() << "\n";
            }
        }
    }

    const int dodgeChance = m_hero->GetDodgeChance();
    for (const auto& enemy : enemies)
    {
        if (!enemy || !enemy->IsAlive() || !m_hero->IsAlive())
        {
            continue;
        }

        const bool boss = dynamic_cast<const Boss*>(enemy.get()) != nullptr;
        const char* const enemyColor = boss ? console::Magenta() : console::Red();
        const int enemyDamage = enemy->CalculateAttackDamage();
        if (enemyDamage <= 0)
        {
            std::cout << console::Gray() << "  " << enemy->GetName() << " не может нанести урон."
                      << console::Reset() << "\n";
            continue;
        }

        const int dodgeRoll = std::uniform_int_distribution<int>(0, 99)(m_rng);
        if (dodgeRoll < dodgeChance)
        {
            std::cout << console::Bold() << console::Cyan() << "  " << enemy->GetName()
                      << " атакует, но вы уклоняетесь!" << console::Reset() << "\n";
            continue;
        }

        const DamageResult result = m_hero->TakeHit(enemyDamage);
        std::cout << "  " << console::Bold() << enemyColor << enemy->GetName() << console::Reset()
                  << " атакует (" << console::Bold() << console::Yellow() << enemyDamage << " урона"
                  << console::Reset() << "): ";
        if (result.healthLost > 0)
        {
            if (result.absorbedByShield > 0)
            {
                std::cout << console::Cyan() << "щит поглощает " << result.absorbedByShield << console::Reset()
                          << ", ";
            }
            std::cout << console::Bold() << console::Red() << "вы теряете " << result.healthLost << " HP"
                      << console::Reset() << ". HP: " << HealthColor(m_hero->GetHealth(), m_hero->GetMaxHealth())
                      << m_hero->GetHealth() << console::Gray() << "/" << m_hero->GetMaxHealth() << console::Reset()
                      << "\n";
        }
        else if (result.absorbedByShield > 0)
        {
            std::cout << console::Cyan() << "щит поглощает " << result.absorbedByShield << console::Reset()
                      << ", здоровье не пострадало. Щит: " << console::Bold() << console::Cyan()
                      << m_hero->GetShield() << console::Reset() << "\n";
        }
        else
        {
            std::cout << "здоровье не пострадало. Щит: " << console::Bold() << console::Cyan()
                      << m_hero->GetShield() << console::Reset() << "\n";
        }

        if (!m_hero->IsAlive())
        {
            std::cout << console::Bold() << console::Red() << "\n  " << m_hero->GetName()
                      << " падает без сил..." << console::Reset() << "\n";
            return;
        }
    }
}

Game::CombatResult Game::RunCombat(Room& room)
{
    const bool bossRoom = room.GetType() == RoomType::Boss;
    std::cout << "\n";
    PrintLine('=', bossRoom ? console::Red() : console::Border());
    std::cout << console::Bold() << (bossRoom ? console::Red() : console::Yellow()) << "БОЙ в комнате «"
              << room.GetName() << "»!" << console::Reset() << "\n";
    PrintLine('=', bossRoom ? console::Red() : console::Border());

    m_hero->OnCombatStart();
    if (m_hero->GetShieldAtCombatStart() > 0)
    {
        std::cout << console::Cyan() << "Оберег стойкости даёт " << console::Bold() << m_hero->GetShieldAtCombatStart()
                  << " щита" << console::Reset() << console::Cyan() << ". Текущий щит: " << console::Bold()
                  << m_hero->GetShield() << console::Reset() << console::Cyan() << "." << console::Reset() << "\n";
    }

    int round = 1;
    while (true)
    {
        const auto enemies = room.GetLivingEnemies();
        if (enemies.empty())
        {
            break;
        }
        ++m_rounds;

        std::cout << "\n" << console::Bold() << console::Gray() << "--- Раунд " << round << " ---"
                  << console::Reset() << "\n";
        ShowEnemies(enemies);
        ShowHudLine();
        PrintMenuItem("1", "Атаковать", console::White());
        PrintMenuItem("2", "Использовать предмет / сменить снаряжение", console::White());
        std::cout << "  " << console::Bold() << console::Yellow() << "3" << console::Reset() << ". "
                  << console::White() << "Попытаться сбежать " << console::Gray() << "(шанс "
                  << console::Cyan() << m_hero->GetFleeChance() << "%" << console::Gray() << ")"
                  << console::Reset() << "\n";
        PrintMenuItem("4", "Характеристики и инвентарь (без потери хода)", console::White());
        PrintMenuItem("0", "Сдаться и выйти в главное меню", console::Gray());

        const int choice = PromptInt("Ваш ход: ", 0, 4);
        if (choice == 0)
        {
            if (PromptConfirm("Сдаться и выйти в главное меню?"))
            {
                return CombatResult::Quit;
            }
            continue;
        }
        if (choice == 4)
        {
            ShowCharacterSheet();
            continue;
        }

        bool enemyPhase = false;

        if (choice == 1)
        {
            const auto living = room.GetLivingEnemies();
            if (living.empty())
            {
                continue;
            }
            std::shared_ptr<BaseEnemy> target;
            if (living.size() == 1)
            {
                target = living.front();
                const bool bossTarget = dynamic_cast<const Boss*>(target.get()) != nullptr;
                std::cout << console::Gray() << "Цель: " << console::Bold()
                          << (bossTarget ? console::Magenta() : console::Red()) << target->GetName()
                          << console::Reset() << ".\n";
            }
            else
            {
                const int pick = ChooseTarget(living);
                if (pick == 0)
                {
                    continue;
                }
                target = living[static_cast<std::size_t>(pick - 1)];
            }
            PerformPlayerAttack(room, target);
            enemyPhase = true;
        }
        else if (choice == 2)
        {
            if (!CombatItemMenu())
            {
                continue;
            }
            enemyPhase = true;
        }
        else if (choice == 3)
        {
            if (m_previousRoom < 0)
            {
                std::cout << console::Gray() << "Отступать некуда!" << console::Reset() << "\n";
                continue;
            }
            const int roll = std::uniform_int_distribution<int>(0, 99)(m_rng);
            if (roll < m_hero->GetFleeChance())
            {
                const std::string fromName = room.GetName();
                const int oldRoom = m_currentRoom;
                m_currentRoom = m_previousRoom;
                m_previousRoom = oldRoom;
                std::cout << console::Bold() << console::Cyan() << "\nВы успешно отступаете из комнаты «"
                          << fromName << "» в комнату «" << m_level->GetRoom(m_currentRoom).GetName() << "»!"
                          << console::Reset() << "\n";
                return CombatResult::Fled;
            }
            std::cout << console::Bold() << console::Red()
                      << "\nСбежать не удалось! Противники перехватывают инициативу." << console::Reset() << "\n";
            enemyPhase = true;
        }

        if (!room.HasLivingEnemies())
        {
            room.SetCleared(true);
            std::cout << "\n";
            PrintLine('*', console::Green());
            std::cout << console::Bold() << console::Green() << "БОЙ ОКОНЧЕН: все противники повержены!"
                      << console::Reset() << "\n";
            PrintLine('*', console::Green());
            if (room.GetType() == RoomType::Boss)
            {
                room.SetDescription("Огромный зал, где только что пал " + m_level->GetBossName()
                                    + ". В центре комнаты мерцает портал.");
                if (m_levelNumber >= LevelGenerator::GetTotalLevels())
                {
                    std::cout << console::Bold() << console::Green() << "Финальный босс "
                              << m_level->GetBossName() << " повержен! Подземелье покорено!" << console::Reset()
                              << "\n";
                    return CombatResult::FinalVictory;
                }
                std::cout << console::Bold() << console::Green() << "Босс " << m_level->GetBossName()
                          << " повержен! В центре зала открылся портал на следующий уровень." << console::Reset()
                          << "\n";
            }
            return CombatResult::Won;
        }

        if (enemyPhase)
        {
            EnemyTurn(room);
            if (!m_hero->IsAlive())
            {
                return CombatResult::Died;
            }
            ++round;
        }
    }

    return CombatResult::Won;
}

void Game::ShowRunSummary() const
{
    if (!m_hero)
    {
        return;
    }
    std::cout << console::Bold() << console::Cyan() << "Итоги прохождения:" << console::Reset() << "\n";
    std::cout << console::Gray() << "  Персонаж: " << console::Bold() << console::White() << m_hero->GetName()
              << console::Reset() << console::Gray() << " (" << Hero::ClassTitle(m_hero->GetClass()) << ")"
              << console::Reset() << "\n";
    std::cout << console::Gray() << "  Уровень: " << console::Cyan() << m_levelNumber << "/"
              << LevelGenerator::GetTotalLevels() << console::Reset() << " «" << m_level->GetName() << "»\n";
    std::cout << console::Gray() << "  Победено врагов: " << console::Red() << m_kills
              << console::Gray() << " | Раундов в боях: " << console::Yellow() << m_rounds
              << console::Reset() << "\n";
    std::cout << console::Gray() << "  Здоровье: " << console::Green() << m_hero->GetHealth() << "/"
              << m_hero->GetMaxHealth() << " " << HealthBar(m_hero->GetHealth(), m_hero->GetMaxHealth())
              << console::Gray() << " | Урон: " << console::Yellow() << m_hero->GetDamage()
              << console::Gray() << " | Скорость атаки: " << console::Yellow() << m_hero->GetAttackSpeed()
              << console::Reset() << "\n";
    std::cout << console::Gray() << "  Золото: " << console::Bold() << console::Yellow()
              << GoldToString(m_hero->GetGold()) << console::Reset() << "\n";
    PrintInventory();
}

void Game::ShowVictory() const
{
    std::cout << "\n";
    PrintLine('*', console::Green());
    std::cout << console::Bold() << console::Green() << "                         ПОБЕДА!" << console::Reset() << "\n";
    PrintLine('*', console::Green());
    std::cout << console::Green() << "Вы повергли финального босса — " << console::Bold() << console::Magenta()
              << m_level->GetBossName() << console::Reset() << console::Green() << ", Владыку Тьмы!"
              << console::Reset() << "\n";
    std::cout << console::Bold() << console::Green() << "Подземелье Азгора покорено. Прохождение завершено победой."
              << console::Reset() << "\n\n";
    ShowRunSummary();
    PrintLine('*', console::Green());
}

void Game::ShowDefeat() const
{
    std::cout << "\n";
    PrintLine('*', console::Red());
    std::cout << console::Bold() << console::Red() << "                        ПОРАЖЕНИЕ" << console::Reset() << "\n";
    PrintLine('*', console::Red());
    std::cout << console::Red() << "Вы пали в бою на уровне " << console::Bold() << m_levelNumber << "/"
              << LevelGenerator::GetTotalLevels() << console::Reset() << console::Red() << " («"
              << m_level->GetName() << "»)." << console::Reset() << "\n";
    std::cout << console::Bold() << console::Red() << "Герой " << m_hero->GetName()
              << " погиб, и прохождение завершилось поражением." << console::Reset() << "\n\n";
    ShowRunSummary();
    PrintLine('*', console::Red());
}
