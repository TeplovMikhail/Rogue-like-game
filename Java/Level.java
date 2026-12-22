import java.util.ArrayList;
import java.util.List;

public final class Level {
    private final String name;
    private final int number;
    private final List<Room> rooms;
    private int startRoom;
    private int bossRoom;
    private String bossName;

    public Level(String name, int number) {
        this.name = (name == null || name.isEmpty()) ? "Безымянный уровень" : name;
        this.number = number;
        this.rooms = new ArrayList<>();
        this.startRoom = 0;
        this.bossRoom = -1;
        this.bossName = "";
    }

    public String getName() {
        return name;
    }

    public int getNumber() {
        return number;
    }

    public int addRoom(Room room) {
        if (room == null) {
            throw new IllegalArgumentException("Нельзя добавить пустую комнату");
        }
        rooms.add(room);
        return rooms.size() - 1;
    }

    public void linkRooms(int first, int second) {
        if (!isValidRoom(first) || !isValidRoom(second) || first == second) {
            return;
        }
        rooms.get(first).addNeighbor(second);
        rooms.get(second).addNeighbor(first);
    }

    public int getRoomCount() {
        return rooms.size();
    }

    public boolean isValidRoom(int index) {
        return index >= 0 && index < rooms.size();
    }

    public Room getRoom(int index) {
        if (!isValidRoom(index)) {
            throw new IndexOutOfBoundsException("Неверный индекс комнаты");
        }
        return rooms.get(index);
    }

    public int getStartRoom() {
        return startRoom;
    }

    public void setStartRoom(int index) {
        startRoom = index;
    }

    public int getBossRoom() {
        return bossRoom;
    }

    public void setBossRoom(int index) {
        bossRoom = index;
    }

    public String getBossName() {
        return bossName;
    }

    public void setBossName(String name) {
        bossName = name;
    }
}
