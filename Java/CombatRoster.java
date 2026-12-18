import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class CombatRoster<T extends Damageable> {
    private final String name;
    private final List<T> members = new ArrayList<>();

    public CombatRoster(String name) {
        this.name = (name == null || name.isBlank()) ? "Отряд" : name;
    }

    public void add(T member) {
        if (member != null) {
            members.add(member);
        }
    }

    public String getName() {
        return name;
    }

    public int size() {
        return members.size();
    }

    public T get(int index) {
        return members.get(index);
    }

    public int countAlive() {
        return (int) members.stream()
                .filter(member -> member != null && member.canReceiveDamage())
                .count();
    }

    public void removeDefeated() {
        members.removeIf(member -> member == null || !member.canReceiveDamage());
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(members);
        members.clear();
        return released;
    }

    public <U extends T> void absorbAll(CombatRoster<U> other) {
        Objects.requireNonNull(other, "other");
        members.addAll(other.releaseAll());
    }

    @Override
    public String toString() {
        return "CombatRoster{" + name + ", участников: " + members.size() + "}";
    }
}
