#include "level.hpp"

#include <stdexcept>
#include <utility>

Level::Level(std::string name, int number)
    : m_name{ name.empty() ? "Безымянный уровень" : std::move(name) }
    , m_number{ number }
{}

Level::~Level() = default;

int Level::AddRoom(std::shared_ptr<Room> room)
{
    if (!room)
    {
        throw std::invalid_argument{ "Нельзя добавить пустую комнату" };
    }
    m_rooms.push_back(std::move(room));
    return static_cast<int>(m_rooms.size()) - 1;
}

void Level::LinkRooms(int first, int second)
{
    if (!IsValidRoom(first) || !IsValidRoom(second) || first == second)
    {
        return;
    }
    m_rooms[static_cast<std::size_t>(first)]->AddNeighbor(second);
    m_rooms[static_cast<std::size_t>(second)]->AddNeighbor(first);
}

bool Level::IsValidRoom(int index) const noexcept
{
    return index >= 0 && static_cast<std::size_t>(index) < m_rooms.size();
}

Room& Level::GetRoom(int index)
{
    if (!IsValidRoom(index))
    {
        throw std::out_of_range{ "Неверный индекс комнаты" };
    }
    return *m_rooms[static_cast<std::size_t>(index)];
}

const Room& Level::GetRoom(int index) const
{
    if (!IsValidRoom(index))
    {
        throw std::out_of_range{ "Неверный индекс комнаты" };
    }
    return *m_rooms[static_cast<std::size_t>(index)];
}
