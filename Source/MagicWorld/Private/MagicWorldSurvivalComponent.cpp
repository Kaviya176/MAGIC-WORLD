#include "MagicWorldSurvivalComponent.h"

#include "MagicWorldAttributeComponent.h"
#include "TimerManager.h"

UMagicWorldSurvivalComponent::UMagicWorldSurvivalComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UMagicWorldSurvivalComponent::BeginPlay()
{
    Super::BeginPlay();
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().SetTimer(
            SurvivalTimer, this, &UMagicWorldSurvivalComponent::UpdateSurvival, 1.0f, true);
    }
}

void UMagicWorldSurvivalComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(SurvivalTimer);
    }
    Super::EndPlay(EndPlayReason);
}

void UMagicWorldSurvivalComponent::UpdateSurvival()
{
    Hunger = FMath::Clamp(Hunger - HungerDrainPerMinute / 60.0f, 0.0f, MaxHunger);
    Thirst = FMath::Clamp(Thirst - ThirstDrainPerMinute / 60.0f, 0.0f, MaxThirst);

    if (Hunger <= 0.0f || Thirst <= 0.0f)
    {
        if (UMagicWorldAttributeComponent* Attributes =
            GetOwner() ? GetOwner()->FindComponentByClass<UMagicWorldAttributeComponent>() : nullptr)
        {
            Attributes->ApplyDamage(DeprivationDamagePerSecond);
        }
    }

    OnSurvivalChanged.Broadcast();
}

void UMagicWorldSurvivalComponent::ConsumeFood(float Amount)
{
    if (Amount <= 0.0f) return;
    Hunger = FMath::Clamp(Hunger + Amount, 0.0f, MaxHunger);
    OnSurvivalChanged.Broadcast();
}

void UMagicWorldSurvivalComponent::DrinkWater(float Amount)
{
    if (Amount <= 0.0f) return;
    Thirst = FMath::Clamp(Thirst + Amount, 0.0f, MaxThirst);
    OnSurvivalChanged.Broadcast();
}
