#include "MagicWorldAttributeComponent.h"

UMagicWorldAttributeComponent::UMagicWorldAttributeComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UMagicWorldAttributeComponent::ApplyDamage(float Amount)
{
    if (Amount <= 0.f || Health <= 0.f) return;
    Health = FMath::Clamp(Health - Amount, 0.f, MaxHealth);
    OnAttributesChanged.Broadcast();
}

bool UMagicWorldAttributeComponent::SpendMana(float Amount)
{
    if (Amount < 0.f || Mana < Amount) return false;
    Mana = FMath::Clamp(Mana - Amount, 0.f, MaxMana);
    OnAttributesChanged.Broadcast();
    return true;
}

bool UMagicWorldAttributeComponent::SpendStamina(float Amount)
{
    if (Amount < 0.f || Stamina < Amount) return false;
    Stamina = FMath::Clamp(Stamina - Amount, 0.f, MaxStamina);
    OnAttributesChanged.Broadcast();
    return true;
}

void UMagicWorldAttributeComponent::RestoreMana(float Amount)
{
    if (Amount <= 0.f) return;
    Mana = FMath::Clamp(Mana + Amount, 0.f, MaxMana);
    OnAttributesChanged.Broadcast();
}

void UMagicWorldAttributeComponent::RestoreStamina(float Amount)
{
    if (Amount <= 0.f) return;
    Stamina = FMath::Clamp(Stamina + Amount, 0.f, MaxStamina);
    OnAttributesChanged.Broadcast();
}
