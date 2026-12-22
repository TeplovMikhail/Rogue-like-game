import java.util.ArrayList;
import java.util.List;

public final class Inventory {
    private final int capacity;
    private final List<Item> items;

    public Inventory() {
        this(6);
    }

    public Inventory(int capacity) {
        this.capacity = Math.max(1, capacity);
        this.items = new ArrayList<>();
    }

    public int getCapacity() {
        return capacity;
    }

    public int size() {
        return items.size();
    }

    public boolean isFull() {
        return items.size() >= capacity;
    }

    public boolean isEmpty() {
        return items.isEmpty();
    }

    public boolean add(Item item) {
        if (item == null || isFull()) {
            return false;
        }
        if (item.getState() == ItemState.IN_ROOM) {
            item.setState(ItemState.IN_INVENTORY);
        }
        items.add(item);
        return true;
    }

    public boolean removeAt(int index) {
        if (!isValidIndex(index)) {
            return false;
        }
        items.remove(index);
        return true;
    }

    public boolean isValidIndex(int index) {
        return index >= 0 && index < items.size();
    }

    public Item get(int index) {
        if (!isValidIndex(index)) {
            return null;
        }
        return items.get(index);
    }

    public List<Item> items() {
        return items;
    }
}
