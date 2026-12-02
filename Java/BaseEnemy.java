import java.util.Objects;

public abstract class BaseEnemy {
    private static int createdCount = 0;

    private final int id;
    private String name;
    private int health;
    private int damage;
    private Loot loot;

    public BaseEnemy(String name, int health, int damage, Loot loot) {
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
        System.out.println("[Конструктор BaseEnemy] #" + this.id + " " + this.name + " (HP: " + this.health + ")");
    }

    public BaseEnemy() {
        this("Безымянный", 1, 0, new Loot());
    }

    protected BaseEnemy(BaseEnemy other) {
        this.id = nextId();
        this.name = other.name;
        this.health = other.health;
        this.damage = other.damage;
        this.loot = new Loot(other.loot);
        System.out.println("[Копирование BaseEnemy] #" + this.id + " (копия #" + other.id + ")");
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
        return formatHeader() + ", базовый урон: " + damage;
    }

    protected String formatHeader() {
        return "[#" + id + "] " + name + " (HP: " + health + ", Добыча: " + loot.describe() + ")";
    }

    public void takeDamage(int damage) {
        if (damage < 0) {
            return;
        }
        this.health -= damage;
        System.out.println(this.name + " получил " + damage + " урона. Осталось HP: " + this.health);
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