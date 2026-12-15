public class InvalidCombatActionException extends RuntimeException {
    public InvalidCombatActionException(String message) {
        super("Нарушение боевого правила: " + message);
    }
}