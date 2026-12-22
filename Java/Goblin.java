public final class Goblin extends BaseEnemy {
    private final int agility;

    public Goblin(String name, int health, int damage, int agility, Loot loot, AttackStrategy strategy) {
        super(name, health, damage, loot, strategy);
        this.agility = Math.max(0, agility);
    }

    public Goblin(String name, int health, int damage, int agility, Loot loot) {
        this(name, health, damage, agility, loot, null);
    }

    public Goblin() {
        super();
        this.agility = 1;
    }

    public Goblin(Goblin other) {
        super(other);
        this.agility = other.agility;
    }

    @Override
    public int calculateAttackDamage() {
        return computeStrategyDamage(agility / 2);
    }

    @Override
    public BaseEnemy copy() {
        return new Goblin(this);
    }

    @Override
    public String describe() {
        return super.describe()
                + ", класс: Гоблин (ловкость: " + agility
                + ", стратегия: " + getStrategyName()
                + ", итоговый урон: " + calculateAttackDamage() + ")";
    }

    public int getAgility() {
        return agility;
    }
}
