import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;
import java.util.Random;

public final class Game {
    private enum RunOutcome {
        NEXT_LEVEL,
        VICTORY,
        DEFEAT,
        QUIT
    }

    private enum CombatResult {
        WON,
        FLED,
        DIED,
        FINAL_VICTORY,
        QUIT
    }

    private static final class InputClosed extends RuntimeException {
    }

    private static final int LINE_WIDTH = 64;
    private static final long SEED_MASK = 0xFFFFFFFFL;

    private final BufferedReader reader;

    private final long baseSeed;
    private long runIndex;
    private long seed;
    private final Random rng;
    private final ItemFactory itemFactory;
    private final LevelGenerator generator;

    private Hero hero;
    private Level level;
    private int levelNumber;
    private int currentRoom;
    private int previousRoom;
    private int kills;
    private int rounds;

    public Game(long seed) {
        this.reader = new BufferedReader(new InputStreamReader(System.in, StandardCharsets.UTF_8));
        this.baseSeed = seed & SEED_MASK;
        this.runIndex = 0L;
        this.seed = resolveSeed(this.baseSeed);
        this.rng = new Random(this.seed);
        this.itemFactory = new ItemFactory(this.rng);
        this.generator = new LevelGenerator(this.rng, this.itemFactory);
        this.levelNumber = 1;
        this.currentRoom = 0;
        this.previousRoom = -1;
        this.kills = 0;
        this.rounds = 0;
    }

    private static long resolveSeed(long seed) {
        if ((seed & SEED_MASK) != 0L) {
            return seed & SEED_MASK;
        }
        long timePart = System.nanoTime();
        long randomPart = new Random().nextLong();
        long mixed = randomPart ^ timePart;
        return (mixed & 0x7fffffffL) | 1L;
    }

    public void run() {
        try {
            runMainMenu();
        } catch (InputClosed closed) {
            out(gray() + "\nВвод завершён. Выход из игры." + reset() + "\n");
        }
    }

    private void runMainMenu() {
        while (true) {
            out("\n");
            printLine('=', border());
            out(bold() + cyan() + "              ROGUE-LIKE: ПОДЗЕМЕЛЬЕ АЗГОРА\n" + reset());
            printLine('=', border());
            printMenuItem("1", "Новая игра", white());
            printMenuItem("2", "Правила и управление", white());
            printMenuItem("0", "Выход", gray());

            int choice = promptInt("Ваш выбор: ", 0, 2);
            switch (choice) {
            case 1:
                if (chooseHero()) {
                    playRun();
                }
                break;
            case 2:
                showRules();
                break;
            case 0:
                out(green() + "До свидания! Удачи в следующих подземельях." + reset() + "\n");
                return;
            default:
                break;
            }
        }
    }

    private void showRules() {
        out("\n");
        printLine('-', border());
        out(bold() + cyan() + "ПРАВИЛА И УПРАВЛЕНИЕ\n" + reset());
        printLine('-', border());
        out(white()
                + "Цель: пройти три уровня подземелья и победить финального босса Моргота.\n"
                + "Каждый уровень состоит из случайно соединённых комнат:\n"
                + reset()
                + "  " + cyan() + "[Вход]" + reset() + "         — старт уровня;\n"
                + "  " + red() + "[Бой]" + reset() + "          — противники, за победу дают золото и иногда предметы;\n"
                + "  " + yellow() + "[Сокровищница]" + reset() + " — предметы и золото (бывает заперта, нужен ключ);\n"
                + "  " + green() + "[Источник]" + reset() + "     — один раз восстанавливает 60% здоровья;\n"
                + "  " + blue() + "[Магазин]" + reset() + "      — товары за золото: зелья, свитки, ключи, оружие и артефакты;\n"
                + "  " + magenta() + "[Логово босса]" + reset() + " — после победы над боссом открывается портал дальше.\n"
                + "Золото падает с врагов и лежит в сокровищницах — тратьте его в магазине.\n\n"
                + bold() + yellow() + "Характеристики героя:\n" + reset()
                + "  Здоровье      — при 0 герой погибает, прохождение окончено;\n"
                + "  Урон          — урон одного удара (с учётом оружия и артефактов);\n"
                + "  Скорость атаки — сколько ударов герой делает за один раунд боя;\n"
                + "  Скорость бега — повышает шанс уклонения и успешного побега из боя.\n\n"
                + bold() + yellow() + "Предметы:\n" + reset()
                + "  " + yellow() + "Оружие" + reset() + "        — экипируется (активно только одно), меняет урон;\n"
                + "  " + cyan() + "Артефакты" + reset() + "     — активируются и навсегда меняют характеристики;\n"
                + "                  одинаковые артефакты за прохождение не повторяются;\n"
                + "  " + green() + "Расходники" + reset() + "    — зелье лечения (50% HP), свиток щита (+35 щита),\n"
                + "                  ключ от сокровищницы (тратится при входе в запертую комнату).\n"
                + "  Инвентарь вмещает 6 предметов; лишнее можно выбросить в меню инвентаря.\n"
                + "  Щит поглощает урон до здоровья и сохраняется между боями.\n\n"
                + bold() + yellow() + "Управление:" + reset()
                + " вводите номер пункта меню и нажимайте Enter.\n"
                + "Бой: 1 — атака, 2 — предмет/снаряжение, 3 — побег, 4 — справка, 0 — сдаться.\n"
                + "В меню комнаты: 6 — подобрать все предметы, 7 — вернуться к входу уровня.\n"
                + green() + "После победы над боссом не забудьте войти в портал (пункт 8 в меню комнаты).\n"
                + reset());
        printLine('-', border());
    }

    private boolean chooseHero() {
        out("\n");
        printLine('=', border());
        out(bold() + cyan() + "ВЫБОР ПЕРСОНАЖА\n" + reset());
        printLine('=', border());
        out(white() + "У каждого героя свои характеристики и стартовое снаряжение.\n\n" + reset());

        Hero[] candidates = {
            Hero.createWarrior(),
            Hero.createRogue(),
            Hero.createMage()
        };

        for (int i = 0; i < candidates.length; ++i) {
            Hero candidate = candidates[i];
            out("  [" + bold() + yellow() + (i + 1) + reset() + "] " + bold() + white()
                    + candidate.getName() + reset() + "\n");
            out(gray() + "      " + candidate.getDescription() + "\n" + reset());
            out(gray() + "      Здоровье: " + green() + candidate.getMaxHealth()
                    + gray() + " | Урон: " + red() + candidate.getDamage()
                    + gray() + " | Скорость бега: " + cyan() + candidate.getMoveSpeed()
                    + gray() + " | Скорость атаки: " + yellow() + candidate.getAttackSpeed()
                    + reset() + "\n");
            out(gray() + "      Уклонение: " + cyan() + candidate.getDodgeChance() + "%"
                    + gray() + " | Шанс побега: " + cyan() + candidate.getFleeChance() + "%"
                    + reset() + "\n");
            out(gray() + "      Снаряжение: " + reset());
            List<Item> items = candidate.getInventory().items();
            for (int j = 0; j < items.size(); ++j) {
                Item item = items.get(j);
                if (j > 0) {
                    out(gray() + ", " + reset());
                }
                out(itemKindColor(item.getKind()) + item.getName() + reset());
                if (item.getKind() == ItemKind.WEAPON) {
                    StatBonus bonus = item.getBonus();
                    out(yellow() + " (+" + bonus.damage + " к урону)" + reset());
                }
            }
            out("\n\n");
        }

        int choice = promptInt("Выберите персонажа (0 — назад в меню): ", 0, 3);
        if (choice == 0) {
            return false;
        }

        hero = candidates[choice - 1];
        itemFactory.reset();
        kills = 0;
        rounds = 0;

        if (baseSeed != 0L) {
            seed = (baseSeed + runIndex) & SEED_MASK;
        } else {
            seed = resolveSeed(0);
        }
        ++runIndex;
        rng.setSeed(seed);
        return true;
    }

