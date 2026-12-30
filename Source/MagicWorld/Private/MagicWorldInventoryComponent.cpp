#include "MagicWorldInventoryComponent.h"

bool UMagicWorldInventoryComponent::AddItem(FName ItemId, int32 Quantity)
{
    if (ItemId.IsNone() || Quantity <= 0) return false;

    for (FMagicWorldItemStack& Stack : Items)
    {
        if (Stack.ItemId == ItemId)
        {
            Stack.Quantity += Quantity;
            return true;
        }
    }

    FMagicWorldItemStack NewStack;
    NewStack.ItemId = ItemId;
    NewStack.Quantity = Quantity;
    Items.Add(NewStack);
    return true;
}

bool UMagicWorldInventoryComponent::RemoveItem(FName ItemId, int32 Quantity)
{
    if (Quantity <= 0) return false;

    for (int32 Index = 0; Index < Items.Num(); ++Index)
    {
        if (Items[Index].ItemId == ItemId && Items[Index].Quantity >= Quantity)
        {
            Items[Index].Quantity -= Quantity;
            if (Items[Index].Quantity == 0) Items.RemoveAt(Index);
            return true;
        }
    }
    return false;
}

int32 UMagicWorldInventoryComponent::GetItemCount(FName ItemId) const
{
    for (const FMagicWorldItemStack& Stack : Items)
    {
        if (Stack.ItemId == ItemId) return Stack.Quantity;
    }
    return 0;
}
