#include "attack_strategies.hpp"
#include "boss.hpp"
#include "combat_actions.hpp"
#include "combat_roster.hpp"
#include "game_exceptions.hpp"
#include "goblin.hpp"
#include "gold.hpp"
#include "math_utils.hpp"
#include "room.hpp"

#include <iostream>
#include <memory>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << std::boolalpha;

    auto goblin = std::make_shared<Goblin>("Гоблин", 40, 6, 4, std::make_shared<Loot>("Кинжал", 15));
    auto boss   = std::make_shared<Boss>("Азгор", 120, 20, "Хранитель", 2, std::make_shared<Loot>("Руна", 500));

    std::cout << "\n1. Перегрузка функций FindEnemy\n";
    EnemyList enemies{ goblin, boss };
    if (const BaseEnemy* foundByName = FindEnemy(enemies, "Азгор"))
    {
        std::cout << "Найдено по имени: " << *foundByName << "\n";
    }
    if (const BaseEnemy* foundById = FindEnemy(enemies, goblin->GetId()))
    {
        std::cout << "Найдено по ID #" << goblin->GetId() << ": " << *foundById << "\n";
    }

    std::cout << "\n2. Перегрузка операторов(Gold и BaseEnemy)\n";
    const Gold baseReward{ 15 };
    const Gold bonusReward{ 2, 50 };
    Gold totalReward = 2 * baseReward + bonusReward;
    totalReward += Gold{ 0, 75 };
    std::cout << "Награда (2 * " << baseReward << " + " << bonusReward << " + 0,75 зол.) = " << totalReward << "\n";
    std::cout << "bonusReward < baseReward: " << (bonusReward < baseReward) << "\n";
    std::cout << "baseReward == Gold{15, 0}: " << (baseReward == Gold{ 15, 0 }) << "\n";
    std::cout << "goblin == *goblin: " << (*goblin == *goblin) << ", goblin < boss: " << (*goblin < *boss) << "\n";

    std::cout << "\n3. Вывод иерархии через ссылку на BaseEnemy\n";
    for (const auto& enemy : enemies)
    {
        std::cout << *enemy << "\n";
    }
    std::cout << "\n=== 4. Шаблонная функция CalculatePercent<Numeric> ===\n";
    std::cout << "Доля урона гоблина от урона босса (int): "
              << CalculatePercent(goblin->GetDamage(), boss->GetDamage()) << "%\n";
    std::cout << "Процент награды (double): "
              << CalculatePercent(12.5, 50.0) << "%\n";

    std::cout << "\n=== 5. Шаблонный класс CombatRoster ===\n";
    CombatRoster<Goblin> goblins{ "Отряд гоблинов" };
    goblins.Add(std::make_unique<Goblin>("Скит", 30, 5, 6, std::make_shared<Loot>("Кольцо", 10)));
    goblins.Add(std::make_unique<Goblin>("Зуб", 25, 4, 5, std::make_shared<Loot>("Клык", 5)));
    goblins[0].ReceiveDamage(30); // повержен
    std::cout << goblins.GetName() << ": живых " << goblins.CountAlive() << " из " << goblins.Size() << "\n";

    CombatRoster<IDamageable> allTargets{ "Все цели" };
    allTargets.Add(std::make_unique<Boss>("Моргот", 200, 30, "Тень", 2, std::make_shared<Loot>("Корона", 1000)));
    allTargets.AbsorbAll(goblins);
    std::cout << allTargets.GetName() << ": всего " << allTargets.Size()
              << ", в отряде гоблинов осталось " << goblins.Size() << "\n";

    return 0;
}