    private void playRun() {
        if (hero == null) {
            return;
        }

        out("\n");
        printLine('*', green());
        out(bold() + green() + "НОВОЕ ПРОХОЖДЕНИЕ\n" + reset());
        out(gray() + "Герой: " + bold() + white() + hero.getName()
                + reset() + gray() + " | Сид генерации: " + cyan() + seed
                + reset() + "\n");
        printLine('*', green());

        levelNumber = 1;
        enterLevel(levelNumber);

        while (true) {
            RunOutcome outcome = exploreCurrentLevel();
            if (outcome == RunOutcome.NEXT_LEVEL) {
                ++levelNumber;
                enterLevel(levelNumber);
                continue;
            }
            if (outcome == RunOutcome.VICTORY) {
                showVictory();
                break;
            }
            if (outcome == RunOutcome.DEFEAT) {
                showDefeat();
                break;
            }
            out(gray() + "\nВы покидаете прохождение и возвращаетесь в главное меню." + reset() + "\n");
            break;
        }

        level = null;
        hero = null;
    }

    private void enterLevel(int levelNumber) {
        this.levelNumber = levelNumber;
        level = generator.generate(levelNumber);
        currentRoom = level.getStartRoom();
        previousRoom = -1;

        Room start = level.getRoom(currentRoom);
        start.markVisited();
        start.setCleared(true);

        out("\n");
        printLine('=', border());
        out(bold() + cyan() + "УРОВЕНЬ " + levelNumber + "/" + LevelGenerator.getTotalLevels()
                + ": " + level.getName() + "\n" + reset());
        printLine('=', border());
        out(white() + LevelGenerator.getLevelIntro(levelNumber) + "\n\n" + reset());
        out(bold() + yellow() + "Цель уровня: " + reset() + red() + "победить босса — "
                + level.getBossName() + ".\n" + reset());
        out(gray() + "Комнат на уровне: " + cyan() + level.getRoomCount()
                + gray() + ". Портал на следующий уровень откроется после победы над боссом.\n"
                + reset());
    }

    private boolean isPortalAvailable(Room room) {
        return room.getType() == RoomType.BOSS
                && room.isCleared()
                && !room.hasLivingEnemies()
                && levelNumber < LevelGenerator.getTotalLevels();
    }

    private void showHudLine() {
        out(cyan() + "Герой: " + bold() + white() + hero.getName()
                + reset() + " " + healthBar(hero.getHealth(), hero.getMaxHealth())
                + gray() + " HP " + healthColor(hero.getHealth(), hero.getMaxHealth())
                + hero.getHealth() + gray() + "/" + hero.getMaxHealth()
                + gray() + " | " + cyan() + "Щит " + hero.getShield()
                + gray() + " | " + yellow() + "Урон " + hero.getDamage()
                + " (x" + hero.getAttackSpeed() + ")"
                + gray() + " | " + cyan() + "Бег " + hero.getMoveSpeed()
                + gray() + " | " + yellow() + "Золото " + goldToString(hero.getGold())
                + gray() + " | " + white() + "Инвентарь " + hero.getInventory().size()
                + "/" + hero.getInventory().getCapacity()
                + reset() + "\n");
    }

    private void printInventory() {
        Inventory inventory = hero.getInventory();
        out(bold() + cyan() + "Инвентарь (" + inventory.size() + "/"
                + inventory.getCapacity() + "):" + reset() + "\n");
        if (inventory.isEmpty()) {
            out(gray() + "  (пусто)" + reset() + "\n");
            return;
        }
        List<Item> items = inventory.items();
        for (int i = 0; i < items.size(); ++i) {
            Item item = items.get(i);
            out("  " + bold() + yellow() + "[" + (i + 1) + "]" + reset()
                    + " " + paint(item.describe(), itemKindColor(item.getKind()), item.isInUse()) + "\n");
        }
    }

    private void showExits(Room room) {
        List<Integer> neighbors = room.getNeighbors();
        if (neighbors.isEmpty()) {
            out(gray() + "Выходов нет." + reset() + "\n");
            return;
        }
        out(bold() + cyan() + "Выходы: " + reset());
        for (int i = 0; i < neighbors.size(); ++i) {
            int index = neighbors.get(i);
            Room next = level.getRoom(index);
            if (i > 0) {
                out(gray() + " | " + reset());
            }
            String status = roomStatusLabel(next);
            out(yellow() + "[" + (i + 1) + "]" + reset()
                    + " Комната " + bold() + white() + (index + 1) + reset()
                    + " «" + bold() + white() + next.getName() + reset()
                    + "» " + roomTypeColor(next.getType()) + "[" + next.getType().getLabel() + "]"
                    + reset() + " — " + roomStatusColor(status) + status + reset());
        }
        out("\n");
    }

    private void showRoomStatus(Room room) {
        out("\n");
        printLine('-', border());
        out(bold() + cyan() + "Комната " + (currentRoom + 1) + "/"
                + level.getRoomCount() + ": " + room.getName() + reset()
                + " " + roomTypeColor(room.getType()) + "[" + room.getType().getLabel() + "]"
                + reset() + "\n");
        out(gray() + "Осмотр: " + white() + room.getDescription()
                + reset() + "\n");

        if (room.getType() == RoomType.BOSS) {
            if (room.hasLivingEnemies()) {
                out(bold() + red() + "Здесь ждёт босс: " + level.getBossName()
                        + "." + reset() + "\n");
            } else if (isPortalAvailable(room)) {
                out(bold() + green()
                        + "Босс повержен. В центре комнаты мерцает портал на следующий уровень."
                        + reset() + "\n");
            }
        }

        List<Item> items = room.getItems();
        if (!items.isEmpty()) {
            out(bold() + yellow() + "Предметы в комнате: " + reset());
            for (int i = 0; i < items.size(); ++i) {
                if (i > 0) {
                    out(gray() + "; " + reset());
                }
                Item item = items.get(i);
                out(yellow() + "[" + (i + 1) + "]" + reset() + " "
                        + itemKindColor(item.getKind()) + item.getName() + reset());
            }
            out("\n");
        }

        if (room.getType() == RoomType.SHOP) {
            List<ShopOffer> offers = room.getShopOffers();
            if (offers.isEmpty()) {
                out(gray() + "Полки магазина пусты — все товары раскуплены." + reset() + "\n");
            } else {
                out(bold() + yellow() + "Товары в магазине: " + reset());
                for (int i = 0; i < offers.size(); ++i) {
                    ShopOffer offer = offers.get(i);
                    if (i > 0) {
                        out(gray() + "; " + reset());
                    }
                    out(yellow() + "[" + (i + 1) + "]" + reset() + " "
                            + itemKindColor(offer.item().getKind()) + offer.item().getName()
                            + reset() + gray() + " (" + yellow()
                            + goldToString(offer.price()) + gray() + ")" + reset());
                }
                out("\n");
            }
        }

        out(gray() + "Уровень " + levelNumber + "/" + LevelGenerator.getTotalLevels()
                + " «" + cyan() + level.getName() + gray() + "» | Цель: победить "
                + red() + level.getBossName() + gray() + "." + reset() + "\n");
        showExits(room);
        showHudLine();
    }

