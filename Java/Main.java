import java.util.HashSet;
import java.util.Set;

public class Main {
    private static String parseEnemyTag(String rawTag) {
        String result = "[Тег] ";
        int colonPos = rawTag.indexOf(':');
        if (colonPos != -1) {
            String category = rawTag.substring(0, colonPos);
            String value = rawTag.substring(colonPos + 1);
            if ("BOSS".equals(category)) {
                result += "Опасный босс -> ";
            } else {
                result += "Обычный монстр -> ";
            }
            result += value;
        } else {
            result += rawTag;
        }
        return result;
    }

    public static void main(String[] args) {
        System.out.println("1. НАСЛЕДОВАНИЕ, ПОРЯДОК КОНСТРУКТОРОВ И ПОЛИМОРФИЗМ");
        BaseEnemy[] enemies = new BaseEnemy[3];
        enemies[0] = new Goblin("Нага", 25, 4, 6, new Loot("Ржавый кинжал", 10));
        enemies[1] = new Boss("Азгор", 200, 25, "Хранитель врат", 2, new Loot("Руна огня", 1000));
        enemies[2] = enemies[1].copy();

        System.out.println("\nПолиморфный обход массива BaseEnemy[]:");
        for (BaseEnemy enemy : enemies) {
            System.out.println("  " + enemy.describe());
            System.out.println("  Расчетный урон атаки: " + enemy.calculateAttackDamage());
        }

        System.out.println("\n2. ПОВЕРХНОСТНОЕ И ГЛУБОКОЕ КОПИРОВАНИЕ");
        Loot sharedChest = new Loot("Мешочек монет", 50);
        Goblin shallowA = new Goblin("Гоблин-страж", 30, 5, 4, sharedChest);
        Goblin shallowB = new Goblin("Гоблин-напарник", 30, 5, 4, sharedChest);

        System.out.println("\n[Поверхностная модель] Меняем добычу через shallowB:");
        shallowB.getLoot().setTitle("Пустой мешочек");
        shallowB.getLoot().setGoldValue(0);
        System.out.println("  shallowA: " + shallowA.describe());
        System.out.println("  shallowB: " + shallowB.describe());

        System.out.println("\n[Глубокое копирование] Конструктор копирования new Goblin(shallowA):");
        Goblin deepCopy = new Goblin(shallowA);
        deepCopy.getLoot().setTitle("Золотой кубок");
        deepCopy.getLoot().setGoldValue(200);
        System.out.println("  Оригинал (shallowA): " + shallowA.describe());
        System.out.println("  Глубокая копия:      " + deepCopy.describe());

        System.out.println("\n3. ПЕРЕДАЧА THIS И ВЗАИМОДЕЙСТВИЕ С УРОВНЕМ");
        Room throneRoom = new Room();
        enemies[1].enterRoom(throneRoom);

        Level dungeon = new Level("Тронный зал");
        dungeon.placeEnemyInLevel(enemies[1]);
        dungeon.describe();
        dungeon.explore();

        System.out.println("\n4. СРАВНЕНИЕ ПО СОДЕРЖИМОМУ (equals и hashCode)");
        Goblin g1 = new Goblin("Разведчик", 20, 4, 5, new Loot("Клык", 5));
        Goblin g2 = new Goblin(g1);
        System.out.println("g1 == g2 (сравнение ссылок):           " + (g1 == g2));
        System.out.println("g1.equals(g2) (сравнение содержимого): " + g1.equals(g2));

        Set<BaseEnemy> uniqueEnemies = new HashSet<>();
        uniqueEnemies.add(g1);
        uniqueEnemies.add(g2);
        System.out.println("Размер HashSet после добавления g1 и g2: " + uniqueEnemies.size());

        System.out.println("\n5. РАБОТА СО СТРОКАМИ И СТАТИКА");
        System.out.println(parseEnemyTag("BOSS:Древний лич"));
        System.out.println(parseEnemyTag("MOB:Пещерный гоблин"));
        System.out.println("Всего создано врагов за сессию (BaseEnemy.getTotalCreated()): "
                + BaseEnemy.getTotalCreated());
    }
}