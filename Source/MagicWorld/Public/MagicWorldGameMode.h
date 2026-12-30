#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MagicWorldGameMode.generated.h"

UCLASS()
class MAGICWORLD_API AMagicWorldGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AMagicWorldGameMode();

    virtual void StartPlay() override;
};