    private void showRoomDetails(Room room) {
        out("\n");
        printLine('-', border());
        out(bold() + cyan() + "Комната " + (currentRoom + 1) + "/"
                + level.getRoomCount() + ": " + room.getName() + reset()
                + " " + roomTypeColor(room.getType()) + "[" + room.getType().getLabel() + "]"
                + reset() + "\n");
        out(white() + room.getDescription() + reset() + "\n");

        if (room.getType() == RoomType.SHRINE) {
            out((room.isCleared() ? green() : cyan())
                    + (room.isCleared() ? "Источник уже иссяк." : "Источник ещё полон сил.")
                    + reset() + "\n");
        }
        if (room.getType() == RoomType.BOSS) {
            out(bold() + magenta() + "Босс: " + level.getBossName()
                    + (room.hasLivingEnemies() ? " (ещё жив)" : " (повержен)") + "."
                    + reset() + "\n");
        }

        List<BaseEnemy> enemies = room.getEnemies();
        if (!enemies.isEmpty()) {
            out(bold() + red() + "Противники:\n" + reset());
            for (BaseEnemy enemy : enemies) {
                boolean alive = enemy.isAlive();
                boolean boss = enemy instanceof Boss;
                out("  - " + paint(formatEnemyLine(enemy),
                        boss ? magenta() : red(),
                        boss || !alive)
                        + (alive ? "" : " [повержен]") + "\n");
            }
        }

        List<Item> items = room.getItems();
        if (!items.isEmpty()) {
            out(bold() + yellow() + "Предметы в комнате:\n" + reset());
            for (int i = 0; i < items.size(); ++i) {
                Item item = items.get(i);
                out("  " + yellow() + "[" + (i + 1) + "]" + reset() + " "
                        + itemKindColor(item.getKind()) + item.describe() + reset() + "\n");
            }
        } else if (room.getType() == RoomType.TREASURE || room.getType() == RoomType.COMBAT) {
            out(gray() + "Предметов в комнате нет." + reset() + "\n");
        }

        if (room.getType() == RoomType.SHOP) {
            List<ShopOffer> offers = room.getShopOffers();
            if (offers.isEmpty()) {
                out(gray() + "Полки магазина пусты — все товары раскуплены." + reset() + "\n");
            } else {
                out(bold() + yellow() + "Товары в магазине:\n" + reset());
                for (int i = 0; i < offers.size(); ++i) {
                    ShopOffer offer = offers.get(i);
                    out("  " + yellow() + "[" + (i + 1) + "]" + reset() + " "
                            + itemKindColor(offer.item().getKind()) + offer.item().describe()
                            + reset() + " — " + bold() + yellow()
                            + goldToString(offer.price()) + reset() + "\n");
                }
            }
        }

        showExits(room);
    }

    private void showCharacterSheet() {
        out("\n");
        printLine('-', border());
        out(bold() + cyan() + "ПЕРСОНАЖ: " + hero.getName()
                + " (" + Hero.classTitle(hero.getHeroClass()) + ")" + reset() + "\n");
        out(gray() + hero.getDescription() + reset() + "\n");
        out(bold() + green() + "  Здоровье: " + hero.getHealth() + "/"
                + hero.getMaxHealth() + reset() + " " + healthBar(hero.getHealth(), hero.getMaxHealth())
                + cyan() + " | Щит: " + hero.getShield() + reset() + "\n");
        out(yellow() + "  Урон: " + hero.getDamage()
                + gray() + " | Ударов за раунд: " + yellow() + hero.getAttackSpeed()
                + gray() + " | Вампиризм: " + magenta() + hero.getLifestealPercent()
                + "%" + reset() + "\n");
        out(cyan() + "  Скорость бега: " + hero.getMoveSpeed()
                + gray() + " (уклонение " + cyan() + hero.getDodgeChance() + "%"
                + gray() + ", побег " + cyan() + hero.getFleeChance() + "%"
                + gray() + ")" + reset() + "\n");
        out(gray() + "  Золото: " + yellow() + goldToString(hero.getGold())
                + reset() + "\n");
        out(gray() + "  Пределы характеристик: HP до " + Hero.MAX_HEALTH_CAP
                + ", урон до " + Hero.DAMAGE_CAP
                + ", бег до " + Hero.MOVE_SPEED_CAP
                + ", скорость атаки до " + Hero.ATTACK_SPEED_CAP + reset() + "\n");
        printInventory();

        out(bold() + cyan() + "Активные предметы: " + reset());
        boolean anyActive = false;
        for (Item item : hero.getInventory().items()) {
            if (item != null && item.isInUse()) {
                if (anyActive) {
                    out(gray() + ", " + reset());
                }
                out(itemKindColor(item.getKind()) + item.getName() + reset());
                anyActive = true;
            }
        }
        if (!anyActive) {
            out(gray() + "нет" + reset());
        }
        out("\n");
        printLine('-', border());
    }

    private void showEnemies(List<BaseEnemy> enemies) {
        out(bold() + red() + "Противники:\n" + reset());
        for (int i = 0; i < enemies.size(); ++i) {
            BaseEnemy enemy = enemies.get(i);
            boolean boss = enemy instanceof Boss;
            boolean enraged = boss && ((Boss) enemy).isEnraged();
            out("  " + bold() + yellow() + "[" + (i + 1) + "]" + reset()
                    + " " + paint(formatEnemyLine(enemy),
                            enraged ? red() : (boss ? magenta() : red()),
                            true) + "\n");
        }
    }

    private int chooseTarget(List<BaseEnemy> enemies) {
        out(bold() + yellow() + "Выберите цель:\n" + reset());
        for (int i = 0; i < enemies.size(); ++i) {
            BaseEnemy enemy = enemies.get(i);
            out("  " + yellow() + (i + 1) + "." + reset() + " "
                    + white() + enemy.getName() + reset()
                    + " " + healthBar(enemy.getHealth(), enemy.getMaxHealth())
                    + gray() + " (HP " + healthColor(enemy.getHealth(), enemy.getMaxHealth())
                    + enemy.getHealth() + gray() + "/" + enemy.getMaxHealth() + ")"
                    + reset() + "\n");
        }
        return promptInt("Цель (0 — отмена): ", 0, enemies.size());
    }

