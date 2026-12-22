public final class Orc extends BaseEnemy {
    private final int initialHealth;

    public Orc(String name, int health, int damage, Loot loot, AttackStrategy strategy) {
        super(name, health, damage, loot, strategy);
        this.initialHealth = getMaxHealth();
    }

    public Orc(String name, int health, int damage, Loot loot) {
        this(name, health, damage, loot, null);
    }

    public Orc(Orc other) {
        super(other);
        this.initialHealth = other.initialHealth;
    }

    public int getFuryBonus() {
        if (!isAlive() || initialHealth <= 0) {
            return 0;
        }
        int missing = initialHealth - getHealth();
        return missing > 0 ? Math.min(10, missing / 4) : 0;
    }

    @Override
    public int calculateAttackDamage() {
        return computeStrategyDamage(getFuryBonus());
    }

    @Override
    public BaseEnemy copy() {
        return new Orc(this);
    }

    @Override
    public String describe() {
        return super.describe()
                + ", класс: Орк (ярость: +" + getFuryBonus()
                + " к урону, стратегия: " + getStrategyName()
                + ", итоговый урон: " + calculateAttackDamage() + ")";
    }

    public int getInitialHealth() {
        return initialHealth;
    }
}
