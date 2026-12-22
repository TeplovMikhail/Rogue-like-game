import java.util.Locale;

public final class Gold implements Comparable<Gold> {
    private final long copper;

    public Gold() {
        this.copper = 0L;
    }

    public Gold(long gold) {
        this(gold, 0);
    }

    public Gold(long gold, int copper) {
        this.copper = gold * 100L + copper;
    }

    private Gold(long copper, boolean raw) {
        this.copper = copper;
    }

    public static Gold of(long gold) {
        return new Gold(gold);
    }

    public static Gold of(long gold, int copper) {
        return new Gold(gold, copper);
    }

    public long getGoldPart() {
        return copper / 100L;
    }

    public long getCopperPart() {
        return copper % 100L;
    }

    public long totalCopper() {
        return copper;
    }

    public Gold plus(Gold other) {
        return new Gold(copper + other.copper, true);
    }

    public Gold minus(Gold other) {
        return new Gold(copper - other.copper, true);
    }

    public Gold times(int multiplier) {
        return new Gold(copper * multiplier, true);
    }

    @Override
    public int compareTo(Gold other) {
        return Long.compare(copper, other.copper);
    }

    @Override
    public boolean equals(Object other) {
        return other instanceof Gold money && copper == money.copper;
    }

    @Override
    public int hashCode() {
        return Long.hashCode(copper);
    }

    @Override
    public String toString() {
        long absCopper = copper < 0 ? -copper : copper;
        String sign = copper < 0 ? "-" : "";
        return String.format(Locale.ROOT, "%s%d,%02d зол.", sign, absCopper / 100L, absCopper % 100L);
    }
}
