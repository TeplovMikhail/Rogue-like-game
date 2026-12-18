#include "attack_strategies.hpp"
#include "boss.hpp"
#include "combat_actions.hpp"
#include "game_exceptions.hpp"
#include "goblin.hpp"
#include "room.hpp"

#include <iostream>
#include <memory>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);


    auto goblin = std::make_shared<Goblin>("Гоблин", 40, 6, 4, std::make_shared<Loot>("Кинжал", 15));
    auto boss   = std::make_shared<Boss>("Азгор", 120, 20, "Хранитель", 2, std::make_shared<Loot>("Руна", 500));

    InflictDirectHit(*goblin, 10);
    InflictDirectHit(*boss, 25);


    const BaseEnemy* polyPtr = boss.get();
    std::cout << "Раннее связывание:  " << polyPtr->GetCategoryTag() << "\n";
    std::cout << "Позднее связывание: " << polyPtr->Describe() << "\n";


    TryStrikeEnemy(*goblin, 5);


    std::cout << "Стратегия босса до смены: " << boss->GetStrategyName()
              << ", урон: " << boss->CalculateAttackDamage() << "\n";
    boss->SetAttackStrategy(std::make_unique<BerserkAttackStrategy>(3));
    std::cout << "Стратегия босса после смены: " << boss->GetStrategyName()
              << ", урон: " << boss->CalculateAttackDamage() << "\n";


    Room room;
    room.SetEnemy(goblin);
    try
    {
        room.AttackEnemy(100);
        room.AttackEnemy(10);
    }
    catch (const TargetDefeatedError& err)
    {
        std::cout << "[Перехвачено частное исключение] " << err.what() << "\n";
    }
    catch (const CombatRuleError& err)
    {
        std::cout << "[Перехвачено правило боя] " << err.what() << "\n";
    }
    catch (const std::exception& err)
    {
        std::cout << "[Перехвачено общее исключение] " << err.what() << "\n";
    }

    return 0;
}