#include "base_enemy.hpp"
#include "room.hpp"

#include <iostream>
#include <utility>

BaseEnemy::BaseEnemy(std::string_view name, int health, int damage, std::shared_ptr<Loot> loot)
    : m_id{ NextId() }
    , m_name{ name.empty() ? "Безымянный" : name }
    , m_health{ health }
    , m_damage{ damage }
    , m_loot{ loot ? std::move(loot) : std::make_shared<Loot>() }
{
    if (m_health <= 0)
    {
        std::cout << "[Ошибка] Здоровье не может быть <= 0. Установлено 1.\n";
        m_health = 1;
    }
    if (m_damage < 0)
    {
        std::cout << "[Ошибка] Урон не может быть отрицательным. Установлено 0.\n";
        m_damage = 0;
    }
    std::cout << "[Конструктор BaseEnemy] #" << m_id << " " << m_name << " (HP: " << m_health << ")\n";
}

BaseEnemy::BaseEnemy()
    : BaseEnemy("Безымянный", 1, 0, std::make_shared<Loot>())
{}


BaseEnemy::BaseEnemy(const BaseEnemy& other)
    : m_id{ NextId() }
    , m_name{ other.m_name }
    , m_health{ other.m_health }
    , m_damage{ other.m_damage }
    , m_loot{ other.m_loot ? std::make_shared<Loot>(*other.m_loot) : std::make_shared<Loot>() }
{
    std::cout << "[Копирование BaseEnemy] #" << m_id << " (копия #" << other.m_id << ")\n";
}

BaseEnemy& BaseEnemy::operator=(const BaseEnemy& other)
{
    if (this == &other)
    {
        return *this;
    }
    m_name   = other.m_name;
    m_health = other.m_health;
    m_damage = other.m_damage;
    m_loot   = other.m_loot ? std::make_shared<Loot>(*other.m_loot) : std::make_shared<Loot>();
    return *this;
}

BaseEnemy::~BaseEnemy()
{
    std::cout << "[Деструктор ~BaseEnemy] #" << m_id << " " << m_name << "\n";
}

std::string BaseEnemy::FormatHeader() const
{
    return "[#" + std::to_string(m_id) + "] " + m_name
           + " (HP: " + std::to_string(m_health)
           + ", Добыча: " + m_loot->Describe() + ")";
}

std::string BaseEnemy::Describe() const
{
    return FormatHeader() + ", базовый урон: " + std::to_string(m_damage);
}

void BaseEnemy::TakeDamage(int damage)
{
    if (damage < 0)
    {
        return;
    }
    m_health -= damage;
    std::cout << m_name << " получил " << damage << " урона. Осталось HP: " << m_health << "\n";
    if (m_health <= 0)
    {
        std::cout << m_name << " повержен!\n";
    }
}

void BaseEnemy::EnterRoom(Room& room) const
{
    room.AnnounceVisitor(*this);
}