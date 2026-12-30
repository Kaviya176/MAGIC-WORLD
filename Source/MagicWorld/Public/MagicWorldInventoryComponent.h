#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MagicWorldInventoryComponent.generated.h"

USTRUCT(BlueprintType)
struct FMagicWorldItemStack
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName ItemId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Quantity = 0;
};

UCLASS(ClassGroup=(MagicWorld), meta=(BlueprintSpawnableComponent))
class MAGICWORLD_API UMagicWorldInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Inventory")
    TArray<FMagicWorldItemStack> Items;

    UFUNCTION(BlueprintCallable, Category="Inventory")
    bool AddItem(FName ItemId, int32 Quantity = 1);

    UFUNCTION(BlueprintCallable, Category="Inventory")
    bool RemoveItem(FName ItemId, int32 Quantity = 1);

    UFUNCTION(BlueprintPure, Category="Inventory")
    int32 GetItemCount(FName ItemId) const;
};
