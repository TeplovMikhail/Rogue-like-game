#pragma once

#include "gold.hpp"

#include <string>
#include <variant>

struct GoldReward
{
    Gold amount{};
};

struct ItemReward
{
    std::string title{};
    int value{};
};

struct HealReward
{
    int health{};
};

using BattleReward = std::variant<GoldReward, ItemReward, HealReward>;

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

template <typename... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;
