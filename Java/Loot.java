import java.util.Objects;

public class Loot {
    private String title;
    private int goldValue;

    public Loot(String title, int goldValue) {
        this.title = (title == null || title.isBlank()) ? "Хлам" : title;
        this.goldValue = Math.max(0, goldValue);
    }

    public Loot() {
        this("Ничего", 0);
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
        this.title = (title == null || title.isBlank()) ? "Хлам" : title;
    }

    public void setGoldValue(int goldValue) {
        this.goldValue = Math.max(0, goldValue);
    }

    public String describe() {
        return title + " (" + goldValue + " зол.)";
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof Loot other)) return false;
        return goldValue == other.goldValue && Objects.equals(title, other.title);
    }

    @Override
    public int hashCode() {
        return Objects.hash(title, goldValue);
    }
}