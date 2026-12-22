import java.util.ArrayList;
import java.util.List;

public final class Hero {
    public static final int MAX_HEALTH_CAP = 500;
    public static final int DAMAGE_CAP = 999;
    public static final int MOVE_SPEED_CAP = 15;
    public static final int ATTACK_SPEED_CAP = 5;
    public static final int LIFESTEAL_CAP = 75;
    public static final int NO_WEAPON = -1;

    private final HeroClass heroClass;
    private final String name;
    private final String description;
    private final CharacterBaseStats base;

    private int health;
    private int maxHealth;
    private int damage;
    private int moveSpeed;
    private int attackSpeed;
    private int lifestealPercent;
    private int shieldAtCombatStart;
    private int shield;

    private final Inventory inventory;
    private int equippedWeapon;
    private Gold gold;

    public Hero(HeroClass heroClass, String name, String description, CharacterBaseStats base,
            List<Item> startingItems, int equippedWeaponIndex, int inventoryCapacity) {
        this.heroClass = heroClass;
        this.name = name;
        this.description = description;
        this.base = base;
        this.health = base.maxHealth > 0 ? base.maxHealth : 1;
        this.maxHealth = base.maxHealth > 0 ? base.maxHealth : 1;
        this.damage = base.damage;
        this.moveSpeed = base.moveSpeed;
        this.attackSpeed = base.attackSpeed;
        this.lifestealPercent = 0;
        this.shieldAtCombatStart = 0;
        this.shield = 0;
        this.inventory = new Inventory(inventoryCapacity);
        this.equippedWeapon = NO_WEAPON;
        this.gold = new Gold();

        if (!startingItems.isEmpty() && equippedWeaponIndex >= 0 && equippedWeaponIndex < startingItems.size()) {
            Item weapon = startingItems.get(equippedWeaponIndex);
            if (weapon != null && weapon.getKind() == ItemKind.WEAPON) {
                inventory.add(weapon);
                weapon.setState(ItemState.IN_USE);
                equippedWeapon = inventory.size() - 1;
            }
        }

        for (int i = 0; i < startingItems.size(); ++i) {
            if (i == equippedWeaponIndex) {
                continue;
            }
            if (startingItems.get(i) != null) {
                inventory.add(startingItems.get(i));
            }
        }

        recalculateStats();
        health = maxHealth;
    }

    public static Hero createWarrior() {
        Weapon sword = new Weapon(
                "Стальной меч",
                "Надёжное оружие опытного воина.",
                40,
                bonus(0, 5, 0, 0, 0, 0));
        Consumable potion = new Consumable(
                "Зелье лечения",
                "Восстанавливает 50% максимального здоровья.",
                25,
                ConsumableEffect.HEAL,
                50);

        List<Item> items = new ArrayList<>();
        items.add(sword);
        items.add(potion);
        return new Hero(
                HeroClass.WARRIOR,
                "Воин",
                "Крепкий боец ближнего боя: много здоровья и высокий урон, но низкая скорость.",
                new CharacterBaseStats(130, 12, 2, 1),
                items,
                0,
                6);
    }

    public static Hero createRogue() {
        Weapon blades = new Weapon(
                "Парные клинки",
                "Лёгкие клинки, позволяющие бить сериями.",
                35,
                bonus(0, 3, 0, 0, 0, 0));
        Consumable potion = new Consumable(
                "Зелье лечения",
                "Восстанавливает 50% максимального здоровья.",
                25,
                ConsumableEffect.HEAL,
                50);

        List<Item> items = new ArrayList<>();
        items.add(blades);
        items.add(potion);
        return new Hero(
                HeroClass.ROGUE,
                "Разбойник",
                "Быстрый и ловкий: наносит два удара за раунд и легко уклоняется, но хрупок.",
                new CharacterBaseStats(90, 8, 6, 2),
                items,
                0,
                6);
    }

