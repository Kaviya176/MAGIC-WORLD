#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MagicWorldAttributeComponent.h"
#include "MagicWorldInventoryComponent.h"
#include "MagicWorldCombatComponent.h"
#include "MagicWorldSurvivalComponent.h"
#include "MagicWorldCraftingComponent.h"
#include "MagicWorldEquipmentComponent.h"
#include "MagicWorldCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class MAGICWORLD_API AMagicWorldCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMagicWorldCharacter();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Components")
    TObjectPtr<UMagicWorldAttributeComponent> Attributes;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Components")
    TObjectPtr<UMagicWorldInventoryComponent> Inventory;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Components")
    TObjectPtr<UMagicWorldCombatComponent> Combat;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Components")
    TObjectPtr<UMagicWorldSurvivalComponent> Survival;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Components")
    TObjectPtr<UMagicWorldCraftingComponent> Crafting;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Components")
    TObjectPtr<UMagicWorldEquipmentComponent> Equipment;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="MAGIC WORLD|Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="MAGIC WORLD|Movement")
    float WalkSpeed = 300.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="MAGIC WORLD|Movement")
    float SprintSpeed = 600.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="MAGIC WORLD|Movement|Dodge")
    float DodgeStrength = 850.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="MAGIC WORLD|Movement|Dodge")
    float DodgeStaminaCost = 20.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="MAGIC WORLD|Movement|Dodge")
    float DodgeCooldown = 0.8f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="MAGIC WORLD|Movement|Stamina", meta=(ClampMin="0.0"))
    float SprintStaminaDrainPerSecond = 14.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="MAGIC WORLD|Movement|Stamina", meta=(ClampMin="0.0"))
    float StaminaRegenerationPerSecond = 18.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="MAGIC WORLD|Movement|Stamina", meta=(ClampMin="0.01"))
    float StaminaUpdateInterval = 0.25f;

protected:
    virtual void BeginPlay() override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void StartLightAttack();
    void StartHeavyAttack();
    void StartBlock();
    void StopBlock();
    void Dodge();

    bool bDodgeOnCooldown = false;
    bool bIsSprinting = false;
    float StaminaUpdateAccumulator = 0.0f;
    FTimerHandle DodgeCooldownTimer;
    void FinishDodgeCooldown();

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
};
