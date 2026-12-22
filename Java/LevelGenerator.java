import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Random;

public final class LevelGenerator {
    private record LevelConfig(int roomCount, int combatRooms, int treasureRooms, int shrineRooms,
            int shopRooms, int minEnemies, int maxEnemies, int lockedTreasureChance) {
    }

    private static final String[] GOBLIN_NAMES = {
        "Гоблин-разведчик", "Гоблин-вор", "Гоблин-охотник",
        "Гоблин-громила", "Гоблин-берсерк", "Гоблин-костолом"
    };

    private static final String[] SKELETON_NAMES = {
        "Скелет-страж", "Скелет-воин", "Костяной лучник",
        "Скелет-рыцарь", "Скелет-палач"
    };

    private static final String[] ORC_NAMES = {
        "Орк-громила", "Орк-берсерк", "Орк-вожак",
        "Орк-палач", "Орк-костолом"
    };

    private static final String[] LOOT_NAMES = {
        "Кошель", "Кинжал", "Клык", "Амулет", "Обломок клинка"
    };

    private final Random rng;
    private final ItemFactory items;

    public LevelGenerator(Random rng, ItemFactory items) {
        this.rng = rng;
        this.items = items;
    }

    private static LevelConfig getConfig(int level) {
        return switch (level) {
            case 1 -> new LevelConfig(8, 3, 1, 1, 1, 1, 2, 0);
            case 2 -> new LevelConfig(9, 4, 1, 1, 1, 2, 2, 55);
            default -> new LevelConfig(10, 4, 2, 1, 1, 2, 2, 65);
        };
    }

    private String pickName(String[] names) {
        return names[rng.nextInt(names.length)];
    }

    private int randomInt(int min, int max) {
        if (max <= min) {
            return min;
        }
        return min + rng.nextInt(max - min + 1);
    }

    public static int getTotalLevels() {
        return 3;
    }

    public static String getLevelName(int levelNumber) {
        return switch (levelNumber) {
            case 1 -> "Забытые катакомбы";
            case 2 -> "Проклятые руины";
            default -> "Цитадель Моргота";
        };
    }

    public static String getLevelIntro(int levelNumber) {
        return switch (levelNumber) {
            case 1 -> "Вы спускаетесь в забытые катакомбы. Говорят, здесь спрятаны сокровища, "
                    + "но путь к ним преграждает вождь гоблинов Грызл.";
            case 2 -> "За порталом начинаются проклятые руины. Здесь сильнее враги и больше ловушек, "
                    + "а в сердце руин вас ждёт хранитель Азгор.";
            default -> "Вы входите в цитадель Моргота. Это последний рубеж: только победив Владыку Тьмы, "
                    + "вы сможете завершить прохождение.";
        };
    }

    public static int getShopPrice(Item item, int levelNumber) {
        int lvl = Math.max(1, Math.min(3, levelNumber));
        int[] consumableMarkup = { 160, 260, 360 };
        int[] equipmentMarkup = { 150, 200, 220 };
        int index = lvl - 1;
        int markup = item.getKind() == ItemKind.CONSUMABLE
                ? consumableMarkup[index]
                : equipmentMarkup[index];
        int raw = Math.max(1, item.getValue()) * markup / 100;
        return Math.max(5, (raw + 2) / 5 * 5);
    }

    private BaseEnemy createGoblin(int level) {
        int lvl = Math.max(1, Math.min(3, level));
        String name = pickName(GOBLIN_NAMES);
        boolean berserk = lvl >= 2 && name.equals("Гоблин-берсерк");

        int health = 26 + (lvl - 1) * 13 + randomInt(0, 3);
        int damage = 4 + (lvl - 1) * 3 + randomInt(0, 1);
        int agility = 4 + (lvl - 1) * 2 + randomInt(0, 2);
        int gold = 8 + (lvl - 1) * 9 + randomInt(0, 4);

        if (berserk) {
            int normalDamage = damage + agility / 2;
            int targetDamage = Math.max(2, normalDamage * 14 / 10);
            damage = Math.max(1, targetDamage / 2 - agility / 2);
        }

        Loot loot = new Loot(pickName(LOOT_NAMES), gold);
        AttackStrategy strategy = berserk ? new BerserkAttackStrategy(2) : null;
        return new Goblin(name, health, damage, agility, loot, strategy);
    }

