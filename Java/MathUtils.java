import java.util.Objects;

public final class MathUtils {
    private MathUtils() {
    }

    public static <T extends Number> double calculatePercent(T part, T whole) {
        Objects.requireNonNull(part, "part");
        Objects.requireNonNull(whole, "whole");
        double wholeValue = whole.doubleValue();
        if (wholeValue == 0.0) {
            throw new IllegalArgumentException("calculatePercent: делитель равен нулю");
        }
        return 100.0 * part.doubleValue() / wholeValue;
    }
}