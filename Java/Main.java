import java.util.Arrays;
import java.util.HashSet;
import java.util.Set;

public class Main {
    private static void strikeThroughInterface(Damageable target, int amount) {
        if (!target.canReceiveDamage()) {
            throw new TargetDefeatedException("цель недоступна для удара");
        }
        target.receiveDamage(amount);
    }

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
        System.out.println("1. ИНТЕРФЕЙС, НАСЛЕДОВАНИЕ И ВЫЗОВ ЧЕРЕЗ ИНТЕРФЕЙС");
        Goblin goblin = new Goblin("Нага", 30, 4, 6, new Loot("Ржавый кинжал", 10), new StandardAttackStrategy());
        Boss boss = new Boss("Азгор", 200, 25, "Хранитель врат", 2, new Loot("Руна огня", 1000), new StandardAttackStrategy());

        strikeThroughInterface(goblin, 10);
        strikeThroughInterface(boss, 25);

        System.out.println("\n2. РАННЕЕ И ПОЗДНЕЕ СВЯЗЫВАНИЕ");
        BaseEnemy polymorphicEnemy = boss;
        System.out.println("Раннее связывание:  " + BaseEnemy.staticBindingKind());
        System.out.println("Позднее связывание: " + polymorphicEnemy.describe());

        System.out.println("\n3. ПРОВЕРКА ТИПА (instanceof)");
        Object[] candidates = { goblin, boss, new Loot("Сундук", 50) };
        for (Object item : candidates) {
            if (item instanceof Damageable damageable) {
                System.out.println("  Поддерживает Damageable, можно бить: " + damageable.canReceiveDamage());
            } else {
                System.out.println("  Не поддерживает Damageable: " + item);
            }
        }

        System.out.println("\n4. СОРТИРОВКА ПО СТАНДАРТНОМУ ИНТЕРФЕЙСУ Comparable");
        BaseEnemy[] roster = {
            new Goblin("Гоблин-страж", 30, 5, 4, new Loot("Монета", 5)),
            new Goblin("Альфа-гоблин", 40, 7, 6, new Loot("Кинжал", 25)),
            boss
        };
        Arrays.sort(roster);
        for (BaseEnemy enemy : roster) {
            System.out.println("  - " + enemy.getName());
        }

        System.out.println("\n5. КОНФИГУРИРОВАНИЕ ПОВЕДЕНИЯ");
        System.out.println("До смены стратегии: " + boss.describe());
        boss.setAttackStrategy(new BerserkAttackStrategy(3));
        System.out.println("После смены стратегии: " + boss.describe());

        System.out.println("\n6. ИСКЛЮЧЕНИЯ И БЛОК finally");
        Room room = new Room();
        room.setEnemy(goblin);
        int attackAttempts = 0;
        try {
            attackAttempts++;
            room.attackEnemy(20);
            attackAttempts++;
            room.attackEnemy(10);
        } catch (TargetDefeatedException e) {
            System.out.println("[Перехвачено TargetDefeatedException] " + e.getMessage());
        } catch (InvalidCombatActionException e) {
            System.out.println("[Перехвачено InvalidCombatActionException] " + e.getMessage());
        } finally {
            System.out.println("[finally] Серия атак завершена. Попыток выполнено: " + attackAttempts);
        }

        System.out.println("\n7. СРАВНЕНИЕ equals/hashCode И СТАТИКА");
        Goblin g1 = new Goblin("Разведчик", 20, 4, 5, new Loot("Клык", 5));
        Goblin g2 = new Goblin(g1);
        Set<BaseEnemy> uniqueEnemies = new HashSet<>();
        uniqueEnemies.add(g1);
        uniqueEnemies.add(g2);
        System.out.println("g1.equals(g2): " + g1.equals(g2) + ", размер HashSet: " + uniqueEnemies.size());
        System.out.println(parseEnemyTag("BOSS:Древний лич"));
        System.out.println("Всего создано врагов за сессию: " + BaseEnemy.getTotalCreated());
    }
}