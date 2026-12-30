#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicWorldCombatComponent.generated.h"

class UAnimMontage;
class UMagicWorldAttributeComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMagicWorldAttackStarted, bool, bHeavyAttack);

UCLASS(ClassGroup=(MagicWorld), meta=(BlueprintSpawnableComponent))
class MAGICWORLD_API UMagicWorldCombatComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMagicWorldCombatComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Damage")
    float LightAttackDamage = 20.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Damage")
    float HeavyAttackDamage = 45.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Stamina")
    float LightAttackStaminaCost = 12.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Stamina")
    float HeavyAttackStaminaCost = 28.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Hit Detection")
    float AttackRange = 175.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Hit Detection")
    float AttackRadius = 90.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Timing")
    float LightAttackCooldown = 0.45f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Timing")
    float HeavyAttackCooldown = 0.9f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> LightAttackMontage = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat|Animation")
    TObjectPtr<UAnimMontage> HeavyAttackMontage = nullptr;

    UPROPERTY(BlueprintAssignable, Category="Combat")
    FMagicWorldAttackStarted OnAttackStarted;

    UFUNCTION(BlueprintCallable, Category="Combat")
    bool PerformLightAttack();

    UFUNCTION(BlueprintCallable, Category="Combat")
    bool PerformHeavyAttack();

    UFUNCTION(BlueprintPure, Category="Combat")
    bool IsAttackReady() const { return !bAttackOnCooldown; }

private:
    bool bAttackOnCooldown = false;
    FTimerHandle AttackCooldownTimer;

    bool PerformAttack(bool bHeavyAttack);
    void FinishAttackCooldown();
    void ApplyAttackHit(float Damage);
};
