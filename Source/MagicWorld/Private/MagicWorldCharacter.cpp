#include "MagicWorldCharacter.h"

AMagicWorldCharacter::AMagicWorldCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AMagicWorldCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AMagicWorldCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AMagicWorldCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}
