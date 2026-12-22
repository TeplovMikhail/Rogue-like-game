public final class StandardAttackStrategy implements AttackStrategy {
    @Override
    public int computeDamage(int baseDamage, int bonus) {
        int safeBase = Math.max(0, baseDamage);
        int safeBonus = Math.max(0, bonus);
        return safeBase + safeBonus;
    }

    @Override
    public String getStrategyName() {
        return "Обычная атака";
    }
}
