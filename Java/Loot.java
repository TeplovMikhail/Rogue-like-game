public class Loot {
    private String title;
    private int goldValue;

    public Loot(String title, int goldValue) {
        this.title = (title == null || title.isEmpty()) ? "Хлам" : title;
        this.goldValue = Math.max(0, goldValue);
    }

    public Loot() {
        this.title = "Ничего";
        this.goldValue = 0;
    }

    public Loot(Loot other) {
        this.title = other.title;
        this.goldValue = other.goldValue;
    }

    public String getTitle() {
        return title;
    }

    public int getGoldValue() {
        return goldValue;
    }

    public void setTitle(String title) {
        this.title = title;
    }

    public void setGoldValue(int goldValue) {
        this.goldValue = Math.max(0, goldValue);
    }

    public String describe() {
        return title + " (" + goldValue + " зол.)";
    }
}
