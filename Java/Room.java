import java.util.ArrayList;
import java.util.List;

public final class Room {
    private String name;
    private String description;
    private final RoomType type;
    private final List<BaseEnemy> enemies;
    private final List<Item> items;
    private final List<ShopOffer> shopOffers;
    private final List<Integer> neighbors;
    private Gold gold;
    private boolean visited;
    private boolean cleared;
    private boolean locked;

    public Room() {
        this.name = "Комната";
        this.description = "";
        this.type = RoomType.COMBAT;
        this.enemies = new ArrayList<>();
        this.items = new ArrayList<>();
        this.shopOffers = new ArrayList<>();
        this.neighbors = new ArrayList<>();
        this.gold = new Gold();
        this.visited = false;
        this.cleared = false;
        this.locked = false;
    }

    public Room(String name, String description, RoomType type) {
        this.name = (name == null || name.isEmpty()) ? "Комната" : name;
        this.description = (description == null || description.isEmpty()) ? "Тихая и пустая комната." : description;
        this.type = type;
        this.enemies = new ArrayList<>();
        this.items = new ArrayList<>();
        this.shopOffers = new ArrayList<>();
        this.neighbors = new ArrayList<>();
        this.gold = new Gold();
        this.visited = false;
        this.cleared = false;
        this.locked = false;
    }

    public String getName() {
        return name;
    }

    public String getDescription() {
        return description;
    }

    public RoomType getType() {
        return type;
    }

    public void setName(String name) {
        this.name = name;
    }

    public void setDescription(String description) {
        this.description = description;
    }

    public void addEnemy(BaseEnemy enemy) {
        if (enemy != null) {
            enemies.add(enemy);
        }
    }

    public List<BaseEnemy> getEnemies() {
        return enemies;
    }

    public List<BaseEnemy> getLivingEnemies() {
        List<BaseEnemy> living = new ArrayList<>();
        for (BaseEnemy enemy : enemies) {
            if (enemy != null && enemy.isAlive()) {
                living.add(enemy);
            }
        }
        return living;
    }

    public int countLivingEnemies() {
        int count = 0;
        for (BaseEnemy enemy : enemies) {
            if (enemy != null && enemy.isAlive()) {
                ++count;
            }
        }
        return count;
    }

    public boolean hasLivingEnemies() {
        return countLivingEnemies() > 0;
    }

    public void addItem(Item item) {
        if (item != null) {
            item.setState(ItemState.IN_ROOM);
            items.add(item);
        }
    }

    public List<Item> getItems() {
        return items;
    }

    public Item getItem(int index) {
        if (index < 0 || index >= items.size()) {
            return null;
        }
        return items.get(index);
    }

    public boolean removeItemAt(int index) {
        if (index < 0 || index >= items.size()) {
            return false;
        }
        items.remove(index);
        return true;
    }

    public void addShopOffer(Item item, Gold price) {
        if (item != null) {
            shopOffers.add(new ShopOffer(item, price));
        }
    }

    public List<ShopOffer> getShopOffers() {
        return shopOffers;
    }

    public Item getShopOfferItem(int index) {
        if (index < 0 || index >= shopOffers.size()) {
            return null;
        }
        return shopOffers.get(index).item();
    }

    public boolean removeShopOfferAt(int index) {
        if (index < 0 || index >= shopOffers.size()) {
            return false;
        }
        shopOffers.remove(index);
        return true;
    }

    public void addNeighbor(int roomIndex) {
        if (!neighbors.contains(roomIndex)) {
            neighbors.add(roomIndex);
        }
    }

    public List<Integer> getNeighbors() {
        return neighbors;
    }

    public boolean isVisited() {
        return visited;
    }

    public void markVisited() {
        visited = true;
    }

    public boolean isCleared() {
        return cleared;
    }

    public void setCleared(boolean cleared) {
        this.cleared = cleared;
    }

    public boolean isLocked() {
        return locked;
    }

    public void setLocked(boolean locked) {
        this.locked = locked;
    }

    public Gold getGold() {
        return gold;
    }

    public void setGold(Gold gold) {
        this.gold = gold;
    }

    public boolean hasGold() {
        return gold.totalCopper() > 0;
    }

    public void clearGold() {
        this.gold = new Gold();
    }
}
