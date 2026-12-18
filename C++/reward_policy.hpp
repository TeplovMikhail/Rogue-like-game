#pragma once

#include "gold.hpp"

#include <functional>

class RewardPolicy
{
private:
    std::function<Gold(int)> m_policy;

public:
    explicit RewardPolicy(std::function<Gold(int)> policy);
    void SetPolicy(std::function<Gold(int)> policy);
    [[nodiscard]] Gold Calculate(int defeatedCount) const;
};
