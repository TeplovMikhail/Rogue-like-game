#pragma once

#include "item.hpp"
#include "level.hpp"

#include <memory>
#include <random>
#include <string>

class LevelGenerator
{
private:
    std::mt19937& m_rng;
    ItemFactory& m_items;

    [[nodiscard]] std::shared_ptr<BaseEnemy> CreateGoblin(int level);
    [[nodiscard]] std::shared_ptr<BaseEnemy> CreateSkeleton(int level);
    [[nodiscard]] std::shared_ptr<BaseEnemy> CreateOrc(int level);
    [[nodiscard]] std::shared_ptr<BaseEnemy> CreateRandomEnemy(int level);
    [[nodiscard]] std::shared_ptr<BaseEnemy> CreateBoss(int level);

    [[nodiscard]] int RandomInt(int min, int max);
    void PopulateCombatRoom(Room& room, int level, int enemyCount);
    void PopulateTreasureRoom(Room& room, int level, bool elite);
    void PopulateShopRoom(Room& room, int level);

public:
    LevelGenerator(std::mt19937& rng, ItemFactory& items);

    [[nodiscard]] std::shared_ptr<Level> Generate(int levelNumber);

    [[nodiscard]] static int GetTotalLevels() noexcept { return 3; }
    [[nodiscard]] static std::string GetLevelName(int levelNumber);
    [[nodiscard]] static std::string GetLevelIntro(int levelNumber);
    [[nodiscard]] static int GetShopPrice(const Item& item, int levelNumber);
};
