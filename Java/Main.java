import java.util.List;

public class Main {
    private static void strikeThroughInterface(Damageable target, int amount) {
        if (!target.canReceiveDamage()) {
            throw new TargetDefeatedException("цель недоступна для удара");
        }
        target.receiveDamage(amount);
    }

    public static void main(String[] args) {
        Goblin goblin = new Goblin("Гоблин", 40, 6, 4, new Loot("Кинжал", 15), new StandardAttackStrategy());
        Boss boss = new Boss("Азгор", 120, 20, "Хранитель", 2, new Loot("Руна", 500), new StandardAttackStrategy());

        try (DungeonLog log = new DungeonLog("ЛР 6 — Статический полиморфизм (Java)")) {
            System.out.println("1. Перегрузка методов findEnemy");
            List<BaseEnemy> enemies = List.of(goblin, boss);
            BaseEnemy foundByName = CombatActions.findEnemy(enemies, "Азгор");
            BaseEnemy foundById = CombatActions.findEnemy(enemies, goblin.getId());
            System.out.println("По имени: " + (foundByName != null ? foundByName : "не найден"));
            System.out.println("По ID #" + goblin.getId() + ": " + (foundById != null ? foundById : "не найден"));
            log.write("Поиск по имени и ID выполнен");

            System.out.println("\n2. Значимый класс Gold и методы вместо операторов");
            Gold baseReward = Gold.of(15);
            Gold bonusReward = Gold.of(2, 50);
            Gold totalReward = baseReward.times(2).plus(bonusReward).plus(Gold.of(0, 75));
            System.out.println("Награда (15,00 * 2 + 2,50 + 0,75) = " + totalReward);
            System.out.println("bonusReward.compareTo(baseReward) < 0: " + (bonusReward.compareTo(baseReward) < 0));
            System.out.println("baseReward.equals(Gold.of(15, 0)): " + baseReward.equals(Gold.of(15, 0)));
            log.write("Итоговая награда: " + totalReward);

            System.out.println("\n3. Аналог дружественных функций и полиморфный toString()");
            for (BaseEnemy enemy : enemies) {
                System.out.println("  " + enemy);
            }

            System.out.println("\n4. Обобщённый метод MathUtils.calculatePercent");
            System.out.println("Доля урона (Integer): " + MathUtils.calculatePercent(goblin.getDamage(), boss.getDamage()) + "%");
            System.out.println("Процент награды (Double): " + MathUtils.calculatePercent(12.5, 50.0) + "%");
            // MathUtils.calculatePercent("10", "20"); // ошибка компиляции: String не extends Number

            System.out.println("\n5. Обобщённый класс CombatRoster<T extends Damageable>");
            CombatRoster<Goblin> goblins = new CombatRoster<>("Отряд гоблинов");
            goblins.add(new Goblin("Скит", 30, 5, 6, new Loot("Кольцо", 10)));
            goblins.add(new Goblin("Зуб", 25, 4, 5, new Loot("Клык", 5)));
            strikeThroughInterface(goblins.get(0), 30);
            System.out.println(CombatActions.inspectRosterSummary(goblins));

            CombatRoster<Damageable> allTargets = new CombatRoster<>("Все цели");
            allTargets.add(new Boss("Моргот", 200, 30, "Тень", 2, new Loot("Корона", 1000)));
            allTargets.absorbAll(goblins);
            System.out.println(CombatActions.inspectRosterSummary(allTargets));
            System.out.println("В отряде гоблинов осталось: " + goblins.size());
            log.write("Объединение отрядов завершено");
        }
    }
}