    public static Hero createMage() {
        Weapon staff = new Weapon(
                "Посох огня",
                "Выпускает сгустки пламени по врагам.",
                40,
                bonus(0, 5, 0, 0, 0, 0));
        Consumable potion = new Consumable(
                "Зелье лечения",
                "Восстанавливает 50% максимального здоровья.",
                25,
                ConsumableEffect.HEAL,
                50);
        Consumable scroll = new Consumable(
                "Свиток щита",
                "Окружает героя барьером на 35 единиц урона.",
                30,
                ConsumableEffect.SHIELD,
                35);

        List<Item> items = new ArrayList<>();
        items.add(staff);
        items.add(potion);
        items.add(scroll);
        return new Hero(
                HeroClass.MAGE,
                "Маг",
                "Хрупкий, но обладает сокрушительной магией и запасом защитных свитков.",
                new CharacterBaseStats(80, 17, 3, 1),
                items,
                0,
                6);
    }

    private static StatBonus bonus(int maxHealth, int damage, int moveSpeed, int attackSpeed,
            int lifestealPercent, int shieldAtCombatStart) {
        StatBonus result = new StatBonus();
        result.maxHealth = maxHealth;
        result.damage = damage;
        result.moveSpeed = moveSpeed;
        result.attackSpeed = attackSpeed;
        result.lifestealPercent = lifestealPercent;
        result.shieldAtCombatStart = shieldAtCombatStart;
        return result;
    }

    public static List<HeroClass> allClasses() {
        List<HeroClass> classes = new ArrayList<>();
        classes.add(HeroClass.WARRIOR);
        classes.add(HeroClass.ROGUE);
        classes.add(HeroClass.MAGE);
        return classes;
    }

    public static String classTitle(HeroClass heroClass) {
        return switch (heroClass) {
            case WARRIOR -> "Воин";
            case ROGUE -> "Разбойник";
            case MAGE -> "Маг";
        };
    }

    private void recalculateStats() {
        StatBonus total = new StatBonus();
        for (Item item : inventory.items()) {
            if (item != null && item.isInUse()) {
                total.add(item.getBonus());
            }
        }

        int oldMaxHealth = maxHealth;
        maxHealth = clamp(base.maxHealth + total.maxHealth, 1, MAX_HEALTH_CAP);
        damage = clamp(base.damage + total.damage, 0, DAMAGE_CAP);
        moveSpeed = clamp(base.moveSpeed + total.moveSpeed, 1, MOVE_SPEED_CAP);
        attackSpeed = clamp(base.attackSpeed + total.attackSpeed, 1, ATTACK_SPEED_CAP);
        lifestealPercent = clamp(total.lifestealPercent, 0, LIFESTEAL_CAP);
        shieldAtCombatStart = Math.max(0, total.shieldAtCombatStart);

        if (maxHealth > oldMaxHealth) {
            health += maxHealth - oldMaxHealth;
        }
        health = clamp(health, 0, maxHealth);
    }

    private static int clamp(int value, int min, int max) {
        return Math.max(min, Math.min(max, value));
    }

    private void eraseItemAt(int index) {
        if (!inventory.removeAt(index)) {
            return;
        }
        if (equippedWeapon != NO_WEAPON) {
            if (equippedWeapon == index) {
                equippedWeapon = NO_WEAPON;
            } else if (equippedWeapon > index) {
                --equippedWeapon;
            }
        }
    }

    public int getDodgeChance() {
        return Math.min(35, moveSpeed * 4);
    }

    public int getFleeChance() {
        return Math.min(85, 25 + moveSpeed * 8);
    }

    public boolean isItemActive(int index) {
        Item item = inventory.get(index);
        return item != null && item.isInUse();
    }

    public boolean hasKey() {
        for (Item item : inventory.items()) {
            if (item != null && item.getKind() == ItemKind.CONSUMABLE) {
                Consumable consumable = (Consumable) item;
                if (consumable.getEffect() == ConsumableEffect.KEY && consumable.getState() != ItemState.CONSUMED) {
                    return true;
                }
            }
        }
        return false;
    }

    public boolean pickUp(Item item) {
        if (item == null || item.getState() != ItemState.IN_ROOM) {
            return false;
        }
        return inventory.add(item);
    }

