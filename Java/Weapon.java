public final class Weapon extends Item {
    private final StatBonus bonus;

    public Weapon(String name, String description, int value, StatBonus bonus) {
        super(name, description, value);
        this.bonus = new StatBonus(bonus);
        this.bonus.maxHealth = 0;
        this.bonus.moveSpeed = 0;
        this.bonus.lifestealPercent = 0;
        this.bonus.shieldAtCombatStart = 0;
        if (this.bonus.damage < 0) {
            this.bonus.damage = 0;
        }
        if (this.bonus.attackSpeed < 0) {
            this.bonus.attackSpeed = 0;
        }
    }

    @Override
    public ItemKind getKind() {
        return ItemKind.WEAPON;
    }

    @Override
    public StatBonus getBonus() {
        return new StatBonus(bonus);
    }

    @Override
    public String getActionName() {
        return "Экипировать";
    }

    @Override
    public String describe() {
        String text = name + " [" + getKind().getLabel() + "] — " + description
                + " (+" + bonus.damage + " к урону";
        if (bonus.attackSpeed > 0) {
            text += ", +" + bonus.attackSpeed + " к скорости атаки";
        }
        text += ")";
        if (state == ItemState.IN_USE) {
            text += " (используется)";
        }
        return text;
    }
}
