#include "game_exceptions.hpp"

CombatRuleError::CombatRuleError(const std::string& message)
    : std::logic_error{ message }
{}

InvalidCombatActionError::InvalidCombatActionError(std::string_view detail)
    : CombatRuleError{ "Нарушение боевого правила: " + std::string(detail) }
{}

TargetDefeatedError::TargetDefeatedError(std::string_view targetName)
    : std::runtime_error{ "Цель уже повержена: " + std::string(targetName) }
{}
