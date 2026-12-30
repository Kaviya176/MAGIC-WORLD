#include "MagicWorldEquipmentComponent.h"
#include "MagicWorldInventoryComponent.h"

int32 UMagicWorldEquipmentComponent::FindSlotIndex(EMagicWorldEquipmentSlot Slot) const
{
    return EquippedItems.IndexOfByPredicate(
        [Slot](const FMagicWorldEquippedItem& Item) { return Item.Slot == Slot; });
}

bool UMagicWorldEquipmentComponent::EquipItem(
    FName ItemId, EMagicWorldEquipmentSlot Slot,
    float HealthBonus, float ManaBonus, float StaminaBonus,
    float AttackBonus, float DefenseBonus)
{
    if (ItemId.IsNone()) return false;

    UMagicWorldInventoryComponent* Inventory =
        GetOwner() ? GetOwner()->FindComponentByClass<UMagicWorldInventoryComponent>() : nullptr;
    if (!Inventory || Inventory->GetItemCount(ItemId) < 1) return false;

    const int32 ExistingIndex = FindSlotIndex(Slot);
    if (ExistingIndex != INDEX_NONE)
    {
        const FName PreviousItemId = EquippedItems[ExistingIndex].ItemId;
        if (!Inventory->AddItem(PreviousItemId, 1)) return false;
        if (!Inventory->RemoveItem(ItemId, 1))
        {
            Inventory->RemoveItem(PreviousItemId, 1);
            return false;
        }
        EquippedItems.RemoveAt(ExistingIndex);
    }
    else if (!Inventory->RemoveItem(ItemId, 1))
    {
        return false;
    }

    FMagicWorldEquippedItem NewItem;
    NewItem.Slot = Slot;
    NewItem.ItemId = ItemId;
    NewItem.HealthBonus = FMath::Max(0.0f, HealthBonus);
    NewItem.ManaBonus = FMath::Max(0.0f, ManaBonus);
    NewItem.StaminaBonus = FMath::Max(0.0f, StaminaBonus);
    NewItem.AttackBonus = FMath::Max(0.0f, AttackBonus);
    NewItem.DefenseBonus = FMath::Max(0.0f, DefenseBonus);
    EquippedItems.Add(NewItem);
    return true;
}

bool UMagicWorldEquipmentComponent::UnequipItem(EMagicWorldEquipmentSlot Slot)
{
    const int32 Index = FindSlotIndex(Slot);
    if (Index == INDEX_NONE) return false;

    UMagicWorldInventoryComponent* Inventory =
        GetOwner() ? GetOwner()->FindComponentByClass<UMagicWorldInventoryComponent>() : nullptr;
    if (!Inventory) return false;

    if (!Inventory->AddItem(EquippedItems[Index].ItemId, 1)) return false;
    EquippedItems.RemoveAt(Index);
    return true;
}

bool UMagicWorldEquipmentComponent::GetEquippedItem(
    EMagicWorldEquipmentSlot Slot, FMagicWorldEquippedItem& OutItem) const
{
    const int32 Index = FindSlotIndex(Slot);
    if (Index == INDEX_NONE) return false;
    OutItem = EquippedItems[Index];
    return true;
}

float UMagicWorldEquipmentComponent::GetTotalHealthBonus() const
{
    float Total = 0.0f;
    for (const FMagicWorldEquippedItem& Item : EquippedItems) Total += Item.HealthBonus;
    return Total;
}

float UMagicWorldEquipmentComponent::GetTotalManaBonus() const
{
    float Total = 0.0f;
    for (const FMagicWorldEquippedItem& Item : EquippedItems) Total += Item.ManaBonus;
    return Total;
}

float UMagicWorldEquipmentComponent::GetTotalStaminaBonus() const
{
    float Total = 0.0f;
    for (const FMagicWorldEquippedItem& Item : EquippedItems) Total += Item.StaminaBonus;
    return Total;
}

float UMagicWorldEquipmentComponent::GetTotalAttackBonus() const
{
    float Total = 0.0f;
    for (const FMagicWorldEquippedItem& Item : EquippedItems) Total += Item.AttackBonus;
    return Total;
}

float UMagicWorldEquipmentComponent::GetTotalDefenseBonus() const
{
    float Total = 0.0f;
    for (const FMagicWorldEquippedItem& Item : EquippedItems) Total += Item.DefenseBonus;
    return Total;
}
