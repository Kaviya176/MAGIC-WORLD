#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MagicWorldCharacter.generated.h"

UCLASS()
class MAGICWORLD_API AMagicWorldCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMagicWorldCharacter();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
};
