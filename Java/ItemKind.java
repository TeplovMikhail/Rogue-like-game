public enum ItemKind {
    WEAPON("оружие"),
    ARTIFACT("артефакт"),
    CONSUMABLE("расходник");

    private final String label;

    ItemKind(String label) {
        this.label = label;
    }

    public String getLabel() {
        return label;
    }
}
