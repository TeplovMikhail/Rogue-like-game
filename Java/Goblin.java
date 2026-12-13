import java.util.Objects;

public class Goblin extends BaseEnemy {
    private final int agility;

    public Goblin(String name, int health, int damage, int agility, Loot loot) {
        super(name, health, damage, loot);
        this.agility = Math.max(0, agility);
        System.out.println("  [Конструктор Goblin] Ловкость: " + this.agility);
    }

    public Goblin() {
        this("Гоблин", 15, 3, 2, new Loot());
    }

    public Goblin(Goblin other) {
        super(other);
        this.agility = other.agility;
        System.out.println("  [Копирование Goblin]");
    }

    public int getAgility() {
        return agility;
    }

    @Override
    public int calculateAttackDamage() {
        return getDamage() + agility / 2;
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