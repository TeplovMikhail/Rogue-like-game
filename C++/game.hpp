#pragma once

#include "character.hpp"
#include "item.hpp"
#include "level.hpp"
#include "level_generator.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>
#include <string>
#include <vector>

class Game
{
private:
    enum class RunOutcome
    {
        NextLevel,
        Victory,
        Defeat,
        Quit
    };

    enum class CombatResult
    {
        Won,
        Fled,
        Died,
        FinalVictory,
        Quit
    };

    std::uint32_t m_baseSeed{ 0 };
    std::uint32_t m_runIndex{ 0 };
    std::uint32_t m_seed{ 0 };
    std::mt19937 m_rng;
    ItemFactory m_itemFactory;
    LevelGenerator m_generator;

    std::unique_ptr<Hero> m_hero;
    std::shared_ptr<Level> m_level;
    int m_levelNumber{ 1 };
    int m_currentRoom{ 0 };
    int m_previousRoom{ -1 };
    int m_kills{ 0 };
    int m_rounds{ 0 };

    [[nodiscard]] static std::uint32_t ResolveSeed(std::uint32_t seed);

    void RunMainMenu();
    void ShowRules() const;
    bool ChooseHero();
    void PlayRun();

    void EnterLevel(int levelNumber);
    RunOutcome ExploreCurrentLevel();
    bool MoveToRoom(int roomIndex);
    void ShowRoomStatus(const Room& room) const;
    void ShowRoomDetails(const Room& room) const;
    void ShowExits(const Room& room) const;
    void ShowCharacterSheet() const;
    void ShowHudLine() const;
    void PrintInventory() const;
    void MoveMenu();
    void PickUpMenu();
    void ShopMenu();
    int PickUpAllItems();
    void InventoryMenu();
    [[nodiscard]] bool IsPortalAvailable(const Room& room) const;

    CombatResult RunCombat(Room& room);
    void ShowEnemies(const std::vector<std::shared_ptr<BaseEnemy>>& enemies) const;
    int ChooseTarget(const std::vector<std::shared_ptr<BaseEnemy>>& enemies);
    void PerformPlayerAttack(Room& room, std::shared_ptr<BaseEnemy> target);
    void EnemyTurn(Room& room);
    bool CombatItemMenu();

    bool UseInventoryItem(std::size_t index);
    void DropItemFromInventory(std::size_t index);

    void ShowVictory() const;
    void ShowDefeat() const;
    void ShowRunSummary() const;

public:
    explicit Game(std::uint32_t seed = 0);
    void Run();
};
