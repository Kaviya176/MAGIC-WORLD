#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicWorldSurvivalComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMagicWorldSurvivalChanged);

UCLASS(ClassGroup=(MagicWorld), meta=(BlueprintSpawnableComponent))
class MAGICWORLD_API UMagicWorldSurvivalComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMagicWorldSurvivalComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Survival")
    float MaxHunger = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Survival")
    float MaxThirst = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Survival")
    float Hunger = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Survival")
    float Thirst = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Survival|Rates")
    float HungerDrainPerMinute = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Survival|Rates")
    float ThirstDrainPerMinute = 2.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Survival|Rates")
    float DeprivationDamagePerSecond = 2.0f;

    UPROPERTY(BlueprintAssignable, Category="Survival")
    FMagicWorldSurvivalChanged OnSurvivalChanged;

    UFUNCTION(BlueprintCallable, Category="Survival")
    void ConsumeFood(float Amount);

    UFUNCTION(BlueprintCallable, Category="Survival")
    void DrinkWater(float Amount);

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    FTimerHandle SurvivalTimer;
    void UpdateSurvival();
};
