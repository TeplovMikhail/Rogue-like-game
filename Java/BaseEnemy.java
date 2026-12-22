public abstract class BaseEnemy {
    private static int createdCount = 0;

    private final int id;
    private final String name;
    private int health;
    private int maxHealth;
    private final int damage;
    private Loot loot;
    private AttackStrategy strategy;

    public BaseEnemy(String name, int health, int damage, Loot loot, AttackStrategy strategy) {
        this.id = nextId();
        this.name = (name == null || name.isEmpty()) ? "Безымянный" : name;
        this.health = health <= 0 ? 1 : health;
        this.damage = Math.max(0, damage);
        this.loot = loot != null ? loot : new Loot();
        this.strategy = strategy != null ? strategy : new StandardAttackStrategy();
        this.maxHealth = this.health;
    }

    public BaseEnemy(String name, int health, int damage, Loot loot) {
        this(name, health, damage, loot, null);
    }

    public BaseEnemy() {
        this("Безымянный", 1, 0, new Loot(), new StandardAttackStrategy());
    }

    protected BaseEnemy(BaseEnemy other) {
        this.id = nextId();
        this.name = other.name;
        this.health = other.health;
        this.maxHealth = other.maxHealth;
        this.damage = other.damage;
        this.loot = other.loot != null ? new Loot(other.loot) : new Loot();
        this.strategy = new StandardAttackStrategy();
    }

    public static int nextId() {
        return ++createdCount;
    }

    public static int getTotalCreated() {
        return createdCount;
    }

    public abstract int calculateAttackDamage();

    public abstract BaseEnemy copy();

    public String describe() {
        return formatHeader() + ", лут: " + (loot != null ? loot.describe() : "нет");
    }

    public void setAttackStrategy(AttackStrategy strategy) {
        if (strategy == null) {
            throw new InvalidCombatActionException("стратегия атаки не может быть пустой");
        }
        this.strategy = strategy;
    }

    public String getStrategyName() {
        return strategy != null ? strategy.getStrategyName() : "Без стратегии";
    }

    protected int computeStrategyDamage(int bonus) {
        if (strategy == null) {
            return damage + (bonus > 0 ? bonus : 0);
        }
        return strategy.computeDamage(damage, bonus);
    }

    protected String formatHeader() {
        return "#" + id + " " + name
                + " (HP: " + health
                + ", базовый урон: " + damage + ")";
    }

    public int mitigateDamage(int rawDamage) {
        return rawDamage;
    }

    public void takeDamage(int damage) {
        if (damage <= 0) {
            throw new InvalidCombatActionException("некорректное значение урона");
        }
        if (!isAlive()) {
            throw new TargetDefeatedException(name);
        }
        int finalDamage = Math.max(1, mitigateDamage(damage));
        health = Math.max(0, health - finalDamage);
    }

    public boolean isAlive() {
        return health > 0;
    }

    public int getId() {
        return id;
    }

    public String getName() {
        return name;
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

    public Loot getLoot() {
        return loot;
    }

    @Override
    public boolean equals(Object other) {
        return other instanceof BaseEnemy enemy && id == enemy.id;
    }

    @Override
    public int hashCode() {
        return Integer.hashCode(id);
    }

    @Override
    public String toString() {
        return describe();
    }
}
