import java.util.Objects;
import java.util.function.Function;

public class RewardPolicy {
    private Function<Integer, Gold> policy;

    public RewardPolicy(Function<Integer, Gold> policy) {
        setPolicy(policy);
    }

    public void setPolicy(Function<Integer, Gold> policy) {
        this.policy = Objects.requireNonNull(policy, "policy");
    }

    public Gold calculate(int defeatedCount) {
        return policy.apply(defeatedCount);
    }
}
