#include "inventory.hpp"

#include <utility>

Inventory::Inventory(std::size_t capacity)
    : m_capacity{ capacity > 0 ? capacity : 1 }
{}

bool Inventory::Add(const std::shared_ptr<Item>& item)
{
    if (!item || IsFull())
    {
        return false;
    }
    if (item->GetState() == ItemState::InRoom)
    {
        item->SetState(ItemState::InInventory);
    }
    m_items.push_back(item);
    return true;
}

bool Inventory::RemoveAt(std::size_t index)
{
    if (!IsValidIndex(index))
    {
        return false;
    }
    m_items.erase(m_items.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

std::shared_ptr<Item> Inventory::Get(std::size_t index) const
{
    if (!IsValidIndex(index))
    {
        return nullptr;
    }
    return m_items[index];
}
