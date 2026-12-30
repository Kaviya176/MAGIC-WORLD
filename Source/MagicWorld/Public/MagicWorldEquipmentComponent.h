#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicWorldEquipmentComponent.generated.h"

UENUM(BlueprintType)
enum class EMagicWorldEquipmentSlot : uint8
{
    Weapon,
    OffHand,
    Helmet,
    Chest,
    Gloves,
    Legs,
    Boots,
    Accessory
};

USTRUCT(BlueprintType)
struct FMagicWorldEquippedItem
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    EMagicWorldEquipmentSlot Slot = EMagicWorldEquipmentSlot::Weapon;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    FName ItemId = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    float HealthBonus = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    float ManaBonus = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    float StaminaBonus = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    float AttackBonus = 0.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    float DefenseBonus = 0.0f;
};

UCLASS(ClassGroup=(MagicWorld), meta=(BlueprintSpawnableComponent))
class MAGICWORLD_API UMagicWorldEquipmentComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Equipment")
    TArray<FMagicWorldEquippedItem> EquippedItems;

    UFUNCTION(BlueprintCallable, Category="Equipment")
    bool EquipItem(FName ItemId, EMagicWorldEquipmentSlot Slot,
        float HealthBonus = 0.0f, float ManaBonus = 0.0f,
        float StaminaBonus = 0.0f, float AttackBonus = 0.0f,
        float DefenseBonus = 0.0f);

    UFUNCTION(BlueprintCallable, Category="Equipment")
    bool UnequipItem(EMagicWorldEquipmentSlot Slot);

    UFUNCTION(BlueprintPure, Category="Equipment")
    bool GetEquippedItem(EMagicWorldEquipmentSlot Slot, FMagicWorldEquippedItem& OutItem) const;

    UFUNCTION(BlueprintPure, Category="Equipment")
    float GetTotalHealthBonus() const;

    UFUNCTION(BlueprintPure, Category="Equipment")
    float GetTotalManaBonus() const;

    UFUNCTION(BlueprintPure, Category="Equipment")
    float GetTotalStaminaBonus() const;

    UFUNCTION(BlueprintPure, Category="Equipment")
    float GetTotalAttackBonus() const;

    UFUNCTION(BlueprintPure, Category="Equipment")
    float GetTotalDefenseBonus() const;

private:
    int32 FindSlotIndex(EMagicWorldEquipmentSlot Slot) const;
};
