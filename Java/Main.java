import java.util.ArrayList;
import java.util.Arrays;
import java.util.LinkedList;
import java.util.List;
import java.util.TreeMap;
import java.util.function.Predicate;

public class Main {
    private static <T> void printAll(Iterable<T> items) {
        for (T item : items) {
            System.out.print(item + " | ");
        }
        System.out.println();
    }

    private static <T> void printAll(T[] items) {
        printAll(Arrays.asList(items));
    }

    public static void main(String[] args) {
        Goblin goblin = new Goblin("Гоблин", 40, 6, 4, new Loot("Кинжал", 15), new StandardAttackStrategy());
        Goblin skit = new Goblin("Скит", 25, 12, 6, new Loot("Кольцо", 10), new StandardAttackStrategy());
        Boss boss = new Boss("Азгор", 120, 20, "Хранитель", 2, new Loot("Руна", 500), new StandardAttackStrategy());

        try (DungeonLog log = new DungeonLog("ЛР 7 — Контейнеры, алгоритмы и лямбда-функции (Java)")) {
            List<BaseEnemy> enemies = new ArrayList<>();
            enemies.add(goblin);
            enemies.add(skit);
            enemies.add(boss);

            System.out.println("\n=== 1. Контейнеры ===");
            System.out.println("ArrayList<BaseEnemy>: " + enemies.size() + " врага");
            for (BaseEnemy enemy : enemies) {
                System.out.println("  " + enemy);
            }

            LinkedList<String> turnOrder = new LinkedList<>(List.of("Азгор", "Гоблин", "Скит"));
            int goblinIndex = turnOrder.indexOf("Гоблин");
            if (goblinIndex >= 0) {
                turnOrder.add(goblinIndex + 1, "Крыса");
                turnOrder.remove("Гоблин");
            }
            System.out.print("LinkedList очередь хода: ");
            for (String name : turnOrder) {
                System.out.print(name + " | ");
            }
            System.out.println();
            System.out.println("indexOf/contains: Крыса -> " + turnOrder.indexOf("Крыса")
                    + ", есть ли Гоблин -> " + turnOrder.contains("Гоблин"));

            TreeMap<String, Gold> bountyByName = new TreeMap<>();
            bountyByName.put("Азгор", Gold.of(50));
            bountyByName.put("Гоблин", Gold.of(15));
            bountyByName.merge("Скит", Gold.of(10), Gold::plus);
            System.out.println("TreeMap награды по имени (ключи по алфавиту):");
            for (var entry : bountyByName.entrySet()) {
                System.out.println("  " + entry.getKey() + ": " + entry.getValue());
            }
            System.out.println("  Поиск по ключу Азгор: " + bountyByName.get("Азгор"));

            Gold[] rankRewards = { Gold.of(10), Gold.of(20), Gold.of(30) };
            List<Gold> extraRewards = new ArrayList<>(List.of(Gold.of(5), Gold.of(2, 50), Gold.of(7)));
            List<Gold> firstTwoRewards = extraRewards.subList(0, 2);
            System.out.println("Массив Gold[] + subList: сумма рангов = "
                    + BattleAnalytics.totalGold(Arrays.asList(rankRewards)));
            System.out.println("List.subList: первые две доп. награды = "
                    + BattleAnalytics.totalGold(firstTwoRewards));

            System.out.println("\n=== 2. Алгоритмы и Stream API ===");
            BaseEnemy weakest = BattleAnalytics.weakest(enemies);
            BaseEnemy strongest = BattleAnalytics.strongest(enemies);
            System.out.println("min: самый слабый по HP -> " + weakest.getName()
                    + " (" + weakest.getHealth() + " HP)");
            System.out.println("max: самый опасный по атаке -> " + strongest.getName()
                    + " (" + strongest.calculateAttackDamage() + " урона)");

            BaseEnemy foundByName = CombatActions.findEnemy(enemies, "Азгор");
            BaseEnemy foundById = CombatActions.findEnemy(enemies, goblin.getId());
            System.out.println("filter + findFirst по имени: "
                    + (foundByName != null ? foundByName.getName() : "не найден"));
            System.out.println("filter + findFirst по ID #" + goblin.getId() + ": "
                    + (foundById != null ? foundById.getName() : "не найден"));
            System.out.println("anyMatch: есть раненый враг (HP < 30): "
                    + BattleAnalytics.hasWounded(enemies, 30));

            List<BaseEnemy> snapshot = new ArrayList<>(enemies);
            System.out.println("copy: снимок врагов, размер " + snapshot.size());

            List<BaseEnemy> sorted = new ArrayList<>(enemies);
            sorted.sort((left, right) -> {
                int byDamage = Integer.compare(left.getDamage(), right.getDamage());
                return byDamage != 0 ? byDamage : left.getName().compareTo(right.getName());
            });
            System.out.print("sort по урону: ");
            for (BaseEnemy enemy : sorted) {
                System.out.print(enemy.getName() + " (" + enemy.getDamage() + ") | ");
            }
            System.out.println();

            List<String> names = enemies.stream()
                    .map(BaseEnemy::getName)
                    .toList();
            System.out.println("stream.map в имена: " + names);

            skit.takeDamage(25);
            List<BaseEnemy> alive = BattleAnalytics.copyAlive(enemies);
            System.out.println("filter + toList (живые после удара по Скиту): " + alive.size());

            List<String> aliveNames = enemies.stream()
                    .filter(enemy -> enemy != null && enemy.isAlive())
                    .map(BaseEnemy::getName)
                    .toList();
            System.out.println("ленивый filter + map: " + aliveNames);

            List<BaseEnemy> removable = new ArrayList<>(enemies);
            removable.removeIf(enemy -> enemy == null || !enemy.isAlive());
            System.out.println("removeIf: осталось врагов " + removable.size());

            CombatRoster<Damageable> roster = new CombatRoster<>("Смешанный отряд");
            roster.add(new Goblin("Страж", 20, 5, 4, new Loot("Щит", 8)));
            roster.add(new Boss("Моргот", 80, 15, "Тень", 2, new Loot("Корона", 300)));
            roster.get(0).receiveDamage(20);
            System.out.println("CombatRoster.countAlive: " + roster.countAlive() + " из " + roster.size());
            roster.removeDefeated();
            System.out.println("CombatRoster.removeDefeated (removeIf): " + roster.size());

            CombatRoster<Goblin> goblinSquad = new CombatRoster<>("Отряд гоблинов");
            goblinSquad.add(new Goblin("Малый", 15, 4, 5, new Loot("Клык", 5)));
            CombatRoster<Damageable> allTargets = new CombatRoster<>("Все цели");
            allTargets.add(roster.get(0));
            allTargets.absorbAll(goblinSquad);
            System.out.println(CombatActions.inspectRosterSummary(allTargets));

            System.out.println("\n=== 3. sealed interface + record + switch ===");
            List<Reward> rewards = List.of(
                    new Reward.GoldReward(Gold.of(15)),
                    new Reward.ItemReward("Кинжал", 15),
                    new Reward.HealReward(20));
            for (Reward reward : rewards) {
                System.out.println("  " + BattleAnalytics.describeReward(reward));
            }

            System.out.println("\n=== 4. Лямбды и захват эффективно финальной переменной ===");
            int dangerThreshold = 5;
            Predicate<BaseEnemy> isDangerous =
                    enemy -> enemy != null && enemy.isAlive() && enemy.getDamage() > dangerThreshold;
            long dangerousCount = enemies.stream().filter(isDangerous).count();
            System.out.println("Захват dangerThreshold=" + dangerThreshold
                    + " (изменить после создания лямбды нельзя): врагов " + dangerousCount);
            log.write("Захват эффективно финальной переменной проверен");

            System.out.println("\n=== 5. Function<T, R> в поле ===");
            RewardPolicy policy = new RewardPolicy(defeatedCount -> Gold.of(defeatedCount * 10L));
            System.out.println("Политика 1 (3 победы): " + policy.calculate(3));
            policy.setPolicy(defeatedCount -> Gold.of(20L + defeatedCount * 5L, 50));
            System.out.println("Политика 2 (3 победы): " + policy.calculate(3));

            System.out.println("\n=== 6. Обобщённый метод вместо обобщённой лямбды ===");
            printAll(rankRewards);
            printAll(List.of(1, 2, 3));
            printAll(turnOrder);
            log.write("Все разделы ЛР 7 выполнены");
        }
    }
}
