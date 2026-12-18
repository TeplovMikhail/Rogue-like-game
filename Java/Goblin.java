import java.util.Objects;

public class Goblin extends BaseEnemy implements Damageable {
    private final int agility;

    public Goblin(String name, int health, int damage, int agility, Loot loot, AttackStrategy strategy) {
        super(name, health, damage, loot, strategy);
        this.agility = Math.max(0, agility);
        System.out.println("  [Конструктор Goblin] Ловкость: " + this.agility);
    }

    public Goblin(String name, int health, int damage, int agility, Loot loot) {
        this(name, health, damage, agility, loot, new StandardAttackStrategy());
    }

    public Goblin() {
        this("Гоблин", 15, 3, 2, new Loot(), new StandardAttackStrategy());
    }

    public Goblin(Goblin other) {
        super(other);
        this.agility = other.agility;
        System.out.println("  [Копирование Goblin]");
    }

    public static String staticBindingKind() {
        return "Goblin (скрыто для static)";
    }

    public int getAgility() {
        return agility;
    }

    @Override
    public int calculateAttackDamage() {
        return computeWithStrategy(agility / 2);
    }

    @Override
    public BaseEnemy copy() {
        return new Goblin(this);
    }

    @Override
    public String describe() {
        return super.describe() + ", класс: Гоблин (ловкость: " + agility
                + ", итоговый урон: " + calculateAttackDamage() + ")";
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
        if (!(o instanceof Goblin other)) return false;
        if (!super.equals(o)) return false;
        return agility == other.agility;
    }

    @Override
    public int hashCode() {
        return Objects.hash(super.hashCode(), agility);
    }
}