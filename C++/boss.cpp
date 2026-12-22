#include "boss.hpp"
#include "attack_strategies.hpp"

#include <utility>

Boss::Boss(
    std::string_view name,
    int health,
    int damage,
    std::string_view title,
    int rageMultiplier,
    std::shared_ptr<Loot> loot,
    std::unique_ptr<IAttackStrategy> strategy)
    : BaseEnemy{ name, health, damage, std::move(loot), std::move(strategy) }
    , m_title{ title.empty() ? "Владыка" : title }
    , m_rageMultiplier{ rageMultiplier > 0 ? rageMultiplier : 1 }
{}

Boss::Boss()
    : BaseEnemy{}
    , m_title{ "Безымянный босс" }
    , m_rageMultiplier{ 2 }
{}

Boss::Boss(const Boss& other)
    : BaseEnemy{ other }
    , m_title{ other.m_title }
    , m_rageMultiplier{ other.m_rageMultiplier }
    , m_enraged{ other.m_enraged }
{}

Boss::Boss(Boss&& other) noexcept
    : BaseEnemy{ std::move(other) }
    , m_title{ std::move(other.m_title) }
    , m_rageMultiplier{ other.m_rageMultiplier }
    , m_enraged{ other.m_enraged }
{}

Boss& Boss::operator=(const Boss& other)
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(other);
    m_title          = other.m_title;
    m_rageMultiplier = other.m_rageMultiplier;
    m_enraged        = other.m_enraged;
    return *this;
}

Boss& Boss::operator=(Boss&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    BaseEnemy::operator=(std::move(other));
    m_title          = std::move(other.m_title);
    m_rageMultiplier = other.m_rageMultiplier;
    m_enraged        = other.m_enraged;
    return *this;
}

Boss::~Boss() noexcept = default;

int Boss::CalculateAttackDamage() const
{
    return ComputeStrategyDamage(GetDamage() * (m_rageMultiplier - 1));
}

std::unique_ptr<BaseEnemy> Boss::Clone() const
{
    return std::make_unique<Boss>(*this);
}

std::string Boss::Describe() const
{
    return "=== БОСС === " + m_title + " | " + FormatHeader()
           + " | Ярость x" + std::to_string(m_rageMultiplier)
           + " | Стратегия: " + GetStrategyName()
           + " (удар: " + std::to_string(CalculateAttackDamage()) + ")";
}

bool Boss::TryEnrage()
{
    if (m_enraged || !IsAlive())
    {
        return false;
    }
    if (GetHealth() * 2 > GetMaxHealth())
    {
        return false;
    }
    m_enraged = true;
    SetAttackStrategy(std::make_unique<BerserkAttackStrategy>(2));
    return true;
}
