#include "room.hpp"

#include <algorithm>
#include <utility>

const char* RoomTypeName(RoomType type) noexcept
{
    switch (type)
    {
    case RoomType::Entrance: return "Вход";
    case RoomType::Combat:   return "Бой";
    case RoomType::Treasure: return "Сокровищница";
    case RoomType::Shrine:   return "Источник";
    case RoomType::Shop:     return "Магазин";
    case RoomType::Boss:     return "Логово босса";
    }
    return "Комната";
}

Room::Room() = default;

Room::Room(std::string name, std::string description, RoomType type)
    : m_name{ name.empty() ? "Комната" : std::move(name) }
    , m_description{ description.empty() ? "Тихая и пустая комната." : std::move(description) }
    , m_type{ type }
{}

Room::~Room() = default;

void Room::AddEnemy(std::shared_ptr<BaseEnemy> enemy)
{
    if (enemy)
    {
        m_enemies.push_back(std::move(enemy));
    }
}

std::vector<std::shared_ptr<BaseEnemy>> Room::GetLivingEnemies() const
{
    std::vector<std::shared_ptr<BaseEnemy>> living;
    for (const auto& enemy : m_enemies)
    {
        if (enemy && enemy->IsAlive())
        {
            living.push_back(enemy);
        }
    }
    return living;
}

std::size_t Room::CountLivingEnemies() const noexcept
{
    std::size_t count = 0;
    for (const auto& enemy : m_enemies)
    {
        if (enemy && enemy->IsAlive())
        {
            ++count;
        }
    }
    return count;
}

void Room::AddItem(std::shared_ptr<Item> item)
{
    if (item)
    {
        item->SetState(ItemState::InRoom);
        m_items.push_back(std::move(item));
    }
}

std::shared_ptr<Item> Room::GetItem(std::size_t index) const
{
    if (index >= m_items.size())
    {
        return nullptr;
    }
    return m_items[index];
}

bool Room::RemoveItemAt(std::size_t index)
{
    if (index >= m_items.size())
    {
        return false;
    }
    m_items.erase(m_items.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

void Room::AddShopOffer(std::shared_ptr<Item> item, Gold price)
{
    if (item)
    {
        m_shopOffers.push_back(ShopOffer{ std::move(item), price });
    }
}

std::shared_ptr<Item> Room::GetShopOfferItem(std::size_t index) const
{
    if (index >= m_shopOffers.size())
    {
        return nullptr;
    }
    return m_shopOffers[index].item;
}

bool Room::RemoveShopOfferAt(std::size_t index)
{
    if (index >= m_shopOffers.size())
    {
        return false;
    }
    m_shopOffers.erase(m_shopOffers.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

void Room::AddNeighbor(int roomIndex)
{
    if (std::find(m_neighbors.begin(), m_neighbors.end(), roomIndex) == m_neighbors.end())
    {
        m_neighbors.push_back(roomIndex);
    }
}
