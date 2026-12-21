#include "battle_reward.hpp"
#include "boss.hpp"
#include "combat_actions.hpp"
#include "combat_analytics.hpp"
#include "combat_roster.hpp"
#include "goblin.hpp"
#include "reward_policy.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << std::boolalpha;

    EnemyList enemies;
    enemies.reserve(3);
    enemies.push_back(std::make_shared<Goblin>("Гоблин", 40, 6, 4, std::make_shared<Loot>("Кинжал", 15)));
    enemies.push_back(std::make_shared<Goblin>("Скит", 25, 12, 6, std::make_shared<Loot>("Кольцо", 10)));
    enemies.push_back(std::make_shared<Boss>("Азгор", 120, 20, "Хранитель", 2, std::make_shared<Loot>("Руна", 500)));

    std::cout << "\n=== 1. Контейнеры ===\n";
    std::cout << "std::vector<std::shared_ptr<BaseEnemy>>: " << enemies.size() << " врага\n";
    for (const auto& enemy : enemies)
    {
        std::cout << "  " << *enemy << "\n";
    }

    std::list<std::string> turnOrder{ "Азгор", "Гоблин", "Скит" };
    const auto goblinTurn = std::ranges::find(turnOrder, std::string{ "Гоблин" });
    if (goblinTurn != turnOrder.end())
    {
        turnOrder.insert(std::next(goblinTurn), "Крыса");
        std::erase(turnOrder, "Гоблин");
    }
    std::cout << "std::list очередь хода: ";
    for (const auto& name : turnOrder)
    {
        std::cout << name << " | ";
    }
    std::cout << "\n";

    std::map<std::string, Gold> bountyByName{
        { "Азгор", Gold{ 50 } },
        { "Гоблин", Gold{ 15 } },
    };
    bountyByName["Скит"] += Gold{ 10 };
    std::cout << "std::map награды по имени (ключи по алфавиту):\n";
    for (const auto& [name, bounty] : bountyByName)
    {
        std::cout << "  " << name << ": " << bounty << "\n";
    }
    const auto azgorBounty = bountyByName.find("Азгор");
    if (azgorBounty != bountyByName.end())
    {
        std::cout << "  Поиск по ключу Азгор: " << azgorBounty->second << "\n";
    }

    const std::array<Gold, 3> rankRewards{ Gold{ 10 }, Gold{ 20 }, Gold{ 30 } };
    std::vector<Gold> extraRewards{ Gold{ 5 }, Gold{ 2, 50 }, Gold{ 7 } };
    std::cout << "std::array + std::span: сумма рангов = " << TotalGold(rankRewards) << "\n";
    std::cout << "std::span: первые две доп. награды = "
              << TotalGold(std::span{ extraRewards }.first(2)) << "\n";

    std::cout << "\n=== 2. Алгоритмы и лямбда-функции ===\n";
    if (const BaseEnemy* weakest = FindWeakestEnemy(enemies))
    {
        std::cout << "min_element: самый слабый по HP -> " << weakest->GetName()
                  << " (" << weakest->GetHealth() << " HP)\n";
    }
    if (const BaseEnemy* strongest = FindStrongestEnemy(enemies))
    {
        std::cout << "max_element: самый опасный по атаке -> " << strongest->GetName()
                  << " (" << strongest->CalculateAttackDamage() << " урона)\n";
    }
    if (const BaseEnemy* foundByName = FindEnemy(enemies, "Азгор"))
    {
        std::cout << "find_if по имени: " << foundByName->GetName() << "\n";
    }
    if (const BaseEnemy* foundById = FindEnemy(enemies, enemies.front()->GetId()))
    {
        std::cout << "find_if по ID #" << foundById->GetId() << ": " << foundById->GetName() << "\n";
    }
    std::cout << "find в std::list: Крыса "
              << (std::ranges::find(turnOrder, std::string{ "Крыса" }) != turnOrder.end() ? "найдена" : "не найдена")
              << "\n";
    std::cout << "any_of: есть раненый враг (HP < 30): " << HasWoundedEnemy(enemies, 30) << "\n";

    EnemyList snapshot;
    std::ranges::copy(enemies, std::back_inserter(snapshot));
    std::cout << "copy: снимок врагов, размер " << snapshot.size() << "\n";

    EnemyList sorted = enemies;
    std::ranges::sort(sorted, [](const auto& left, const auto& right) {
        if (left->GetDamage() != right->GetDamage())
        {
            return left->GetDamage() < right->GetDamage();
        }
        return left->GetName() < right->GetName();
    });
    std::cout << "sort по урону: ";
    for (const auto& enemy : sorted)
    {
        std::cout << enemy->GetName() << " (" << enemy->GetDamage() << ") | ";
    }
    std::cout << "\n";

    std::vector<std::string> names;
    std::ranges::transform(enemies, std::back_inserter(names), [](const auto& enemy) {
        return std::string{ enemy->GetName() };
    });
    std::cout << "transform в имена: ";
    for (const auto& name : names)
    {
        std::cout << name << " | ";
    }
    std::cout << "\n";

    enemies.at(1)->TakeDamage(25);
    const EnemyList alive = CopyAliveEnemies(enemies);
    std::cout << "copy_if (живые после удара по Скиту): " << alive.size() << "\n";

    {
        auto aliveNames = enemies
                                | std::views::filter([](const auto& enemy) {
                                      return enemy && enemy->IsAlive();
                                  })
                                | std::views::transform([](const auto& enemy) {
                                      return enemy->GetName();
                                  });
        std::cout << "views::filter + views::transform: ";
        for (const std::string_view name : aliveNames)
        {
            std::cout << name << " | ";
        }
        std::cout << "\n";
    }

    const auto removed = std::ranges::remove_if(enemies, [](const auto& enemy) {
        return !enemy || !enemy->IsAlive();
    });
    enemies.erase(removed.begin(), removed.end());
    std::cout << "remove_if + erase: осталось врагов " << enemies.size() << "\n";

    CombatRoster<IDamageable> roster{ "Смешанный отряд" };
    roster.Add(std::make_unique<Goblin>("Страж", 20, 5, 4, std::make_shared<Loot>("Щит", 8)));
    roster.Add(std::make_unique<Boss>("Моргот", 80, 15, "Тень", 2, std::make_shared<Loot>("Корона", 300)));
    roster[0].ReceiveDamage(20);
    std::cout << "CombatRoster::CountAlive [this]: " << roster.CountAlive() << " из " << roster.Size() << "\n";
    roster.RemoveDefeated();
    std::cout << "CombatRoster::RemoveDefeated (erase_if): " << roster.Size() << "\n";

    std::cout << "\n=== 3. std::variant и std::visit ===\n";
    const std::vector<BattleReward> battleRewards{
        GoldReward{ Gold{ 15 } },
        ItemReward{ "Кинжал", 15 },
        HealReward{ 20 },
    };
    for (const BattleReward& reward : battleRewards)
    {
        std::visit(Overloaded{
            [](const GoldReward& value) {
                std::cout << "  золотом: " << value.amount << "\n";
            },
            [](const ItemReward& value) {
                std::cout << "  предмет: " << value.title << " (" << value.value << " зол.)\n";
            },
            [](const HealReward& value) {
                std::cout << "  лечение: +" << value.health << " HP\n";
            },
        }, reward);
    }

    std::cout << "\n=== 4. Захват по значению и по ссылке ===\n";
    int dangerThreshold = 5;
    const auto dangerousByValue = [dangerThreshold](const auto& enemy) {
        return enemy && enemy->GetDamage() > dangerThreshold;
    };
    const auto dangerousByReference = [&dangerThreshold](const auto& enemy) {
        return enemy && enemy->GetDamage() > dangerThreshold;
    };
    dangerThreshold = 10;
    std::cout << "Порог изменён на " << dangerThreshold << "\n";
    std::cout << "По значению (порог 5): " << std::ranges::count_if(enemies, dangerousByValue) << "\n";
    std::cout << "По ссылке (порог 10): " << std::ranges::count_if(enemies, dangerousByReference) << "\n";

    std::cout << "\n=== 5. std::function в поле ===\n";
    RewardPolicy rewardPolicy{ [](int defeatedCount) { return Gold{ defeatedCount * 10 }; } };
    std::cout << "Политика 1 (3 победы): " << rewardPolicy.Calculate(3) << "\n";
    rewardPolicy.SetPolicy([](int defeatedCount) { return Gold{ 20 + defeatedCount * 5, 50 }; });
    std::cout << "Политика 2 (3 победы): " << rewardPolicy.Calculate(3) << "\n";

    std::cout << "\n=== 6. Обобщённая лямбда ===\n";
    const auto printContainer = [](const auto& container) {
        for (const auto& item : container)
        {
            std::cout << item << " | ";
        }
        std::cout << "\n";
    };
    printContainer(rankRewards);
    printContainer(std::vector<int>{ 1, 2, 3 });
    printContainer(turnOrder);

    return 0;
}
