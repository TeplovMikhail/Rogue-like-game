public final class Artifact extends Item {
    private final StatBonus bonus;

    public Artifact(String name, String description, int value, StatBonus bonus) {
        super(name, description, value);
        this.bonus = new StatBonus(bonus);
    }

    @Override
    public ItemKind getKind() {
        return ItemKind.ARTIFACT;
    }

    @Override
    public StatBonus getBonus() {
        return new StatBonus(bonus);
    }

    @Override
    public String getActionName() {
        return "Активировать";
    }
}
