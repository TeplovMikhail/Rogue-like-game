import java.util.Comparator;
import java.util.List;
import java.util.Objects;

public final class BattleAnalytics {
    private BattleAnalytics() {
    }

    public static Gold totalGold(List<Gold> rewards) {
        Objects.requireNonNull(rewards, "rewards");
        return rewards.stream().reduce(Gold.of(0), Gold::plus);
    }

    public static BaseEnemy weakest(List<? extends BaseEnemy> enemies) {
        Objects.requireNonNull(enemies, "enemies");
        return enemies.stream()
                .filter(Objects::nonNull)
                .min(Comparator.comparingInt(BaseEnemy::getHealth))
                .orElse(null);
    }

    public static BaseEnemy strongest(List<? extends BaseEnemy> enemies) {
        Objects.requireNonNull(enemies, "enemies");
        return enemies.stream()
                .filter(Objects::nonNull)
                .max(Comparator.comparingInt(BaseEnemy::calculateAttackDamage))
                .orElse(null);
    }

    public static List<BaseEnemy> copyAlive(List<? extends BaseEnemy> enemies) {
        Objects.requireNonNull(enemies, "enemies");
        return enemies.stream()
                .filter(enemy -> enemy != null && enemy.isAlive())
                .map(enemy -> (BaseEnemy) enemy)
                .toList();
    }

    public static boolean hasWounded(List<? extends BaseEnemy> enemies, int healthThreshold) {
        Objects.requireNonNull(enemies, "enemies");
        return enemies.stream()
                .anyMatch(enemy -> enemy != null && enemy.isAlive() && enemy.getHealth() < healthThreshold);
    }

    public static String describeReward(Reward reward) {
        Objects.requireNonNull(reward, "reward");
        return switch (reward) {
            case Reward.GoldReward gold -> "золотом: " + gold.amount();
            case Reward.ItemReward item -> "предмет: " + item.title() + " (" + item.value() + " зол.)";
            case Reward.HealReward heal -> "лечение: +" + heal.health() + " HP";
        };
    }
}