    public boolean equipWeapon(int index) {
        Item item = inventory.get(index);
        if (item == null || item.getKind() != ItemKind.WEAPON || item.isInUse()) {
            return false;
        }

        if (equippedWeapon != NO_WEAPON) {
            Item oldWeapon = inventory.get(equippedWeapon);
            if (oldWeapon != null) {
                oldWeapon.setState(ItemState.IN_INVENTORY);
            }
        }

        item.setState(ItemState.IN_USE);
        equippedWeapon = index;
        recalculateStats();
        return true;
    }

    public boolean activateArtifact(int index) {
        Item item = inventory.get(index);
        if (item == null || item.getKind() != ItemKind.ARTIFACT || item.isInUse()) {
            return false;
        }
        item.setState(ItemState.IN_USE);
        recalculateStats();
        return true;
    }

    public void removeConsumedItem(int index) {
        Item item = inventory.get(index);
        if (item == null) {
            return;
        }
        item.setState(ItemState.CONSUMED);
        eraseItemAt(index);
    }

    public boolean discardItem(int index) {
        Item item = inventory.get(index);
        if (item == null) {
            return false;
        }
        if (equippedWeapon == index) {
            equippedWeapon = NO_WEAPON;
        }
        item.setState(ItemState.CONSUMED);
        eraseItemAt(index);
        recalculateStats();
        return true;
    }

    public boolean consumeKey() {
        List<Item> items = inventory.items();
        for (int i = 0; i < items.size(); ++i) {
            Item item = items.get(i);
            if (item != null && item.getKind() == ItemKind.CONSUMABLE) {
                Consumable consumable = (Consumable) item;
                if (consumable.getEffect() == ConsumableEffect.KEY) {
                    consumable.setState(ItemState.CONSUMED);
                    eraseItemAt(i);
                    return true;
                }
            }
        }
        return false;
    }

    public void addGold(Gold amount) {
        gold = gold.plus(amount);
    }

    public boolean canAfford(Gold amount) {
        return gold.totalCopper() >= amount.totalCopper();
    }

    public boolean trySpendGold(Gold amount) {
        if (amount.totalCopper() < 0 || !canAfford(amount)) {
            return false;
        }
        gold = gold.minus(amount);
        return true;
    }

    public void addShield(int amount) {
        if (amount > 0) {
            shield += amount;
        }
    }

    public void onCombatStart() {
        if (shieldAtCombatStart > 0) {
            shield += shieldAtCombatStart;
        }
    }

    public int heal(int amount) {
        if (amount <= 0 || health >= maxHealth) {
            return 0;
        }
        int healed = Math.min(amount, maxHealth - health);
        health += healed;
        return healed;
    }

    public int healByPercent(int percent) {
        if (percent <= 0) {
            return 0;
        }
        int amount = Math.max(1, maxHealth * percent / 100);
        return heal(amount);
    }

    public DamageResult takeHit(int incomingDamage) {
        if (incomingDamage <= 0) {
            return new DamageResult(0, 0);
        }
        int absorbed = Math.min(shield, incomingDamage);
        shield -= absorbed;
        int remaining = incomingDamage - absorbed;
        int healthBefore = health;
        health = Math.max(0, health - remaining);
        return new DamageResult(absorbed, healthBefore - health);
    }

    public HeroClass getHeroClass() {
        return heroClass;
    }

    public String getName() {
        return name;
    }

    public String getDescription() {
        return description;
    }

    public CharacterBaseStats getBaseStats() {
        return base;
    }

    public int getHealth() {
        return health;
    }

    public int getMaxHealth() {
        return maxHealth;
    }

    public int getDamage() {
        return damage;
    }

    public int getMoveSpeed() {
        return moveSpeed;
    }

    public int getAttackSpeed() {
        return attackSpeed;
    }

    public int getLifestealPercent() {
        return lifestealPercent;
    }

    public int getShield() {
        return shield;
    }

    public int getShieldAtCombatStart() {
        return shieldAtCombatStart;
    }

    public Gold getGold() {
        return gold;
    }

    public boolean isAlive() {
        return health > 0;
    }

    public boolean hasEquippedWeapon() {
        return equippedWeapon != NO_WEAPON;
    }

    public Inventory getInventory() {
        return inventory;
    }

    public Item getItem(int index) {
        return inventory.get(index);
    }
}
