#include "base_enemy.hpp"
#include "attack_strategies.hpp"
#include "game_exceptions.hpp"
#include "room.hpp"

#include <iostream>
#include <utility>

BaseEnemy::BaseEnemy(
    std::string_view name,
    int health,
    int damage,
    std::shared_ptr<Loot> loot,
    std::unique_ptr<IAttackStrategy> strategy)
    : m_id{ NextId() }
    , m_name{ name.empty() ? "Безымянный" : name }
    , m_health{ health }
    , m_damage{ damage }
    , m_loot{ loot ? std::move(loot) : std::make_shared<Loot>() }
    , m_strategy{ strategy ? std::move(strategy) : std::make_unique<StandardAttackStrategy>() }
{
    if (m_health <= 0)
    {
        m_health = 1;
    }
    if (m_damage < 0)
    {
        m_damage = 0;
    }
}

BaseEnemy::BaseEnemy()
    : BaseEnemy("Безымянный", 1, 0, std::make_shared<Loot>(), std::make_unique<StandardAttackStrategy>())
{}

BaseEnemy::BaseEnemy(const BaseEnemy& other)
    : m_id{ NextId() }
    , m_name{ other.m_name }
    , m_health{ other.m_health }
    , m_damage{ other.m_damage }
    , m_loot{ other.m_loot ? std::make_shared<Loot>(*other.m_loot) : std::make_shared<Loot>() }
    , m_strategy{ std::make_unique<StandardAttackStrategy>() }
{}

BaseEnemy& BaseEnemy::operator=(const BaseEnemy& other)
{
    if (this == &other)
    {
        return *this;
    }
    m_name     = other.m_name;
    m_health   = other.m_health;
    m_damage   = other.m_damage;
    m_loot     = other.m_loot ? std::make_shared<Loot>(*other.m_loot) : std::make_shared<Loot>();
    m_strategy = std::make_unique<StandardAttackStrategy>();
    return *this;
}

BaseEnemy::~BaseEnemy() noexcept
{
    std::cout << "[Деструктор ~BaseEnemy] #" << m_id << " " << m_name << "\n";
}

std::string BaseEnemy::FormatHeader() const
{
    return "#" + std::to_string(m_id) + " " + m_name
           + " (HP: " + std::to_string(m_health)
           + ", базовый урон: " + std::to_string(m_damage) + ")";
}

std::string BaseEnemy::Describe() const
{
    return FormatHeader() + ", лут: " + (m_loot ? m_loot->Describe() : "нет");
}

void BaseEnemy::SetAttackStrategy(std::unique_ptr<IAttackStrategy> strategy)
{
    if (!strategy)
    {
        throw InvalidCombatActionError{ "стратегия атаки не может быть пустой" };
    }
    m_strategy = std::move(strategy);
}

int BaseEnemy::ComputeStrategyDamage(int bonus) const noexcept
{
    if (!m_strategy)
    {
        return m_damage + (bonus > 0 ? bonus : 0);
    }
    return m_strategy->ComputeDamage(m_damage, bonus);
}

const char* BaseEnemy::GetStrategyName() const noexcept
{
    return m_strategy ? m_strategy->StrategyName() : "Без стратегии";
}

void BaseEnemy::TakeDamage(int damage)
{
    if (damage <= 0)
    {
        throw InvalidCombatActionError{ "некорректное значение урона" };
    }
    if (!IsAlive())
    {
        throw TargetDefeatedError{ m_name };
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

std::ostream& operator<<(std::ostream& out, const BaseEnemy& enemy)
{
    return out << enemy.Describe();
}