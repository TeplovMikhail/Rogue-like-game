#pragma once

#include "base_enemy.hpp"
#include "gold.hpp"
#include "item.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

enum class RoomType
{
    Entrance,
    Combat,
    Treasure,
    Shrine,
    Shop,
    Boss
};

struct ShopOffer
{
    std::shared_ptr<Item> item;
    Gold price;
};

[[nodiscard]] const char* RoomTypeName(RoomType type) noexcept;

class Room
{
private:
    std::string m_name{ "Комната" };
    std::string m_description{};
    RoomType m_type{ RoomType::Combat };
    std::vector<std::shared_ptr<BaseEnemy>> m_enemies;
    std::vector<std::shared_ptr<Item>> m_items;
    std::vector<ShopOffer> m_shopOffers;
    std::vector<int> m_neighbors;
    Gold m_gold{};
    bool m_visited{ false };
    bool m_cleared{ false };
    bool m_locked{ false };

public:
    Room();
    Room(std::string name, std::string description, RoomType type);
    ~Room();

    [[nodiscard]] const std::string& GetName() const noexcept { return m_name; }
    [[nodiscard]] const std::string& GetDescription() const noexcept { return m_description; }
    [[nodiscard]] RoomType GetType() const noexcept { return m_type; }
    void SetName(std::string name) { m_name = std::move(name); }
    void SetDescription(std::string description) { m_description = std::move(description); }

    void AddEnemy(std::shared_ptr<BaseEnemy> enemy);
    [[nodiscard]] const std::vector<std::shared_ptr<BaseEnemy>>& GetEnemies() const noexcept { return m_enemies; }
    [[nodiscard]] std::vector<std::shared_ptr<BaseEnemy>> GetLivingEnemies() const;
    [[nodiscard]] std::size_t CountLivingEnemies() const noexcept;
    [[nodiscard]] bool HasLivingEnemies() const noexcept { return CountLivingEnemies() > 0; }

    void AddItem(std::shared_ptr<Item> item);
    [[nodiscard]] const std::vector<std::shared_ptr<Item>>& GetItems() const noexcept { return m_items; }
    [[nodiscard]] std::shared_ptr<Item> GetItem(std::size_t index) const;
    bool RemoveItemAt(std::size_t index);

    void AddShopOffer(std::shared_ptr<Item> item, Gold price);
    [[nodiscard]] const std::vector<ShopOffer>& GetShopOffers() const noexcept { return m_shopOffers; }
    [[nodiscard]] std::shared_ptr<Item> GetShopOfferItem(std::size_t index) const;
    bool RemoveShopOfferAt(std::size_t index);

    void AddNeighbor(int roomIndex);
    [[nodiscard]] const std::vector<int>& GetNeighbors() const noexcept { return m_neighbors; }

    [[nodiscard]] bool IsVisited() const noexcept { return m_visited; }
    void MarkVisited() noexcept { m_visited = true; }
    [[nodiscard]] bool IsCleared() const noexcept { return m_cleared; }
    void SetCleared(bool cleared) noexcept { m_cleared = cleared; }
    [[nodiscard]] bool IsLocked() const noexcept { return m_locked; }
    void SetLocked(bool locked) noexcept { m_locked = locked; }
    [[nodiscard]] Gold GetGold() const noexcept { return m_gold; }
    void SetGold(Gold gold) noexcept { m_gold = gold; }
    [[nodiscard]] bool HasGold() const noexcept { return m_gold.TotalCopper() > 0; }
    void ClearGold() noexcept { m_gold = Gold{}; }
};
