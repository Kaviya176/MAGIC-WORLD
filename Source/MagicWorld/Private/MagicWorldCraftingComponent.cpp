#include "MagicWorldCraftingComponent.h"

#include "MagicWorldInventoryComponent.h"

UMagicWorldCraftingComponent::UMagicWorldCraftingComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

UMagicWorldInventoryComponent* UMagicWorldCraftingComponent::GetInventory() const
{
    return GetOwner() ? GetOwner()->FindComponentByClass<UMagicWorldInventoryComponent>() : nullptr;
}

bool UMagicWorldCraftingComponent::CraftItem(
    FName OutputItemId,
    int32 OutputQuantity,
    const TArray<FName>& IngredientIds,
    const TArray<int32>& IngredientQuantities)
{
    UMagicWorldInventoryComponent* Inventory = GetInventory();
    if (!Inventory || OutputItemId.IsNone() || OutputQuantity <= 0 ||
        IngredientIds.Num() == 0 || IngredientIds.Num() != IngredientQuantities.Num())
    {
        return false;
    }

    TMap<FName, int32> RequiredItems;
    for (int32 Index = 0; Index < IngredientIds.Num(); ++Index)
    {
        if (IngredientIds[Index].IsNone() || IngredientQuantities[Index] <= 0)
        {
            return false;
        }
        RequiredItems.FindOrAdd(IngredientIds[Index]) += IngredientQuantities[Index];
    }

    for (const TPair<FName, int32>& Requirement : RequiredItems)
    {
        if (Inventory->GetItemCount(Requirement.Key) < Requirement.Value)
        {
            return false;
        }
    }

    for (const TPair<FName, int32>& Requirement : RequiredItems)
    {
        if (!Inventory->RemoveItem(Requirement.Key, Requirement.Value))
        {
            return false;
        }
    }

    return Inventory->AddItem(OutputItemId, OutputQuantity);
}