    private boolean useInventoryItem(int index) {
        Item item = hero.getItem(index);
        if (item == null) {
            return false;
        }

        String kindColor = itemKindColor(item.getKind());
        if (item.getKind() == ItemKind.WEAPON) {
            if (item.isInUse()) {
                out(gray() + "Это оружие уже экипировано." + reset() + "\n");
                return false;
            }
            String oldWeaponName = "";
            for (Item owned : hero.getInventory().items()) {
                if (owned != null && owned.getKind() == ItemKind.WEAPON && owned.isInUse()) {
                    oldWeaponName = owned.getName();
                    break;
                }
            }
            if (hero.equipWeapon(index)) {
                if (!oldWeaponName.isEmpty()) {
                    out(gray() + "Снято оружие: " + yellow() + oldWeaponName
                            + gray() + ". " + reset());
                }
                out(green() + "Экипировано оружие: " + bold() + kindColor
                        + item.getName() + reset() + green() + ". Урон героя теперь "
                        + bold() + yellow() + hero.getDamage() + reset()
                        + green() + "." + reset() + "\n");
                return true;
            }
            return false;
        }

        if (item.getKind() == ItemKind.ARTIFACT) {
            if (item.isInUse()) {
                out(gray() + "Этот артефакт уже активирован." + reset() + "\n");
                return false;
            }
            if (hero.activateArtifact(index)) {
                out(bold() + cyan() + "Артефакт активирован: " + reset()
                        + kindColor + item.describe() + reset() + "\n");
                out(cyan() + "  Теперь: HP " + green() + hero.getHealth() + "/"
                        + hero.getMaxHealth() + cyan() + ", урон " + yellow()
                        + hero.getDamage() + cyan() + ", скорость бега " + white()
                        + hero.getMoveSpeed() + cyan() + ", скорость атаки " + white()
                        + hero.getAttackSpeed() + cyan() + ", вампиризм " + magenta()
                        + hero.getLifestealPercent() + "%" + reset() + ".\n");
                if (hero.getShieldAtCombatStart() > 0) {
                    out(cyan() + "  В начале каждого боя герой будет получать "
                            + bold() + hero.getShieldAtCombatStart() + " щита."
                            + reset() + "\n");
                }
                return true;
            }
            return false;
        }

        Consumable consumable = (Consumable) item;
        switch (consumable.getEffect()) {
        case HEAL: {
            if (hero.getHealth() >= hero.getMaxHealth()) {
                out(gray() + "Здоровье уже максимальное — зелье не потрачено."
                        + reset() + "\n");
                return false;
            }
            int power = consumable.getPower();
            int healed = hero.healByPercent(power);
            String itemName = consumable.getName();
            hero.removeConsumedItem(index);
            out(green() + "Вы используете «" + bold() + green() + itemName
                    + reset() + green() + "» и восстанавливаете " + bold()
                    + healed + " HP" + reset() + green() + ". HP: " + hero.getHealth()
                    + "/" + hero.getMaxHealth() + "." + reset() + "\n");
            return true;
        }
        case SHIELD: {
            int power = consumable.getPower();
            String itemName = consumable.getName();
            hero.addShield(power);
            hero.removeConsumedItem(index);
            out(cyan() + "Вы читаете «" + bold() + cyan() + itemName
                    + reset() + cyan() + "»: щит увеличен на " + bold() + power
                    + reset() + cyan() + ". Текущий щит: " + bold()
                    + hero.getShield() + reset() + cyan() + "." + reset() + "\n");
            return true;
        }
        case KEY:
            out(gray() + "Ключ используется автоматически при входе в запертую сокровищницу."
                    + reset() + "\n");
            return false;
        }
        return false;
    }

    private void dropItemFromInventory(int index) {
        Item item = hero.getItem(index);
        if (item == null) {
            return;
        }
        String itemName = item.getName();
        boolean wasActive = item.isInUse();
        if (hero.discardItem(index)) {
            out(gray() + "Предмет «" + bold() + white() + itemName
                    + reset() + gray() + "» выброшен навсегда." + reset() + "\n");
            if (wasActive) {
                out(cyan() + "Активные эффекты пересчитаны: HP " + green()
                        + hero.getHealth() + "/" + hero.getMaxHealth()
                        + cyan() + ", урон " + yellow() + hero.getDamage()
                        + cyan() + ", скорость бега " + white() + hero.getMoveSpeed()
                        + cyan() + ", скорость атаки " + white() + hero.getAttackSpeed()
                        + reset() + ".\n");
            }
        }
    }

    private void inventoryMenu() {
        while (true) {
            out("\n");
            printLine('-', border());
            out(bold() + cyan() + "ИНВЕНТАРЬ И СНАРЯЖЕНИЕ\n" + reset());
            printInventory();
            int size = hero.getInventory().size();
            if (size == 0) {
                return;
            }

            int choice = promptInt("Выберите предмет для действия (0 — назад): ", 0, size);
            if (choice == 0) {
                return;
            }
            int index = choice - 1;
            Item item = hero.getItem(index);
            if (item == null) {
                continue;
            }

            out("\n" + itemKindColor(item.getKind()) + item.describe() + reset() + "\n");
            printMenuItem("1", item.getActionName(), green());
            if (item.isInUse()) {
                out(gray() + "     (уже используется)" + reset() + "\n");
            }
            printMenuItem("2", "Выбросить предмет", red());
            printMenuItem("0", "Назад", gray());

            int action = promptInt("Действие: ", 0, 2);
            if (action == 0) {
                continue;
            }
            if (action == 1) {
                useInventoryItem(index);
            } else {
                String itemName = item.getName();
                if (promptConfirm("Выбросить «" + itemName + "» навсегда?")) {
                    dropItemFromInventory(index);
                }
            }
        }
    }

    private void pickUpMenu() {
        Room room = level.getRoom(currentRoom);
        List<Item> items = room.getItems();
        if (items.isEmpty()) {
            out(gray() + "\nВ комнате нет предметов для подбора." + reset() + "\n");
            return;
        }

        out("\n" + bold() + yellow() + "Предметы в комнате:\n" + reset());
        for (int i = 0; i < items.size(); ++i) {
            Item item = items.get(i);
            out("  " + yellow() + "[" + (i + 1) + "]" + reset() + " "
                    + itemKindColor(item.getKind()) + item.describe() + reset() + "\n");
        }
        int choice = promptInt("Что подобрать? (0 — отмена): ", 0, items.size());
        if (choice == 0) {
            return;
        }
        int index = choice - 1;
        Item item = room.getItem(index);
        if (item == null) {
            return;
        }

        if (hero.getInventory().isFull()) {
            out(red() + "Инвентарь заполнен (" + hero.getInventory().size() + "/"
                    + hero.getInventory().getCapacity()
                    + "). Подобрать предмет нельзя — освободите место в инвентаре." + reset() + "\n");
            return;
        }

        if (hero.pickUp(item)) {
            room.removeItemAt(index);
            out(green() + "Подобран предмет: " + reset()
                    + itemKindColor(item.getKind()) + item.describe() + reset() + "\n");
            if (item.getKind() == ItemKind.ARTIFACT) {
                out(cyan()
                        + "  Артефакт лежит в инвентаре — активируйте его в меню «Инвентарь и снаряжение»."
                        + reset() + "\n");
            } else if (item.getKind() == ItemKind.WEAPON) {
                out(cyan() + "  Оружие можно экипировать в меню «Инвентарь и снаряжение»."
                        + reset() + "\n");
            } else {
                out(cyan()
                        + "  Расходник можно использовать в меню «Инвентарь и снаряжение» или прямо в бою."
                        + reset() + "\n");
            }
        }
    }

    private int pickUpAllItems() {
        Room room = level.getRoom(currentRoom);
        if (room.getItems().isEmpty()) {
            out(gray() + "В комнате нет предметов для подбора." + reset() + "\n");
            return 0;
        }

        int picked = 0;
        int artifacts = 0;
        int weapons = 0;
        int consumables = 0;
        while (!room.getItems().isEmpty() && !hero.getInventory().isFull()) {
            Item item = room.getItem(0);
            if (item == null || !hero.pickUp(item)) {
                break;
            }
            room.removeItemAt(0);
            ++picked;
            switch (item.getKind()) {
            case ARTIFACT:
                ++artifacts;
                break;
            case WEAPON:
                ++weapons;
                break;
            case CONSUMABLE:
                ++consumables;
                break;
            }
            out(green() + "Подобран предмет: " + reset()
                    + itemKindColor(item.getKind()) + item.describe() + reset() + "\n");
        }

        if (picked == 0) {
            out(red() + "Инвентарь заполнен (" + hero.getInventory().size() + "/"
                    + hero.getInventory().getCapacity()
                    + "). Подобрать предметы нельзя — освободите место в инвентаре." + reset() + "\n");
            return 0;
        }

        out(bold() + green() + "Подобрано предметов: " + picked + "."
                + reset() + "\n");
        if (artifacts > 0) {
            out(cyan()
                    + "  Артефакты лежат в инвентаре — активируйте их в меню «Инвентарь и снаряжение»."
                    + reset() + "\n");
        }
        if (weapons > 0) {
            out(cyan() + "  Оружие можно экипировать в меню «Инвентарь и снаряжение»."
                    + reset() + "\n");
        }
        if (consumables > 0) {
            out(cyan()
                    + "  Расходники можно использовать в меню «Инвентарь и снаряжение» или прямо в бою."
                    + reset() + "\n");
        }
        if (!room.getItems().isEmpty()) {
            out(red() + "Инвентарь заполнен (" + hero.getInventory().size() + "/"
                    + hero.getInventory().getCapacity() + "). В комнате осталось предметов: "
                    + room.getItems().size() + "." + reset() + "\n");
        }
        return picked;
    }

