#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicWorldAttributeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMagicWorldAttributeChanged);

UCLASS(ClassGroup=(MagicWorld), meta=(BlueprintSpawnableComponent))
class MAGICWORLD_API UMagicWorldAttributeComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMagicWorldAttributeComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes")
    float MaxHealth = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes")
    float MaxMana = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes")
    float MaxStamina = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Attributes")
    float Health = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Attributes")
    float Mana = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Attributes")
    float Stamina = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Attributes|Defense")
    bool bBlocking = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes|Defense", meta=(ClampMin="0.0", ClampMax="1.0"))
    float BlockDamageMultiplier = 0.25f;

    UPROPERTY(BlueprintAssignable, Category="Attributes")
    FMagicWorldAttributeChanged OnAttributesChanged;

    UFUNCTION(BlueprintCallable, Category="Attributes")
    void ApplyDamage(float Amount);

    UFUNCTION(BlueprintCallable, Category="Attributes")
    bool SpendMana(float Amount);

    UFUNCTION(BlueprintCallable, Category="Attributes")
    bool SpendStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category="Attributes")
    void RestoreMana(float Amount);

    UFUNCTION(BlueprintCallable, Category="Attributes")
    void RestoreStamina(float Amount);

    UFUNCTION(BlueprintCallable, Category="Attributes|Defense")
    void SetBlocking(bool bNewBlocking);

    UFUNCTION(BlueprintPure, Category="Attributes")
    bool IsAlive() const { return Health > 0.f; }
};
