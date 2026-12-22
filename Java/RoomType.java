public enum RoomType {
    ENTRANCE("Вход"),
    COMBAT("Бой"),
    TREASURE("Сокровищница"),
    SHRINE("Источник"),
    SHOP("Магазин"),
    BOSS("Логово босса");

    private final String label;

    RoomType(String label) {
        this.label = label;
    }

    public String getLabel() {
        return label;
    }
}