    private BaseEnemy createSkeleton(int level) {
        int lvl = Math.max(1, Math.min(3, level));
        String name = pickName(SKELETON_NAMES);
        int health = 24 + (lvl - 1) * 15 + randomInt(0, 4);
        int damage = 5 + (lvl - 1) * 3 + randomInt(0, 1);
        int armor = 2 + (lvl - 1) + randomInt(0, 1);
        int gold = 9 + (lvl - 1) * 9 + randomInt(0, 4);

        Loot loot = new Loot(pickName(LOOT_NAMES), gold);
        return new Skeleton(name, health, damage, armor, loot);
    }

    private BaseEnemy createOrc(int level) {
        int lvl = Math.max(1, Math.min(3, level));
        String name = pickName(ORC_NAMES);
        int health = 34 + (lvl - 1) * 18 + randomInt(0, 5);
        int damage = 6 + (lvl - 1) * 3 + randomInt(0, 1);
        int gold = 12 + (lvl - 1) * 11 + randomInt(0, 5);

        Loot loot = new Loot(pickName(LOOT_NAMES), gold);
        return new Orc(name, health, damage, loot);
    }

    private BaseEnemy createRandomEnemy(int level) {
        int lvl = Math.max(1, Math.min(3, level));
        int roll = randomInt(0, 99);
        int goblinChance = lvl == 1 ? 50 : (lvl == 2 ? 35 : 25);
        int skeletonChance = lvl == 1 ? 30 : 35;

        if (roll < goblinChance) {
            return createGoblin(lvl);
        }
        if (roll < goblinChance + skeletonChance) {
            return createSkeleton(lvl);
        }
        return createOrc(lvl);
    }

    private BaseEnemy createBoss(int level) {
        return switch (Math.max(1, Math.min(3, level))) {
            case 1 -> new Boss(
                    "Грызл Кровожадный",
                    95,
                    4,
                    "Вождь гоблинов",
                    2,
                    new Loot("Трофейный топор", 60));
            case 2 -> new Boss(
                    "Азгор",
                    155,
                    5,
                    "Хранитель руин",
                    2,
                    new Loot("Руна хранителя", 150));
            default -> new Boss(
                    "Моргот",
                    260,
                    6,
                    "Владыка Тьмы",
                    2,
                    new Loot("Корона Владыки", 400));
        };
    }

    private void populateCombatRoom(Room room, int level, int enemyCount) {
        for (int i = 0; i < enemyCount; ++i) {
            room.addEnemy(createRandomEnemy(level));
        }
    }

    private void populateTreasureRoom(Room room, int level, boolean elite) {
        if (elite) {
            room.addItem(items.createEquipment(level + 1, true));
            room.addItem(items.createTreasureItem(level, true));
            room.addItem(items.createConsumable(true));
            room.setGold(new Gold(45 + level * 25, randomInt(0, 99)));
        } else {
            room.addItem(items.createEquipment(level, true));
            room.addItem(items.createConsumable(true));
            room.setGold(new Gold(20 + level * 15, randomInt(0, 99)));
        }
    }

    private void populateShopRoom(Room room, int level) {
        List<Item> goods = new ArrayList<>();
        goods.add(items.createHealingPotion());
        goods.add(items.createShieldScroll());
        goods.add(items.createKey());
        goods.add(items.createWeapon(level));

        Artifact artifact = items.createArtifact();
        if (artifact != null) {
            goods.add(artifact);
        } else {
            Weapon extraWeapon = items.createWeapon(level);
            for (int attempt = 0; attempt < 4 && extraWeapon != null && goods.get(3) != null
                    && extraWeapon.getName().equals(goods.get(3).getName()); ++attempt) {
                extraWeapon = items.createWeapon(level);
            }
            goods.add(extraWeapon);
        }

        for (Item item : goods) {
            if (item != null) {
                room.addShopOffer(item, new Gold(getShopPrice(item, level)));
            }
        }
    }