    private void shopMenu() {
        while (true) {
            Room room = level.getRoom(currentRoom);
            out("\n");
            printLine('-', border());
            out(bold() + blue() + "МАГАЗИН" + reset() + " — "
                    + white() + room.getName() + reset() + "\n");
            out(gray() + "Золото в кошельке: " + bold() + yellow()
                    + goldToString(hero.getGold()) + reset() + "\n");

            List<ShopOffer> offers = room.getShopOffers();
            if (offers.isEmpty()) {
                out(gray() + "Все товары раскуплены. Торговец провожает вас взглядом."
                        + reset() + "\n");
                return;
            }

            out(bold() + yellow() + "Товары:\n" + reset());
            for (int i = 0; i < offers.size(); ++i) {
                ShopOffer offer = offers.get(i);
                out("  " + bold() + yellow() + "[" + (i + 1) + "]" + reset()
                        + " " + itemKindColor(offer.item().getKind()) + offer.item().describe()
                        + reset() + " — " + bold() + yellow()
                        + goldToString(offer.price()) + reset() + "\n");
            }
            printMenuItem("0", "Уйти из магазина", gray());

            int choice = promptInt("Что купить? (0 — уйти): ", 0, offers.size());
            if (choice == 0) {
                out(gray() + "Вы покидаете прилавок." + reset() + "\n");
                return;
            }
            int index = choice - 1;
            Item item = room.getShopOfferItem(index);
            if (item == null) {
                continue;
            }
            Gold price = room.getShopOffers().get(index).price();
            if (hero.getInventory().isFull()) {
                out(red() + "Инвентарь заполнен (" + hero.getInventory().size() + "/"
                        + hero.getInventory().getCapacity()
                        + "). Покупка невозможна — освободите место в инвентаре." + reset() + "\n");
                continue;
            }
            if (!hero.canAfford(price)) {
                Gold missing = price.minus(hero.getGold());
                out(red() + "Недостаточно золота: нужно " + goldToString(price) + ", у вас "
                        + goldToString(hero.getGold()) + " (не хватает " + goldToString(missing) + ")."
                        + reset() + "\n");
                continue;
            }
            if (!hero.pickUp(item)) {
                out(red() + "Покупка не удалась." + reset() + "\n");
                continue;
            }
            hero.trySpendGold(price);
            room.removeShopOfferAt(index);
            out(bold() + green() + "Куплено: " + reset()
                    + itemKindColor(item.getKind()) + item.describe() + reset() + gray()
                    + " Цена: " + bold() + yellow() + goldToString(price) + reset()
                    + gray() + "." + reset() + "\n");
            out(gray() + "Осталось золота: " + yellow()
                    + goldToString(hero.getGold()) + reset() + "\n");
            if (item.getKind() == ItemKind.ARTIFACT) {
                out(cyan()
                        + "  Артефакт лежит в инвентаре — активируйте его в меню «Инвентарь и снаряжение»."
                        + reset() + "\n");
            } else if (item.getKind() == ItemKind.WEAPON) {
                out(cyan() + "  Оружие можно экипировать в меню «Инвентарь и снаряжение»."
                        + reset() + "\n");
            } else {
                out(cyan()
                        + "  Расходник можно использовать в меню «Инвентарь и снаряжение» или прямо в бою."
                        + reset() + "\n");
            }
        }
    }

    private void moveMenu() {
        Room room = level.getRoom(currentRoom);
        List<Integer> neighbors = room.getNeighbors();
        if (neighbors.isEmpty()) {
            out(gray() + "\nИз этой комнаты нет выходов." + reset() + "\n");
            return;
        }

        out("\n" + bold() + yellow() + "Куда идти?" + reset() + "\n");
        for (int i = 0; i < neighbors.size(); ++i) {
            int index = neighbors.get(i);
            Room next = level.getRoom(index);
            String status = roomStatusLabel(next);
            out("  " + bold() + yellow() + (i + 1) + "." + reset()
                    + " Комната " + bold() + white() + (index + 1) + reset()
                    + " «" + bold() + white() + next.getName() + reset()
                    + "» " + roomTypeColor(next.getType()) + "[" + next.getType().getLabel() + "]"
                    + reset() + " — " + roomStatusColor(status) + status + reset() + "\n");
        }

        int choice = promptInt("Выберите выход (0 — остаться): ", 0, neighbors.size());
        if (choice == 0) {
            return;
        }
        moveToRoom(neighbors.get(choice - 1));
    }

    private boolean moveToRoom(int roomIndex) {
        if (!level.isValidRoom(roomIndex)) {
            return false;
        }
        Room room = level.getRoom(roomIndex);

        boolean unlockedNow = false;
        if (room.isLocked()) {
            if (!hero.hasKey()) {
                out(bold() + red() + "\nДверь в комнату «" + room.getName()
                        + "» заперта. Нужен ключ от сокровищницы." + reset() + "\n");
                return false;
            }
            hero.consumeKey();
            room.setLocked(false);
            room.setName("Богатая сокровищница");
            room.setDescription("За тяжёлой дверью скрыта богатая сокровищница: сундуки, оружие и древние реликвии.");
            unlockedNow = true;
            out(bold() + yellow() + "\nВы отпираете дверь ключом. Ключ от сокровищницы потрачен."
                    + reset() + "\n");
        }

        int oldRoom = currentRoom;
        previousRoom = oldRoom;
        currentRoom = roomIndex;

        if (!room.isVisited()) {
            room.markVisited();
            out(bold() + cyan() + "\nВы входите в комнату «" + room.getName()
                    + "» " + reset() + roomTypeColor(room.getType()) + "["
                    + room.getType().getLabel() + "]" + reset() + ".\n");
            if (unlockedNow) {
                out(yellow() + "За тяжёлой дверью оказывается богатая сокровищница."
                        + reset() + "\n");
            } else {
                out(white() + room.getDescription() + reset() + "\n");
            }

            if (room.getType() == RoomType.SHRINE) {
                int healed = hero.healByPercent(60);
                room.setCleared(true);
                if (healed > 0) {
                    out(bold() + green() + "Целебный источник восстанавливает " + healed
                            + " HP" + reset() + green() + ". HP: " + hero.getHealth()
                            + "/" + hero.getMaxHealth() + "." + reset() + "\n");
                } else {
                    out(gray() + "Здоровье уже полное — источник иссякает впустую."
                            + reset() + "\n");
                }
            }

            if (room.hasGold()) {
                Gold found = room.getGold();
                hero.addGold(found);
                room.clearGold();
                out(bold() + yellow() + "Вы находите " + found + reset() + "\n");
            }
        } else {
            out(gray() + "\nВы возвращаетесь в комнату «" + white() + room.getName()
                    + gray() + "»." + reset() + "\n");
        }

        if (room.hasLivingEnemies()) {
            out(bold() + red() + "В комнате враги (" + room.countLivingEnemies()
                    + ")! Приготовьтесь к бою." + reset() + "\n");
        }
        return true;
    }

