import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;

public final class ItemFactory {
    private record WeaponTemplate(String name, String description, int damageBonus, int value) {
    }

    private record ArtifactTemplate(String name, String description, int value, StatBonus bonus) {
    }

    private static final WeaponTemplate[][] WEAPONS = {
        {
            new WeaponTemplate("Короткий меч", "Надёжный клинок подземного наёмника.", 4, 30),
            new WeaponTemplate("Боевой топор", "Тяжёлый, но сильно бьёт.", 5, 35),
            new WeaponTemplate("Булава стражника", "Простая, зато безотказная.", 4, 30),
            new WeaponTemplate("Копьё ополченца", "Держит врага на расстоянии.", 4, 30)
        },
        {
            new WeaponTemplate("Рунный клинок", "На лезвии светятся древние знаки.", 8, 70),
            new WeaponTemplate("Секира палача", "Повидала немало голов.", 9, 80),
            new WeaponTemplate("Жезл пламени", "Выпускает сгустки огня.", 8, 70),
            new WeaponTemplate("Клинок ветерана", "Оружие опытного бойца.", 8, 75)
        },
        {
            new WeaponTemplate("Клинок зари", "Режет тьму, как рассвет.", 13, 130),
            new WeaponTemplate("Молот титанов", "Сокрушает любую броню.", 15, 150),
            new WeaponTemplate("Коса жнеца", "Собирает души врагов.", 13, 130),
            new WeaponTemplate("Копьё дракона", "Пронзает даже каменную чешую.", 14, 140)
        }
    };

    private static final ArtifactTemplate[] ARTIFACTS = {
        artifact("Сердце титана", "Увеличивает максимальное здоровье на 30.", 80, 30, 0, 0, 0, 0, 0),
        artifact("Кольцо силы", "Увеличивает урон на 5.", 75, 0, 5, 0, 0, 0, 0),
        artifact("Сапоги ветра", "Увеличивают скорость бега на 2.", 60, 0, 0, 2, 0, 0, 0),
        artifact("Перчатка берсерка", "Увеличивает скорость атаки на 1 — дополнительный удар в раунде.", 110, 0, 0, 0, 1, 0, 0),
        artifact("Кровавый амулет", "Даёт +2 к урону и восстанавливает 25% нанесённого урона.", 90, 0, 2, 0, 0, 25, 0),
        artifact("Оберег стойкости", "Даёт +20 к максимальному здоровью и 15 щита в начале каждого боя.", 85, 20, 0, 0, 0, 0, 15)
    };

    private final Random rng;
    private final Set<String> generatedArtifacts;

    public ItemFactory(Random rng) {
        this.rng = rng;
        this.generatedArtifacts = new HashSet<>();
    }

    private static ArtifactTemplate artifact(String name, String description, int value,
            int maxHealth, int damage, int moveSpeed, int attackSpeed, int lifestealPercent, int shieldAtCombatStart) {
        StatBonus bonus = new StatBonus();
        bonus.maxHealth = maxHealth;
        bonus.damage = damage;
        bonus.moveSpeed = moveSpeed;
        bonus.attackSpeed = attackSpeed;
        bonus.lifestealPercent = lifestealPercent;
        bonus.shieldAtCombatStart = shieldAtCombatStart;
        return new ArtifactTemplate(name, description, value, bonus);
    }

    public void reset() {
        generatedArtifacts.clear();
    }

    public void markArtifactUsed(String name) {
        generatedArtifacts.add(name);
    }

    public Weapon createWeapon(int level) {
        int tier = Math.max(1, Math.min(3, level)) - 1;
        WeaponTemplate[] row = WEAPONS[tier];
        WeaponTemplate template = row[rng.nextInt(row.length)];
        StatBonus bonus = new StatBonus();
        bonus.damage = template.damageBonus();
        return new Weapon(template.name(), template.description(), template.value(), bonus);
    }

    public Artifact createArtifact() {
        List<Integer> available = new ArrayList<>();
        for (int i = 0; i < ARTIFACTS.length; ++i) {
            if (!generatedArtifacts.contains(ARTIFACTS[i].name())) {
                available.add(i);
            }
        }
        if (available.isEmpty()) {
            return null;
        }
        ArtifactTemplate template = ARTIFACTS[available.get(rng.nextInt(available.size()))];
        generatedArtifacts.add(template.name());
        return new Artifact(template.name(), template.description(), template.value(), template.bonus());
    }

    public Consumable createHealingPotion() {
        return new Consumable(
                "Зелье лечения",
                "Восстанавливает 50% максимального здоровья.",
                25,
                ConsumableEffect.HEAL,
                50);
    }

    public Consumable createShieldScroll() {
        return new Consumable(
                "Свиток щита",
                "Окружает героя барьером на 35 единиц урона.",
                30,
                ConsumableEffect.SHIELD,
                35);
    }

    public Consumable createKey() {
        return new Consumable(
                "Ключ от сокровищницы",
                "Открывает запертую сокровищницу (тратится при входе).",
                20,
                ConsumableEffect.KEY,
                1);
    }

    public Consumable createConsumable(boolean allowKey) {
        int roll = rng.nextInt(100);
        if (!allowKey) {
            return roll < 60 ? createHealingPotion() : createShieldScroll();
        }
        if (roll < 45) {
            return createHealingPotion();
        }
        if (roll < 75) {
            return createShieldScroll();
        }
        return createKey();
    }

    public Item createEquipment(int level, boolean allowArtifact) {
        if (allowArtifact && rng.nextInt(100) < 50) {
            Artifact artifact = createArtifact();
            if (artifact != null) {
                return artifact;
            }
        }
        return createWeapon(level);
    }

    public Item createTreasureItem(int level, boolean elite) {
        int equipmentChance = elite ? 70 : 55;
        if (rng.nextInt(100) < equipmentChance) {
            return createEquipment(level + (elite ? 1 : 0), true);
        }
        return createConsumable(true);
    }

    public Item createBossTrophy(int level) {
        if (rng.nextInt(100) < 65) {
            return createEquipment(level + 1, true);
        }
        return createConsumable(true);
    }
}
