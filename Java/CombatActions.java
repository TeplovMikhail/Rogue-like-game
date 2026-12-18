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
        return enemies.stream()
                .filter(enemy -> enemy != null && name.equals(enemy.getName()))
                .map(enemy -> (BaseEnemy) enemy)
                .findFirst()
                .orElse(null);
    }

    public static BaseEnemy findEnemy(List<? extends BaseEnemy> enemies, int id) {
        Objects.requireNonNull(enemies, "enemies");
        return enemies.stream()
                .filter(enemy -> enemy != null && enemy.getId() == id)
                .map(enemy -> (BaseEnemy) enemy)
                .findFirst()
                .orElse(null);
    }

    static String inspectRosterSummary(CombatRoster<?> roster) {
        Objects.requireNonNull(roster, "roster");
        return "[Пакетный доступ] " + roster.getName()
                + " -> всего: " + roster.size()
                + ", доступно для удара: " + roster.countAlive();
    }
}