    private RunOutcome exploreCurrentLevel() {
        while (true) {
            Room room = level.getRoom(currentRoom);

            if (room.hasLivingEnemies()) {
                CombatResult result = runCombat(room);
                if (result == CombatResult.DIED) {
                    return RunOutcome.DEFEAT;
                }
                if (result == CombatResult.FINAL_VICTORY) {
                    return RunOutcome.VICTORY;
                }
                if (result == CombatResult.QUIT) {
                    return RunOutcome.QUIT;
                }
                if (result == CombatResult.WON) {
                    room.setCleared(true);
                }

                continue;
            }

            showRoomStatus(room);
            boolean portal = isPortalAvailable(room);
            boolean isShop = room.getType() == RoomType.SHOP;
            out(bold() + yellow() + "Действия:" + reset() + "\n");
            printMenuItem("1", "Перейти в соседнюю комнату", white());
            printMenuItem("2", "Осмотреть комнату", white());
            if (isShop) {
                printMenuItem("3", "Магазин (купить товар)", yellow());
            } else {
                printMenuItem("3", "Подобрать предмет", white());
            }
            printMenuItem("4", "Инвентарь и снаряжение", white());
            printMenuItem("5", "Характеристики персонажа", white());
            printMenuItem("6", "Подобрать все предметы", white());
            printMenuItem("7", "Вернуться к входу уровня", white());
            if (portal) {
                out("  " + bold() + yellow() + "8" + reset()
                        + ". " + bold() + green() + "Войти в портал (уровень "
                        + (levelNumber + 1) + ")" + reset() + "\n");
            }
            printMenuItem("0", "Выйти в главное меню (сдаться)", gray());

            int choice = promptInt("Ваш выбор: ", 0, portal ? 8 : 7);
            switch (choice) {
            case 1:
                moveMenu();
                break;
            case 2:
                showRoomDetails(room);
                break;
            case 3:
                if (isShop) {
                    shopMenu();
                } else {
                    pickUpMenu();
                }
                break;
            case 4:
                inventoryMenu();
                break;
            case 5:
                showCharacterSheet();
                break;
            case 6:
                if (isShop) {
                    out(gray()
                            + "В магазине товары продаются за золото — откройте магазин (пункт 3)."
                            + reset() + "\n");
                } else {
                    pickUpAllItems();
                }
                break;
            case 7:
                if (currentRoom == level.getStartRoom()) {
                    out(gray() + "Вы уже находитесь у входа на уровень." + reset()
                            + "\n");
                } else {
                    moveToRoom(level.getStartRoom());
                }
                break;
            case 8:
                if (portal) {
                    return RunOutcome.NEXT_LEVEL;
                }
                break;
            case 0:
                if (promptConfirm("Покинуть прохождение? Прогресс не сохраняется.")) {
                    return RunOutcome.QUIT;
                }
                break;
            default:
                break;
            }
        }
    }

    private boolean combatItemMenu() {
        out("\n");
        printInventory();
        int size = hero.getInventory().size();
        if (size == 0) {
            out(gray() + "Инвентарь пуст." + reset() + "\n");
            return false;
        }

        int choice = promptInt("Выберите предмет (0 — назад): ", 0, size);
        if (choice == 0) {
            return false;
        }
        int index = choice - 1;
        Item item = hero.getItem(index);
        if (item == null) {
            return false;
        }

        out("\n" + itemKindColor(item.getKind()) + item.describe() + reset() + "\n");
        printMenuItem("1", item.getActionName(), green());
        if (item.isInUse()) {
            out(gray() + "     (уже используется)" + reset() + "\n");
        }
        printMenuItem("0", "Назад", gray());

        int action = promptInt("Действие: ", 0, 1);
        if (action == 0) {
            return false;
        }
        return useInventoryItem(index);
    }

    private void performPlayerAttack(Room room, BaseEnemy target) {
        int strikes = Math.max(1, hero.getAttackSpeed());

        for (int strike = 0; strike < strikes; ++strike) {
            if (target == null || !target.isAlive()) {
                List<BaseEnemy> living = room.getLivingEnemies();
                if (living.isEmpty()) {
                    break;
                }
                target = living.get(0);
                out(bold() + cyan() + "  Следующий удар обрушивается на "
                        + target.getName() + "!" + reset() + "\n");
            }

            int rawDamage = Math.max(1, hero.getDamage());
            int finalDamage = Math.max(1, target.mitigateDamage(rawDamage));
            target.takeDamage(rawDamage);

            out("  " + bold() + cyan() + "Удар " + (strike + 1) + "/" + strikes
                    + reset() + ": " + bold() + white() + target.getName()
                    + reset() + " получает " + bold() + red() + finalDamage
                    + " урона" + reset());
            if (finalDamage < rawDamage) {
                out(gray() + " (броня поглотила " + (rawDamage - finalDamage) + ")"
                        + reset());
            }
            out(". HP: " + bold() + healthColor(target.getHealth(), target.getMaxHealth())
                    + target.getHealth() + gray() + "/" + target.getMaxHealth() + reset()
                    + ".\n");

            if (hero.getLifestealPercent() > 0) {
                int healAmount = Math.max(1, finalDamage * hero.getLifestealPercent() / 100);
                int healed = hero.heal(healAmount);
                if (healed > 0) {
                    out(green() + "  Вампиризм: восстановлено " + bold() + healed
                            + " HP" + reset() + green() + "." + reset() + "\n");
                }
            }

            if (target.isAlive()) {
                continue;
            }

            out(bold() + green() + "  " + target.getName() + " повержен!"
                    + reset() + "\n");
            ++kills;

            Loot loot = target.getLoot();
            if (loot != null) {
                Gold gold = new Gold(loot.getGoldValue());
                hero.addGold(gold);
                out(yellow() + "  Добыча («" + loot.getTitle() + "»): +" + gold
                        + reset() + "\n");
            }

            boolean isBoss = target instanceof Boss;
            if (isBoss) {
                Item trophy = itemFactory.createBossTrophy(levelNumber);
                if (trophy != null) {
                    out(bold() + magenta() + "  Босс оставил трофей: " + reset()
                            + itemKindColor(trophy.getKind()) + trophy.describe() + reset() + "\n");
                    out(yellow() + "  Трофей лежит в комнате — не забудьте подобрать его."
                            + reset() + "\n");
                    room.addItem(trophy);
                }
            } else {
                int roll = rng.nextInt(100);
                if (roll < 25) {
                    Item drop = itemFactory.createConsumable(true);
                    if (drop != null) {
                        out(cyan() + "  С врага выпал предмет: " + reset()
                                + itemKindColor(drop.getKind()) + drop.describe() + reset() + "\n");
                        out(gray() + "  Предмет лежит в комнате — его можно подобрать после боя."
                                + reset() + "\n");
                        room.addItem(drop);
                    }
                }
            }
        }
    }

