public final class BerserkAttackStrategy implements AttackStrategy {
    private final int multiplier;

    public BerserkAttackStrategy() {
        this(2);
    }

    public BerserkAttackStrategy(int multiplier) {
        this.multiplier = multiplier > 0 ? multiplier : 2;
    }

    @Override
    public int computeDamage(int baseDamage, int bonus) {
        int safeBase = Math.max(0, baseDamage);
        int safeBonus = Math.max(0, bonus);
        return (safeBase + safeBonus) * multiplier;
    }

    @Override
    public String getStrategyName() {
        return "Ярость берсерка";
    }
}
