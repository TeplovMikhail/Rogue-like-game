#pragma once

#include "room.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Level
{
private:
    std::string m_name;
    int m_number{ 1 };
    std::vector<std::shared_ptr<Room>> m_rooms;
    int m_startRoom{ 0 };
    int m_bossRoom{ -1 };
    std::string m_bossName;

public:
    Level(std::string name, int number);
    ~Level();

    [[nodiscard]] const std::string& GetName() const noexcept { return m_name; }
    [[nodiscard]] int GetNumber() const noexcept { return m_number; }

    int AddRoom(std::shared_ptr<Room> room);
    void LinkRooms(int first, int second);

    [[nodiscard]] std::size_t GetRoomCount() const noexcept { return m_rooms.size(); }
    [[nodiscard]] bool IsValidRoom(int index) const noexcept;
    [[nodiscard]] Room& GetRoom(int index);
    [[nodiscard]] const Room& GetRoom(int index) const;

    [[nodiscard]] int GetStartRoom() const noexcept { return m_startRoom; }
    void SetStartRoom(int index) noexcept { m_startRoom = index; }
    [[nodiscard]] int GetBossRoom() const noexcept { return m_bossRoom; }
    void SetBossRoom(int index) noexcept { m_bossRoom = index; }
    [[nodiscard]] const std::string& GetBossName() const noexcept { return m_bossName; }
    void SetBossName(std::string name) { m_bossName = std::move(name); }
};
