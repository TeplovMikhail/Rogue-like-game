#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

class CombatRuleError : public std::logic_error
{
public:
    explicit CombatRuleError(const std::string& message);
};

class InvalidCombatActionError : public CombatRuleError
{
public:
    explicit InvalidCombatActionError(std::string_view detail);
};

class TargetDefeatedError : public std::runtime_error
{
public:
    explicit TargetDefeatedError(std::string_view targetName);
};
