public final class Skeleton extends BaseEnemy {
    private final int armor;

    public Skeleton(String name, int health, int damage, int armor, Loot loot, AttackStrategy strategy) {
        super(name, health, damage, loot, strategy);
        this.armor = Math.max(0, armor);
    }

    public Skeleton(String name, int health, int damage, int armor, Loot loot) {
        this(name, health, damage, armor, loot, null);
    }

    public Skeleton(Skeleton other) {
        super(other);
        this.armor = other.armor;
    }

    @Override
    public int mitigateDamage(int rawDamage) {
        return Math.max(1, rawDamage - armor);
    }

    @Override
    public int calculateAttackDamage() {
        return computeStrategyDamage(armor / 2);
    }

    @Override
    public BaseEnemy copy() {
        return new Skeleton(this);
    }

    @Override
    public String describe() {
        return super.describe()
                + ", класс: Скелет (броня: " + armor
                + ", стратегия: " + getStrategyName()
                + ", итоговый урон: " + calculateAttackDamage() + ")";
    }

    public int getArmor() {
        return armor;
    }
}
