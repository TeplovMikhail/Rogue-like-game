#include "goblin.hpp"

#include <iostream>
#include <utility>

Goblin::Goblin(
    std::string_view name,
    int health,
    int damage,
    int agility,
    std::shared_ptr<Loot> loot,
    std::unique_ptr<IAttackStrategy> strategy)
    : BaseEnemy{ name, health, damage, std::move(loot), std::move(strategy) }
    , m_agility{ agility >= 0 ? agility : 0 }
{
    std::cout << "  [Конструктор Goblin] Ловкость: " << m_agility << "\n";
}

Goblin::Goblin()
    : BaseEnemy{}
    , m_agility{ 1 }
{
    std::cout << "  [Конструктор Goblin по умолчанию]\n";
}

Goblin::Goblin(const Goblin& other)
    : BaseEnemy{ other }
    , m_agility{ other.m_agility }
{
    std::cout << "  [Копирование Goblin]\n";
}

Goblin::Goblin(Goblin&& other) noexcept
    : BaseEnemy{ std::move(other) }
    , m_agility{ other.m_agility }
{
    std::cout << "  [Перемещение Goblin]\n";
}

Goblin& Goblin::operator=(const Goblin& other)
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(other);
    m_agility = other.m_agility;
    return *this;
}

Goblin& Goblin::operator=(Goblin&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(std::move(other));
    m_agility = other.m_agility;
    return *this;
}

Goblin::~Goblin() noexcept
{
    std::cout << "  [Деструктор ~Goblin] #" << GetId() << "\n";
}

int Goblin::CalculateAttackDamage() const
{
    return ComputeStrategyDamage(m_agility / 2);
}

std::unique_ptr<BaseEnemy> Goblin::Clone() const
{
    return std::make_unique<Goblin>(*this);
}

std::string Goblin::Describe() const
{
    return BaseEnemy::Describe()
           + ", класс: Гоблин (ловкость: " + std::to_string(m_agility)
           + ", стратегия: " + GetStrategyName()
           + ", итоговый урон: " + std::to_string(CalculateAttackDamage()) + ")";
}

void Goblin::ReceiveDamage(int amount)
{
    TakeDamage(amount);
}

bool Goblin::CanReceiveDamage() const noexcept
{
    return IsAlive();
}