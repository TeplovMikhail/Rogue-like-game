public class InvalidCombatActionException extends CombatRuleException {
    public InvalidCombatActionException(String detail) {
        super("Нарушение боевого правила: " + detail);
    }
}
