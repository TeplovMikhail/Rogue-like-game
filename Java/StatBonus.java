public final class StatBonus {
    public int maxHealth;
    public int damage;
    public int moveSpeed;
    public int attackSpeed;
    public int lifestealPercent;
    public int shieldAtCombatStart;

    public StatBonus() {
    }

    public StatBonus(StatBonus other) {
        this.maxHealth = other.maxHealth;
        this.damage = other.damage;
        this.moveSpeed = other.moveSpeed;
        this.attackSpeed = other.attackSpeed;
        this.lifestealPercent = other.lifestealPercent;
        this.shieldAtCombatStart = other.shieldAtCombatStart;
    }

    public void add(StatBonus other) {
        maxHealth += other.maxHealth;
        damage += other.damage;
        moveSpeed += other.moveSpeed;
        attackSpeed += other.attackSpeed;
        lifestealPercent += other.lifestealPercent;
        shieldAtCombatStart += other.shieldAtCombatStart;
    }

    public StatBonus plus(StatBonus other) {
        StatBonus result = new StatBonus(this);
        result.add(other);
        return result;
    }
}
