public interface AttackStrategy {
    int computeDamage(int baseDamage, int bonus);

    String getStrategyName();
}
