public class TargetDefeatedException extends RuntimeException {
    public TargetDefeatedException(String targetName) {
        super("Цель уже повержена: " + targetName);
    }
}
