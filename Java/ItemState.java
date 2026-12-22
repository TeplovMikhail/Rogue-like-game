public enum ItemState {
    IN_ROOM("в комнате"),
    IN_INVENTORY("в инвентаре"),
    IN_USE("используется"),
    CONSUMED("использован");

    private final String label;

    ItemState(String label) {
        this.label = label;
    }

    public String getLabel() {
        return label;
    }
}
