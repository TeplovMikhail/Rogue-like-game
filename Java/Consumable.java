public final class Consumable extends Item {
    private final ConsumableEffect effect;
    private final int power;

    public Consumable(String name, String description, int value, ConsumableEffect effect, int power) {
        super(name, description, value);
        this.effect = effect;
        this.power = Math.max(1, power);
    }

    @Override
    public ItemKind getKind() {
        return ItemKind.CONSUMABLE;
    }

    @Override
    public String getActionName() {
        return "Использовать";
    }

    public ConsumableEffect getEffect() {
        return effect;
    }

    public int getPower() {
        return power;
    }
}
