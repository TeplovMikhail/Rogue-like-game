import java.util.Objects;

public final class Boss extends BaseEnemy implements Damageable {
    private final String title;
    private final int rageMultiplier;

    public Boss(String name, int health, int damage, String title, int rageMultiplier, Loot loot, AttackStrategy strategy) {
        super(name, health, damage, loot, strategy);
        this.title = (title == null || title.isBlank()) ? "Владыка" : title;
        this.rageMultiplier = Math.max(1, rageMultiplier);
        System.out.println("  [Конструктор Boss] Титул: " + this.title);
    }

    public Boss(String name, int health, int damage, String title, int rageMultiplier, Loot loot) {
        this(name, health, damage, title, rageMultiplier, loot, new StandardAttackStrategy());
    }

    public Boss() {
        this("Безымянный босс", 100, 15, "Владыка", 2, new Loot(), new StandardAttackStrategy());
    }

    public Boss(Boss other) {
        super(other);
        this.title = other.title;
        this.rageMultiplier = other.rageMultiplier;
        System.out.println("  [Копирование Boss]");
    }

    @Override
    public int calculateAttackDamage() {
        return computeWithStrategy(getDamage() * (rageMultiplier - 1));
    }

    @Override
    public BaseEnemy copy() {
        return new Boss(this);
    }

    @Override
    public String describe() {
        return "=== БОСС === " + title + " | " + formatHeader()
                + " | Стратегия: " + getStrategyName()
                + " | Ярость x" + rageMultiplier
                + " (удар: " + calculateAttackDamage() + ")";
    }

    @Override
    public void receiveDamage(int amount) {
        takeDamage(amount);
    }

    @Override
    public boolean canReceiveDamage() {
        return isAlive();
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof Boss other)) return false;
        if (!super.equals(o)) return false;
        return rageMultiplier == other.rageMultiplier && Objects.equals(title, other.title);
    }

    @Override
    public int hashCode() {
        return Objects.hash(super.hashCode(), title, rageMultiplier);
    }
}