    public Level generate(int levelNumber) {
        int level = Math.max(1, Math.min(getTotalLevels(), levelNumber));
        LevelConfig cfg = getConfig(level);
        int roomCount = cfg.roomCount();

        List<int[]> edges = new ArrayList<>();
        int[] depth = new int[roomCount];
        int[] childCount = new int[roomCount];

        for (int i = 1; i < roomCount; ++i) {
            int parent;
            if (randomInt(0, 99) < 45) {
                parent = i - 1;
            } else {
                parent = randomInt(0, i - 1);
            }
            edges.add(new int[] { parent, i });
            depth[i] = depth[parent] + 1;
            ++childCount[parent];
        }

        List<Integer> bossCandidates = new ArrayList<>();
        for (int i = 1; i < roomCount; ++i) {
            if (childCount[i] == 0 && depth[i] >= 2) {
                bossCandidates.add(i);
            }
        }

        int bossRoom = 1;
        if (!bossCandidates.isEmpty()) {
            bossRoom = bossCandidates.get(rng.nextInt(bossCandidates.size()));
        } else {
            int bestDepth = -1;
            for (int i = 1; i < roomCount; ++i) {
                if (depth[i] > bestDepth) {
                    bestDepth = depth[i];
                    bossRoom = i;
                }
            }
        }

        int extraEdges = level == 1 ? 1 : 2;
        for (int attempt = 0; attempt < 80 && extraEdges > 0; ++attempt) {
            int a = randomInt(0, roomCount - 1);
            int b = randomInt(0, roomCount - 1);
            if (a == b || areNeighbors(edges, a, b)) {
                continue;
            }
            boolean entranceToBoss = (a == 0 && b == bossRoom) || (b == 0 && a == bossRoom);
            if (entranceToBoss) {
                continue;
            }
            edges.add(new int[] { a, b });
            --extraEdges;
        }

        RoomType[] types = new RoomType[roomCount];
        Arrays.fill(types, RoomType.COMBAT);
        types[0] = RoomType.ENTRANCE;
        types[bossRoom] = RoomType.BOSS;

        List<Integer> freeRooms = new ArrayList<>();
        for (int i = 1; i < roomCount; ++i) {
            if (i != bossRoom) {
                freeRooms.add(i);
            }
        }
        Collections.shuffle(freeRooms, rng);

        int cursor = 0;
        List<Integer> treasureRooms = new ArrayList<>();
        for (int i = 0; i < cfg.treasureRooms() && cursor < freeRooms.size(); ++i) {
            int index = freeRooms.get(cursor++);
            types[index] = RoomType.TREASURE;
            treasureRooms.add(index);
        }
        for (int i = 0; i < cfg.shrineRooms() && cursor < freeRooms.size(); ++i) {
            types[freeRooms.get(cursor++)] = RoomType.SHRINE;
        }
        for (int i = 0; i < cfg.shopRooms() && cursor < freeRooms.size(); ++i) {
            types[freeRooms.get(cursor++)] = RoomType.SHOP;
        }

        List<Integer> lockCandidates = new ArrayList<>();
        for (int treasure : treasureRooms) {
            if (childCount[treasure] == 0) {
                lockCandidates.add(treasure);
            }
        }

        boolean[] locked = new boolean[roomCount];
        if (!lockCandidates.isEmpty() && randomInt(0, 99) < cfg.lockedTreasureChance()) {
            locked[lockCandidates.get(rng.nextInt(lockCandidates.size()))] = true;
        }

        String[] combatNames;
        if (level == 1) {
            combatNames = new String[] { "Зал костей", "Тёмный коридор", "Казарма гоблинов",
                    "Затопленный подвал", "Кладбище искателей", "Оружейная" };
        } else if (level == 2) {
            combatNames = new String[] { "Руины башни", "Зал падших", "Проклятая галерея",
                    "Осквернённый двор", "Костяной склеп", "Заросший переход" };
        } else {
            combatNames = new String[] { "Зал стражи", "Тронная галерея", "Оружейная тьмы",
                    "Темница душ", "Врата бездны", "Зал пепла" };
        }

        List<String> shuffledNames = new ArrayList<>(Arrays.asList(combatNames));
        Collections.shuffle(shuffledNames, rng);
        int nameCursor = 0;

        String bossName = switch (level) {
            case 1 -> "Грызл Кровожадный";
            case 2 -> "Азгор";
            default -> "Моргот";
        };

        Level levelObject = new Level(getLevelName(level), level);
        levelObject.setStartRoom(0);
        levelObject.setBossRoom(bossRoom);
        levelObject.setBossName(bossName);

        for (int i = 0; i < roomCount; ++i) {
            RoomType type = types[i];
            String name;
            String description;

            switch (type) {
            case ENTRANCE:
                name = "Вход";
                description = "Начало уровня. Отсюда расходятся коридоры в неизвестность.";
                break;
            case COMBAT:
                name = nameCursor < shuffledNames.size()
                        ? shuffledNames.get(nameCursor++)
                        : "Комната " + (i + 1);
                description = level == 1
                        ? "Сырой каменный зал. Эхо шагов теряется во тьме, а из тени уже слышится рычание."
                        : (level == 2
                                ? "Древние стены покрыты трещинами и светящимися рунами. Здесь явно кто-то есть."
                                : "Мрачный зал цитадели. Воздух тяжёлый от пепла и чужой злобы.");
                break;
            case SHRINE:
                name = level == 1 ? "Источник у развилки" : (level == 2 ? "Алтарь очищения" : "Чаша света");
                description = "В центре комнаты мерцает источник целительной силы. Он поможет лишь однажды.";
                break;
            case TREASURE:
                name = locked[i] ? "Запертая сокровищница" : "Забытая сокровищница";
                description = locked[i]
                        ? "Дверь в комнату заперта на массивный замок. Понадобится ключ."
                        : "Здесь свалены в кучу сундуки и старые вещи искателей приключений.";
                break;
            case SHOP:
                name = level == 1 ? "Лавка скупщика" : (level == 2 ? "Лавка руин" : "Лавка теней");
                description = level == 1
                        ? "Под сводами приютилась лавка предприимчивого скупщика. За звонкую монету здесь можно разжиться припасами и снаряжением."
                        : (level == 2
                                ? "Среди проклятых развалин держит лавку торговец-отшельник. Он не задаёт вопросов, но и не торгуется."
                                : "В тени цитадели притаилась лавка контрабандистов. Здесь продают всё, что нужно для последнего рывка к трону.");
                break;
            case BOSS:
                name = level == 1 ? "Логово вождя" : (level == 2 ? "Сердце руин" : "Тронный зал");
                description = "Огромный зал. Из темноты навстречу выходит " + bossName + ".";
                break;
            default:
                name = "Комната";
                description = "Тихая и пустая комната.";
                break;
            }

            Room room = new Room(name, description, type);
            room.setLocked(locked[i]);
            levelObject.addRoom(room);
        }

        for (int[] edge : edges) {
            levelObject.linkRooms(edge[0], edge[1]);
        }

        for (int i = 0; i < roomCount; ++i) {
            Room room = levelObject.getRoom(i);
            switch (room.getType()) {
            case ENTRANCE:
                room.markVisited();
                room.setCleared(true);
                break;
            case COMBAT:
                int enemyCount = randomInt(cfg.minEnemies(), cfg.maxEnemies());
                populateCombatRoom(room, level, enemyCount);
                break;
            case TREASURE:
                populateTreasureRoom(room, level, locked[i]);
                break;
            case SHRINE:
                break;
            case SHOP:
                populateShopRoom(room, level);
                break;
            case BOSS:
                room.addEnemy(createBoss(level));
                break;
            }
        }

        return levelObject;
    }

    private static boolean areNeighbors(List<int[]> edges, int a, int b) {
        for (int[] edge : edges) {
            if ((edge[0] == a && edge[1] == b) || (edge[0] == b && edge[1] == a)) {
                return true;
            }
        }
        return false;
    }
}
