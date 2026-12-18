import java.util.Locale;
import java.util.Objects;

public record Gold(long copper) implements Comparable<Gold> {
    public static Gold of(long gold, int copper) {
        return new Gold(gold * 100L + copper);
    }

    public static Gold of(long gold) {
        return of(gold, 0);
    }

    public long goldPart() {
        return copper / 100L;
    }

    public int copperPart() {
        return (int) Math.abs(copper % 100L);
    }

    public Gold plus(Gold other) {
        Objects.requireNonNull(other, "other");
        return new Gold(this.copper + other.copper);
    }

    public Gold times(int multiplier) {
        return new Gold(this.copper * multiplier);
    }

    @Override
    public int compareTo(Gold other) {
        Objects.requireNonNull(other, "other");
        return Long.compare(this.copper, other.copper);
    }

    @Override
    public String toString() {
        long absCopper = Math.abs(copper);
        String sign = copper < 0 ? "-" : "";
        return String.format(Locale.ROOT, "%s%d,%02d зол.", sign, absCopper / 100L, absCopper % 100L);
    }
}