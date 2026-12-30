#include "MagicWorldCharacter.h"

AMagicWorldCharacter::AMagicWorldCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    Attributes = CreateDefaultSubobject<UMagicWorldAttributeComponent>(TEXT("Attributes"));
    Inventory = CreateDefaultSubobject<UMagicWorldInventoryComponent>(TEXT("Inventory"));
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
