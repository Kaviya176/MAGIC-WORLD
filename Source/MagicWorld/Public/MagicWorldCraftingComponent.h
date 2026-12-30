#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicWorldCraftingComponent.generated.h"

class UMagicWorldInventoryComponent;

UCLASS(ClassGroup=(MagicWorld), meta=(BlueprintSpawnableComponent))
class MAGICWORLD_API UMagicWorldCraftingComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMagicWorldCraftingComponent();

    UFUNCTION(BlueprintCallable, Category="Crafting")
    bool CraftItem(FName OutputItemId, int32 OutputQuantity,
        const TArray<FName>& IngredientIds, const TArray<int32>& IngredientQuantities);

private:
    UMagicWorldInventoryComponent* GetInventory() const;
};