    private void enemyTurn(Room room) {
        List<BaseEnemy> enemies = room.getLivingEnemies();

        for (BaseEnemy enemy : enemies) {
            if (enemy instanceof Boss boss) {
                if (boss.tryEnrage()) {
                    out(bold() + red() + "  !!! " + boss.getName()
                            + " впадает в ярость! Стратегия: " + boss.getStrategyName()
                            + ", атака теперь " + boss.calculateAttackDamage() + "!" + reset() + "\n");
                }
            }
        }

        int dodgeChance = hero.getDodgeChance();
        for (BaseEnemy enemy : enemies) {
            if (enemy == null || !enemy.isAlive() || !hero.isAlive()) {
                continue;
            }

            boolean boss = enemy instanceof Boss;
            String enemyColor = boss ? magenta() : red();
            int enemyDamage = enemy.calculateAttackDamage();
            if (enemyDamage <= 0) {
                out(gray() + "  " + enemy.getName() + " не может нанести урон."
                        + reset() + "\n");
                continue;
            }

            int dodgeRoll = rng.nextInt(100);
            if (dodgeRoll < dodgeChance) {
                out(bold() + cyan() + "  " + enemy.getName()
                        + " атакует, но вы уклоняетесь!" + reset() + "\n");
                continue;
            }

            DamageResult result = hero.takeHit(enemyDamage);
            out("  " + bold() + enemyColor + enemy.getName() + reset()
                    + " атакует (" + bold() + yellow() + enemyDamage + " урона"
                    + reset() + "): ");
            if (result.healthLost() > 0) {
                if (result.absorbedByShield() > 0) {
                    out(cyan() + "щит поглощает " + result.absorbedByShield() + reset()
                            + ", ");
                }
                out(bold() + red() + "вы теряете " + result.healthLost() + " HP"
                        + reset() + ". HP: " + healthColor(hero.getHealth(), hero.getMaxHealth())
                        + hero.getHealth() + gray() + "/" + hero.getMaxHealth() + reset()
                        + "\n");
            } else if (result.absorbedByShield() > 0) {
                out(cyan() + "щит поглощает " + result.absorbedByShield() + reset()
                        + ", здоровье не пострадало. Щит: " + bold() + cyan()
                        + hero.getShield() + reset() + "\n");
            } else {
                out("здоровье не пострадало. Щит: " + bold() + cyan()
                        + hero.getShield() + reset() + "\n");
            }

            if (!hero.isAlive()) {
                out(bold() + red() + "\n  " + hero.getName()
                        + " падает без сил..." + reset() + "\n");
                return;
            }
        }
    }

    private CombatResult runCombat(Room room) {
        boolean bossRoom = room.getType() == RoomType.BOSS;
        out("\n");
        printLine('=', bossRoom ? red() : border());
        out(bold() + (bossRoom ? red() : yellow()) + "БОЙ в комнате «"
                + room.getName() + "»!" + reset() + "\n");
        printLine('=', bossRoom ? red() : border());

        hero.onCombatStart();
        if (hero.getShieldAtCombatStart() > 0) {
            out(cyan() + "Оберег стойкости даёт " + bold() + hero.getShieldAtCombatStart()
                    + " щита" + reset() + cyan() + ". Текущий щит: " + bold()
                    + hero.getShield() + reset() + cyan() + "." + reset() + "\n");
        }

        int round = 1;
        while (true) {
            List<BaseEnemy> enemies = room.getLivingEnemies();
            if (enemies.isEmpty()) {
                break;
            }
            ++rounds;

            out("\n" + bold() + gray() + "--- Раунд " + round + " ---"
                    + reset() + "\n");
            showEnemies(enemies);
            showHudLine();
            printMenuItem("1", "Атаковать", white());
            printMenuItem("2", "Использовать предмет / сменить снаряжение", white());
            out("  " + bold() + yellow() + "3" + reset() + ". "
                    + white() + "Попытаться сбежать " + gray() + "(шанс "
                    + cyan() + hero.getFleeChance() + "%" + gray() + ")"
                    + reset() + "\n");
            printMenuItem("4", "Характеристики и инвентарь (без потери хода)", white());
            printMenuItem("0", "Сдаться и выйти в главное меню", gray());

            int choice = promptInt("Ваш ход: ", 0, 4);
            if (choice == 0) {
                if (promptConfirm("Сдаться и выйти в главное меню?")) {
                    return CombatResult.QUIT;
                }
                continue;
            }
            if (choice == 4) {
                showCharacterSheet();
                continue;
            }

            boolean enemyPhase = false;

            if (choice == 1) {
                List<BaseEnemy> living = room.getLivingEnemies();
                if (living.isEmpty()) {
                    continue;
                }
                BaseEnemy target;
                if (living.size() == 1) {
                    target = living.get(0);
                    boolean bossTarget = target instanceof Boss;
                    out(gray() + "Цель: " + bold()
                            + (bossTarget ? magenta() : red()) + target.getName()
                            + reset() + ".\n");
                } else {
                    int pick = chooseTarget(living);
                    if (pick == 0) {
                        continue;
                    }
                    target = living.get(pick - 1);
                }
                performPlayerAttack(room, target);
                enemyPhase = true;
            } else if (choice == 2) {
                if (!combatItemMenu()) {
                    continue;
                }
                enemyPhase = true;
            } else if (choice == 3) {
                if (previousRoom < 0) {
                    out(gray() + "Отступать некуда!" + reset() + "\n");
                    continue;
                }
                int roll = rng.nextInt(100);
                if (roll < hero.getFleeChance()) {
                    String fromName = room.getName();
                    int oldRoom = currentRoom;
                    currentRoom = previousRoom;
                    previousRoom = oldRoom;
                    out(bold() + cyan() + "\nВы успешно отступаете из комнаты «"
                            + fromName + "» в комнату «" + level.getRoom(currentRoom).getName() + "»!"
                            + reset() + "\n");
                    return CombatResult.FLED;
                }
                out(bold() + red()
                        + "\nСбежать не удалось! Противники перехватывают инициативу." + reset() + "\n");
                enemyPhase = true;
            }

            if (!room.hasLivingEnemies()) {
                room.setCleared(true);
                out("\n");
                printLine('*', green());
                out(bold() + green() + "БОЙ ОКОНЧЕН: все противники повержены!"
                        + reset() + "\n");
                printLine('*', green());
                if (room.getType() == RoomType.BOSS) {
                    room.setDescription("Огромный зал, где только что пал " + level.getBossName()
                            + ". В центре комнаты мерцает портал.");
                    if (levelNumber >= LevelGenerator.getTotalLevels()) {
                        out(bold() + green() + "Финальный босс "
                                + level.getBossName() + " повержен! Подземелье покорено!" + reset()
                                + "\n");
                        return CombatResult.FINAL_VICTORY;
                    }
                    out(bold() + green() + "Босс " + level.getBossName()
                            + " повержен! В центре зала открылся портал на следующий уровень." + reset()
                            + "\n");
                }
                return CombatResult.WON;
            }

            if (enemyPhase) {
                enemyTurn(room);
                if (!hero.isAlive()) {
                    return CombatResult.DIED;
                }
                ++round;
            }
        }

        return CombatResult.WON;
    }

    private void showRunSummary() {
        if (hero == null) {
            return;
        }
        out(bold() + cyan() + "Итоги прохождения:" + reset() + "\n");
        out(gray() + "  Персонаж: " + bold() + white() + hero.getName()
                + reset() + gray() + " (" + Hero.classTitle(hero.getHeroClass()) + ")"
                + reset() + "\n");
        out(gray() + "  Уровень: " + cyan() + levelNumber + "/"
                + LevelGenerator.getTotalLevels() + reset() + " «" + level.getName() + "»\n");
        out(gray() + "  Победено врагов: " + red() + kills
                + gray() + " | Раундов в боях: " + yellow() + rounds
                + reset() + "\n");
        out(gray() + "  Здоровье: " + green() + hero.getHealth() + "/"
                + hero.getMaxHealth() + " " + healthBar(hero.getHealth(), hero.getMaxHealth())
                + gray() + " | Урон: " + yellow() + hero.getDamage()
                + gray() + " | Скорость атаки: " + yellow() + hero.getAttackSpeed()
                + reset() + "\n");
        out(gray() + "  Золото: " + bold() + yellow()
                + goldToString(hero.getGold()) + reset() + "\n");
        printInventory();
    }

