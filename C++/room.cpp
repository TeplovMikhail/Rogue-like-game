#include "room.hpp"
#include "game_exceptions.hpp"

#include <iostream>

Room::Room()
{
    std::cout << "Создана комната.\n";
}

Room::~Room()
{
    std::cout << "Уничтожена комната.\n";
}

void Room::SetEnemy(const std::shared_ptr<BaseEnemy>& enemy)
{
    m_enemy = enemy;
    if (!m_enemy.expired())
    {
        std::cout << "Противник помещён в комнату.\n";
    }
}

void Room::Describe() const
{
    std::cout << "Осмотр комнаты: ";

    if (auto enemy = m_enemy.lock())
    {
        std::cout << "В комнате находится враг:\n  " << enemy->Describe() << "\n";
    }
    else
    {
        std::cout << "Комната пуста (враг отсутствует или уничтожен).\n";
    }
}

void Room::AttackEnemy(int damage)
{
    if (damage <= 0)
    {
        throw InvalidCombatActionError{ "невозможно атаковать уроном <= 0" };
    }

    auto enemy = m_enemy.lock();
    if (!enemy)
    {
        throw InvalidCombatActionError{ "в комнате нет противника или объект уже удалён" };
    }

    if (!enemy->IsAlive())
    {
        throw TargetDefeatedError{ enemy->GetName() };
    }

    enemy->TakeDamage(damage);
}

void Room::AnnounceVisitor(const BaseEnemy& visitor) const
{
    std::cout << "[Комната оповещает] Вошел: " << visitor.Describe() << "\n";
}