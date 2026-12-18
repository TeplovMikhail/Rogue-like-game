#pragma once

class IDamageable
{
public:
    virtual ~IDamageable() noexcept = default;

    virtual void ReceiveDamage(int amount) = 0;
    [[nodiscard]] virtual bool CanReceiveDamage() const noexcept = 0;
};