    private void showVictory() {
        out("\n");
        printLine('*', green());
        out(bold() + green() + "                         ПОБЕДА!" + reset() + "\n");
        printLine('*', green());
        out(green() + "Вы повергли финального босса — " + bold() + magenta()
                + level.getBossName() + reset() + green() + ", Владыку Тьмы!"
                + reset() + "\n");
        out(bold() + green() + "Подземелье Азгора покорено. Прохождение завершено победой."
                + reset() + "\n\n");
        showRunSummary();
        printLine('*', green());
    }

    private void showDefeat() {
        out("\n");
        printLine('*', red());
        out(bold() + red() + "                        ПОРАЖЕНИЕ" + reset() + "\n");
        printLine('*', red());
        out(red() + "Вы пали в бою на уровне " + bold() + levelNumber + "/"
                + LevelGenerator.getTotalLevels() + reset() + red() + " («"
                + level.getName() + "»)." + reset() + "\n");
        out(bold() + red() + "Герой " + hero.getName()
                + " погиб, и прохождение завершилось поражением." + reset() + "\n\n");
        showRunSummary();
        printLine('*', red());
    }

    private static void out(String text) {
        System.out.print(text);
    }

    private static void printLine(char symbol, String color) {
        if (color != null) {
            out(color);
        }
        out(String.valueOf(symbol).repeat(LINE_WIDTH));
        if (color != null) {
            out(reset());
        }
        out("\n");
    }

    private static String healthColor(int current, int maximum) {
        if (maximum <= 0) {
            return gray();
        }
        int percent = current * 100 / maximum;
        if (percent <= 25) {
            return red();
        }
        if (percent <= 50) {
            return yellow();
        }
        return green();
    }

    private static String healthBar(int current, int maximum) {
        return healthBar(current, maximum, 14);
    }

    private static String healthBar(int current, int maximum, int width) {
        int safeMax = Math.max(1, maximum);
        int filled = Math.max(0, Math.min(width, current * width / safeMax));
        String hashes = "#".repeat(filled);
        String dashes = "-".repeat(width - filled);
        return "[" + paint(hashes, healthColor(current, maximum), true)
                + paint(dashes, gray()) + "]";
    }

    private static String itemKindColor(ItemKind kind) {
        return switch (kind) {
            case WEAPON -> yellow();
            case ARTIFACT -> cyan();
            case CONSUMABLE -> green();
        };
    }

    private static String roomStatusColor(String status) {
        if (status.equals("заперта") || status.equals("враги внутри")) {
            return red();
        }
        if (status.equals("не исследована") || status.equals("товары раскуплены")) {
            return gray();
        }
        if (status.equals("зачищена") || status.equals("источник иссяк") || status.equals("опустошена")) {
            return green();
        }
        if (status.equals("торговец ждёт")) {
            return yellow();
        }
        return cyan();
    }

    private static String roomTypeColor(RoomType type) {
        return switch (type) {
            case ENTRANCE -> cyan();
            case COMBAT -> red();
            case TREASURE -> yellow();
            case SHRINE -> green();
            case SHOP -> blue();
            case BOSS -> magenta();
        };
    }

    private static void printMenuItem(String key, String text, String color) {
        out("  " + paint(key, yellow(), true) + ". ");
        if (color != null) {
            out(color);
        }
        out(text);
        if (color != null) {
            out(reset());
        }
        out("\n");
    }

    private static String formatEnemyLine(BaseEnemy enemy) {
        String line = enemy.getName()
                + " — HP " + enemy.getHealth() + "/" + enemy.getMaxHealth()
                + ", атака " + enemy.calculateAttackDamage()
                + ", стратегия: " + enemy.getStrategyName();

        if (enemy instanceof Boss boss) {
            line += ", титул: «" + boss.getTitle() + "»";
            if (boss.isEnraged()) {
                line += " [ЯРОСТЬ]";
            }
        } else if (enemy instanceof Skeleton skeleton) {
            line += ", броня: " + skeleton.getArmor();
        } else if (enemy instanceof Orc orc) {
            line += ", ярость: +" + orc.getFuryBonus();
        }
        return line;
    }

    private static String roomStatusLabel(Room room) {
        if (room.isLocked()) {
            return "заперта";
        }
        if (!room.isVisited()) {
            return "не исследована";
        }
        return switch (room.getType()) {
            case ENTRANCE -> "исследована";
            case COMBAT, BOSS -> room.hasLivingEnemies() ? "враги внутри" : "зачищена";
            case TREASURE -> (room.getItems().isEmpty() && !room.hasGold()) ? "опустошена" : "исследована";
            case SHRINE -> room.isCleared() ? "источник иссяк" : "исследована";
            case SHOP -> room.getShopOffers().isEmpty() ? "товары раскуплены" : "торговец ждёт";
        };
    }

    private static String goldToString(Gold gold) {
        return gold.toString();
    }

    private static boolean isSpace(char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\u000B';
    }

    private static String trim(String text) {
        int begin = 0;
        int end = text.length();
        while (begin < end && isSpace(text.charAt(begin))) {
            ++begin;
        }
        while (end > begin && isSpace(text.charAt(end - 1))) {
            --end;
        }
        return text.substring(begin, end);
    }

    private String promptLine(String prompt) {
        if (!prompt.isEmpty()) {
            out(bold() + cyan() + prompt + reset());
        }
        System.out.flush();
        String line;
        try {
            line = reader.readLine();
        } catch (IOException error) {
            throw new InputClosed();
        }
        if (line == null) {
            throw new InputClosed();
        }
        if (!line.isEmpty() && line.charAt(0) == '\uFEFF') {
            line = line.substring(1);
        }
        return trim(line);
    }

    private int promptInt(String prompt, int minValue, int maxValue) {
        while (true) {
            String line = promptLine(prompt);
            if (!line.isEmpty()) {
                Integer value = tryParseInt(line);
                if (value != null && value >= minValue && value <= maxValue) {
                    return value;
                }
            }
            out(red() + "  Некорректный ввод. Введите число от " + minValue
                    + " до " + maxValue + "." + reset() + "\n");
        }
    }

    private static Integer tryParseInt(String line) {
        int index = 0;
        boolean negative = false;
        if (line.charAt(0) == '-') {
            negative = true;
            index = 1;
            if (index >= line.length()) {
                return null;
            }
        }
        long value = 0L;
        for (; index < line.length(); ++index) {
            char c = line.charAt(index);
            if (c < '0' || c > '9') {
                return null;
            }
            value = value * 10L + (c - '0');
            if (value > 2147483648L) {
                return null;
            }
        }
        if (negative) {
            value = -value;
        }
        if (value < Integer.MIN_VALUE || value > Integer.MAX_VALUE) {
            return null;
        }
        return (int) value;
    }

    private boolean promptConfirm(String question) {
        out(bold() + yellow() + question + reset()
                + gray() + " (1 — да, 0 — нет): " + reset());
        System.out.flush();
        return promptInt("", 0, 1) == 1;
    }

    private static String reset() {
        return ConsoleStyle.reset();
    }

    private static String bold() {
        return ConsoleStyle.bold();
    }

    private static String gray() {
        return ConsoleStyle.gray();
    }

    private static String red() {
        return ConsoleStyle.red();
    }

    private static String green() {
        return ConsoleStyle.green();
    }

    private static String yellow() {
        return ConsoleStyle.yellow();
    }

    private static String blue() {
        return ConsoleStyle.blue();
    }

    private static String magenta() {
        return ConsoleStyle.magenta();
    }

    private static String cyan() {
        return ConsoleStyle.cyan();
    }

    private static String white() {
        return ConsoleStyle.white();
    }

    private static String border() {
        return ConsoleStyle.border();
    }

    private static String paint(String text, String color) {
        return ConsoleStyle.paint(text, color);
    }

    private static String paint(String text, String color, boolean boldText) {
        return ConsoleStyle.paint(text, color, boldText);
    }
}
