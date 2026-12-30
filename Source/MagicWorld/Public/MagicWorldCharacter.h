#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MagicWorldAttributeComponent.h"
#include "MagicWorldInventoryComponent.h"
#include "MagicWorldCharacter.generated.h"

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

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
};
