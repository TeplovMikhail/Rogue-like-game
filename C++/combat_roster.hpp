#pragma once

#include "i_damageable.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

template <typename T>
requires std::derived_from<T, IDamageable>
class CombatRoster
{
private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_members{};

public:
    explicit CombatRoster(std::string_view name)
        : m_name{ name }
    {}

    void Add(std::unique_ptr<T> member)
    {
        if (member)
        {
            m_members.push_back(std::move(member));
        }
    }

    [[nodiscard]] std::string_view GetName() const noexcept
    {
        return m_name;
    }

    [[nodiscard]] std::size_t Size() const noexcept
    {
        return m_members.size();
    }

    [[nodiscard]] T& operator[](std::size_t index)
    {
        return *m_members.at(index);
    }

    [[nodiscard]] const T& operator[](std::size_t index) const
    {
        return *m_members.at(index);
    }

    [[nodiscard]] std::size_t CountAlive() const noexcept
    {
        return static_cast<std::size_t>(std::ranges::count_if(
            m_members, [this](const auto& member) { return member && member->CanReceiveDamage(); }));
    }

    void RemoveDefeated()
    {
        std::erase_if(m_members, [](const auto& member) {
            return !member || !member->CanReceiveDamage();
        });
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_members, {});
    }

    template <typename U>
    requires std::derived_from<U, T>
    void AbsorbAll(CombatRoster<U>& other)
    {
        auto released = other.ReleaseAll();
        m_members.reserve(m_members.size() + released.size());
        std::ranges::move(released, std::back_inserter(m_members));
    }
};
