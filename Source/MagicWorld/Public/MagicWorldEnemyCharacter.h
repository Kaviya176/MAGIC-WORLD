#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MagicWorldEnemyCharacter.generated.h"

class UMagicWorldAttributeComponent;

UCLASS(Blueprintable)
class MAGICWORLD_API AMagicWorldEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMagicWorldEnemyCharacter();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy|Components")
    TObjectPtr<UMagicWorldAttributeComponent> Attributes;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy|AI")
    float DetectionRange = 1400.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy|Combat")
    float AttackRange = 170.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy|Combat")
    float AttackDamage = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy|Combat")
    float AttackInterval = 1.4f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enemy|Movement")
    float ChaseSpeed = 260.0f;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    FTimerHandle ThinkTimer;
    FTimerHandle AttackTimer;
    bool bCanAttack = true;

    void UpdateEnemyAI();
    void TryAttack(AActor* Target);
    void ResetAttack();
};
