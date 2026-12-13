#include "base_enemy.hpp"
#include "boss.hpp"
#include "goblin.hpp"
#include "level.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <windows.h>

namespace
{

std::string ParseEnemyTag(std::string_view rawTag)
{
    std::string result{ "[Тег] " };
    const std::size_t colonPos = rawTag.find(':');

    if (colonPos != std::string_view::npos)
    {
        const std::string_view category = rawTag.substr(0, colonPos);
        const std::string_view value    = rawTag.substr(colonPos + 1);

        if (category == "BOSS")
        {
            result += "Опасный босс -> ";
        }
        else
        {
            result += "Обычный монстр -> ";
        }
        result += std::string(value);
    }
    else
    {
        result += std::string(rawTag);
    }

    return result;
}

} 

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "1. КОНСТРУКТОРЫ, ПОРЯДОК ВЫЗОВА И ВИРТУАЛЬНЫЙ ДЕСТРУКТОР\n";
    {
        auto sharedDagger = std::make_shared<Loot>("Ржавый кинжал", 10);
        std::unique_ptr<BaseEnemy> polyEnemy = std::make_unique<Goblin>("Гоблин-разведчик", 25, 4, 6, sharedDagger);
        std::cout << polyEnemy->Describe() << "\n";
        std::cout << "Уничтожение наследника через std::unique_ptr<BaseEnemy>:\n";
    }

    std::cout << "\n2. ПОВЕРХНОСТНОЕ И ГЛУБОКОЕ КОПИРОВАНИЕ\n";
    {
        auto sharedChest = std::make_shared<Loot>("Мешочек монет", 50);

        Goblin shallowA("Гоблин-страж", 30, 5, 4, sharedChest);
        Goblin shallowB("Гоблин-напарник", 30, 5, 4, sharedChest);

        std::cout << "\n[Поверхностная модель] Меняем добычу через shallowB:\n";
        shallowB.GetLoot()->SetTitle("Пустой мешочек");
        shallowB.GetLoot()->SetGoldValue(0);
        std::cout << "  shallowA: " << shallowA.Describe() << "\n";
        std::cout << "  shallowB: " << shallowB.Describe() << "\n";

        std::cout << "\n[Глубокое копирование] Создаем копию shallowA через конструктор копирования:\n";
        Goblin deepCopy{ shallowA };
        deepCopy.GetLoot()->SetTitle("Золотой кубок");
        deepCopy.GetLoot()->SetGoldValue(200);
        std::cout << "  Оригинал (shallowA): " << shallowA.Describe() << "\n";
        std::cout << "  Глубокая копия:      " << deepCopy.Describe() << "\n";

        std::cout << "\n[Перемещение] std::move(deepCopy):\n";
        Goblin movedGoblin{ std::move(deepCopy) };
        std::cout << "  Перемещенный объект: " << movedGoblin.Describe() << "\n";
    }

    std::cout << "\n3. ПРОВЕРКА THIS (САМОПРИСВАИВАНИЕ И ПЕРЕДАЧА *this)\n";
    {
        auto crown = std::make_shared<Loot>("Корона теней", 500);
        Boss boss("Друид", 150, 20, "Повелитель подземелий", 3, crown);
        boss = boss;

        Room throneRoom;
        boss.EnterRoom(throneRoom);
    }

    std::cout << "\n4. ОБРАБОТКА СТРОК (std::string)\n";
    {
        std::cout << ParseEnemyTag("BOSS:Древний лич") << "\n";
        std::cout << ParseEnemyTag("MOB:Пещерный гоблин") << "\n";
    }

    std::cout << "\n5. МАССИВ std::unique_ptr<BaseEnemy> И КЛОНИРОВАНИЕ\n";
    {
        std::unique_ptr<BaseEnemy> enemies[3];
        enemies[0] = std::make_unique<Goblin>("Нага", 20, 3, 4, std::make_shared<Loot>("Клык", 5));
        enemies[1] = std::make_unique<Boss>("Азгор", 200, 25, "Хранитель врат", 2, std::make_shared<Loot>("Руна огня", 1000));
        enemies[2] = enemies[1]->Clone();

        std::cout << "\nПолиморфный обход массива:\n";
        for (const auto& enemy : enemies)
        {
            std::cout << "  " << enemy->Describe() << "\n";
            std::cout << "  Расчетный урон атаки: " << enemy->CalculateAttackDamage() << "\n";
        }
    }

    std::cout << "\n6. СТАТИЧЕСКИЕ ЧЛЕНЫ\n";
    std::cout << "Всего создано врагов за сессию (BaseEnemy::GetTotalCreated()): "
              << BaseEnemy::GetTotalCreated() << "\n";

    return 0;
}