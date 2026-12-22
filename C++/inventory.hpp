#pragma once

#include "item.hpp"

#include <cstddef>
#include <memory>
#include <vector>

class Inventory
{
private:
    std::size_t m_capacity{ 6 };
    std::vector<std::shared_ptr<Item>> m_items;

public:
    explicit Inventory(std::size_t capacity = 6);

    [[nodiscard]] std::size_t GetCapacity() const noexcept { return m_capacity; }
    [[nodiscard]] std::size_t Size() const noexcept { return m_items.size(); }
    [[nodiscard]] bool IsFull() const noexcept { return m_items.size() >= m_capacity; }
    [[nodiscard]] bool IsEmpty() const noexcept { return m_items.empty(); }

    bool Add(const std::shared_ptr<Item>& item);

    bool RemoveAt(std::size_t index);
    [[nodiscard]] bool IsValidIndex(std::size_t index) const noexcept { return index < m_items.size(); }

    [[nodiscard]] std::shared_ptr<Item> Get(std::size_t index) const;
    [[nodiscard]] const std::vector<std::shared_ptr<Item>>& Items() const noexcept { return m_items; }
};
