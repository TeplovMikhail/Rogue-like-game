import java.util.Objects;

public abstract class BaseEnemy implements Comparable<BaseEnemy> {
    private static int createdCount = 0;

    private final int id;
    private String name;
    private int health;
    private int damage;
    private Loot loot;
    private AttackStrategy attackStrategy;

    public BaseEnemy(String name, int health, int damage, Loot loot, AttackStrategy attackStrategy) {
        this.id = nextId();
        this.name = (name == null || name.isBlank()) ? "Безымянный" : name;

        if (health <= 0) {
            System.out.println("[Ошибка] Здоровье не может быть <= 0. Установлено 1.");
            this.health = 1;
        } else {
            this.health = health;
        }

        if (damage < 0) {
            System.out.println("[Ошибка] Урон не может быть отрицательным. Установлено 0.");
            this.damage = 0;
        } else {
            this.damage = damage;
        }

        this.loot = (loot != null) ? loot : new Loot();
        this.attackStrategy = Objects.requireNonNullElseGet(attackStrategy, StandardAttackStrategy::new);
        System.out.println("[Конструктор BaseEnemy] #" + this.id + " " + this.name + " (HP: " + this.health + ")");
    }

    public BaseEnemy(String name, int health, int damage, Loot loot) {
        this(name, health, damage, loot, new StandardAttackStrategy());
    }

    public BaseEnemy() {
        this("Безымянный", 1, 0, new Loot(), new StandardAttackStrategy());
    }

    protected BaseEnemy(BaseEnemy other) {
        this.id = nextId();
        this.name = other.name;
        this.health = other.health;
        this.damage = other.damage;
        this.loot = new Loot(other.loot);
        this.attackStrategy = other.attackStrategy != null ? other.attackStrategy : new StandardAttackStrategy();
        System.out.println("[Копирование BaseEnemy] #" + this.id + " (копия #" + other.id + ")");
    }

    // Раннее связывание в Java: static-метод привязывается по типу класса на этапе компиляции
    public static String staticBindingKind() {
        return "BaseEnemy (раннее связывание через static)";
    }

    public static int nextId() {
        return ++createdCount;
    }

    public static int getTotalCreated() {
        return createdCount;
    }

    public abstract int calculateAttackDamage();
    public abstract BaseEnemy copy();

    public void setAttackStrategy(AttackStrategy attackStrategy) {
        if (attackStrategy == null) {
            throw new InvalidCombatActionException("стратегия атаки не может быть null");
        }
        this.attackStrategy = attackStrategy;
    }

    public String getStrategyName() {
        return attackStrategy.getStrategyName();
    }

    protected int computeWithStrategy(int bonus) {
        return attackStrategy.computeDamage(damage, bonus);
    }

    // Позднее связывание в Java: обычный метод экземпляра выбирается по реальному типу объекта
    public String describe() {
        return formatHeader()
                + ", базовый урон: " + damage
                + ", стратегия: " + attackStrategy.getStrategyName();
    }

    protected String formatHeader() {
        return "[#" + id + "] " + name + " (HP: " + health + ", Добыча: " + loot.describe() + ")";
    }

    public void takeDamage(int amount) {
        if (amount <= 0) {
            throw new InvalidCombatActionException("урон должен быть больше 0");
        }
        if (!isAlive()) {
            throw new TargetDefeatedException(name);
        }
        this.health -= amount;
        System.out.println(this.name + " получил " + amount + " урона. Осталось HP: " + this.health);
        if (this.health <= 0) {
            System.out.println(this.name + " повержен!");
        }
    }

    public void enterRoom(Room room) {
        if (room != null) {
            room.announceVisitor(this);
        }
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

    public int getDamage() {
        return damage;
    }

    public Loot getLoot() {
        return loot;
    }

    @Override
    public int compareTo(BaseEnemy other) {
        return this.name.compareTo(other.name);
    }

    @Override
    public String toString() {
        return describe();
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        BaseEnemy that = (BaseEnemy) o;
        return health == that.health
                && damage == that.damage
                && Objects.equals(name, that.name)
                && Objects.equals(loot, that.loot);
    }

    @Override
    public int hashCode() {
        return Objects.hash(getClass(), name, health, damage, loot);
    }
}