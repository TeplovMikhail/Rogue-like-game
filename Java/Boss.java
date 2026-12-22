public final class Boss extends BaseEnemy {
    private final String title;
    private final int rageMultiplier;
    private boolean enraged;

    public Boss(String name, int health, int damage, String title, int rageMultiplier, Loot loot, AttackStrategy strategy) {
        super(name, health, damage, loot, strategy);
        this.title = (title == null || title.isEmpty()) ? "Владыка" : title;
        this.rageMultiplier = Math.max(1, rageMultiplier);
        this.enraged = false;
    }

    public Boss(String name, int health, int damage, String title, int rageMultiplier, Loot loot) {
        this(name, health, damage, title, rageMultiplier, loot, null);
    }

    public Boss() {
        super();
        this.title = "Безымянный босс";
        this.rageMultiplier = 2;
        this.enraged = false;
    }

    public Boss(Boss other) {
        super(other);
        this.title = other.title;
        this.rageMultiplier = other.rageMultiplier;
        this.enraged = other.enraged;
    }

    @Override
    public int calculateAttackDamage() {
        return computeStrategyDamage(getDamage() * (rageMultiplier - 1));
    }

    @Override
    public BaseEnemy copy() {
        return new Boss(this);
    }

    @Override
    public String describe() {
        return "=== БОСС === " + title + " | " + formatHeader()
                + " | Ярость x" + rageMultiplier
                + " | Стратегия: " + getStrategyName()
                + " (удар: " + calculateAttackDamage() + ")";
    }

    public boolean tryEnrage() {
        if (enraged || !isAlive()) {
            return false;
        }
        if (getHealth() * 2 > getMaxHealth()) {
            return false;
        }
        enraged = true;
        setAttackStrategy(new BerserkAttackStrategy(2));
        return true;
    }

    public boolean isEnraged() {
        return enraged;
    }

    public int getRageMultiplier() {
        return rageMultiplier;
    }

    public String getTitle() {
        return title;
    }
}
