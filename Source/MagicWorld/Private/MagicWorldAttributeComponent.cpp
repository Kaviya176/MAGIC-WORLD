#include "MagicWorldAttributeComponent.h"
#include "MagicWorldEquipmentComponent.h"

UMagicWorldAttributeComponent::UMagicWorldAttributeComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UMagicWorldAttributeComponent::ApplyDamage(float Amount)
{
    if (Amount <= 0.f || Health <= 0.f) return;
    const UMagicWorldEquipmentComponent* Equipment =
        GetOwner() ? GetOwner()->FindComponentByClass<UMagicWorldEquipmentComponent>() : nullptr;
    const float DefenseBonus = Equipment ? Equipment->GetTotalDefenseBonus() : 0.0f;
    const float AfterArmor = FMath::Max(Amount - FMath::Min(DefenseBonus, Amount * 0.8f), 0.0f);
    const float AppliedDamage = bBlocking ? AfterArmor * FMath::Clamp(BlockDamageMultiplier, 0.f, 1.f) : AfterArmor;
    Health = FMath::Clamp(Health - AppliedDamage, 0.f, MaxHealth);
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

void UMagicWorldAttributeComponent::SetBlocking(bool bNewBlocking)
{
    if (bBlocking == bNewBlocking) return;
    bBlocking = bNewBlocking;
    OnAttributesChanged.Broadcast();
}
