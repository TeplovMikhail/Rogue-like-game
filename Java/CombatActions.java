import java.util.List;
import java.util.Objects;

public final class CombatActions {
    private CombatActions() {
    }

    public static BaseEnemy findEnemy(List<? extends BaseEnemy> enemies, String name) {
        Objects.requireNonNull(enemies, "enemies");
        if (name == null) {
            return null;
        }
        for (BaseEnemy enemy : enemies) {
            if (enemy != null && name.equals(enemy.getName())) {
                return enemy;
            }
        }
        return null;
    }

    public static BaseEnemy findEnemy(List<? extends BaseEnemy> enemies, int id) {
        Objects.requireNonNull(enemies, "enemies");
        for (BaseEnemy enemy : enemies) {
            if (enemy != null && enemy.getId() == id) {
                return enemy;
            }
        }
        return null;
    }

    static String inspectRosterSummary(CombatRoster<?> roster) {
        Objects.requireNonNull(roster, "roster");
        return "[Пакетный доступ] " + roster.getName()
                + " -> всего: " + roster.size()
                + ", доступно для удара: " + roster.countAlive();
    }
}