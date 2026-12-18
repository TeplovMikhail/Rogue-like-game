public class Room {
    private BaseEnemy enemy;

    public Room() {
        this.enemy = null;
        System.out.println("Создана комната");
    }

    public void setEnemy(BaseEnemy enemy) {
        this.enemy = enemy;
        if (this.enemy != null) {
            System.out.println("Противник помещён в комнату");
        }
    }

    public void describe() {
        System.out.print("Осмотр комнаты: ");
        if (enemy == null) {
            System.out.println("Комната пуста");
            return;
        }
        System.out.println("В комнате находится враг:");
        System.out.println("  " + enemy.describe());
    }

    public void attackEnemy(int damage) {
        if (damage <= 0) {
            throw new InvalidCombatActionException("невозможно атаковать уроном <= 0");
        }

        if (enemy == null) {
            throw new InvalidCombatActionException("в комнате нет противника");
        }

        if (!enemy.isAlive()) {
            throw new TargetDefeatedException(enemy.getName());
        }

        enemy.takeDamage(damage);
    }

    public void announceVisitor(BaseEnemy visitor) {
        System.out.println("[Комната оповещает] Вошел: " + visitor.describe());
    }

    @Override
    public String toString() {
        return "Комната {содержит: " + (enemy != null ? enemy.describe() : "пусто") + "}";
    }
}