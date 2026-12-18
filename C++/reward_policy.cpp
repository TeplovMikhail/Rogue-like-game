#include "reward_policy.hpp"

#include <stdexcept>
#include <utility>

RewardPolicy::RewardPolicy(std::function<Gold(int)> policy)
    : m_policy{ std::move(policy) }
{
    if (!m_policy)
    {
        throw std::invalid_argument{ "RewardPolicy: политика не задана" };
    }
}

void RewardPolicy::SetPolicy(std::function<Gold(int)> policy)
{
    if (!policy)
    {
        throw std::invalid_argument{ "RewardPolicy: политика не задана" };
    }
    m_policy = std::move(policy);
}

Gold RewardPolicy::Calculate(int defeatedCount) const
{
    return m_policy(defeatedCount);
}
