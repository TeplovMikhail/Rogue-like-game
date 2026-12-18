public sealed interface Reward permits Reward.GoldReward, Reward.ItemReward, Reward.HealReward {
    record GoldReward(Gold amount) implements Reward {
        public GoldReward {
            if (amount == null) {
                throw new IllegalArgumentException("amount");
            }
        }
    }

    record ItemReward(String title, int value) implements Reward {
        public ItemReward {
            if (title == null || title.isBlank()) {
                title = "Хлам";
            }
            if (value < 0) {
                value = 0;
            }
        }
    }

    record HealReward(int health) implements Reward {
        public HealReward {
            if (health < 0) {
                health = 0;
            }
        }
    }
}
