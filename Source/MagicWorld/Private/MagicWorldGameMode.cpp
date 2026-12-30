#include "MagicWorldGameMode.h"
#include "MagicWorldCharacter.h"
#include "MagicWorldForestGenerator.h"
#include "Engine/World.h"

AMagicWorldGameMode::AMagicWorldGameMode()
{
    DefaultPawnClass = AMagicWorldCharacter::StaticClass();
}

void AMagicWorldGameMode::StartPlay()
{
    Super::StartPlay();

    if (GetWorld())
    {
        GetWorld()->SpawnActor<AMagicWorldForestGenerator>(
            AMagicWorldForestGenerator::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator
        );
    }
}
