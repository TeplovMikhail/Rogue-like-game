public abstract class Item {
    protected String name;
    protected String description;
    protected int value;
    protected ItemState state;

    protected Item(String name, String description, int value) {
        this.name = (name == null || name.isEmpty()) ? "Безымянный предмет" : name;
        this.description = (description == null || description.isEmpty()) ? "Без описания" : description;
        this.value = Math.max(0, value);
        this.state = ItemState.IN_ROOM;
    }

    public abstract ItemKind getKind();

    public StatBonus getBonus() {
        return new StatBonus();
    }

    public abstract String getActionName();

    public String describe() {
        String text = name + " [" + getKind().getLabel() + "] — " + description;
        if (state == ItemState.IN_USE) {
            text += " (используется)";
        }
        return text;
    }

    public String getName() {
        return name;
    }

    public String getDescription() {
        return description;
    }

    public int getValue() {
        return value;
    }

    public ItemState getState() {
        return state;
    }

    public void setState(ItemState state) {
        this.state = state;
    }

    public boolean isInUse() {
        return state == ItemState.IN_USE;
    }
}
