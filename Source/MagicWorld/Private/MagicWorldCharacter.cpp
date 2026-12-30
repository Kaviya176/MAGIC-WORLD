#include "MagicWorldCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"
#include "TimerManager.h"

AMagicWorldCharacter::AMagicWorldCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    Attributes = CreateDefaultSubobject<UMagicWorldAttributeComponent>(TEXT("Attributes"));
    Inventory = CreateDefaultSubobject<UMagicWorldInventoryComponent>(TEXT("Inventory"));
    Combat = CreateDefaultSubobject<UMagicWorldCombatComponent>(TEXT("Combat"));
    Survival = CreateDefaultSubobject<UMagicWorldSurvivalComponent>(TEXT("Survival"));
    Crafting = CreateDefaultSubobject<UMagicWorldCraftingComponent>(TEXT("Crafting"));
    Equipment = CreateDefaultSubobject<UMagicWorldEquipmentComponent>(TEXT("Equipment"));

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 10.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 55.0f, 65.0f);

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 520.0f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;
}

void AMagicWorldCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}
void AMagicWorldCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (!Attributes || DeltaTime <= 0.0f) return;

    StaminaUpdateAccumulator += DeltaTime;
    if (StaminaUpdateAccumulator < FMath::Max(0.01f, StaminaUpdateInterval)) return;

    const float Elapsed = StaminaUpdateAccumulator;
    StaminaUpdateAccumulator = 0.0f;

    if (bIsSprinting)
    {
        if (!Attributes->SpendStamina(SprintStaminaDrainPerSecond * Elapsed) ||
            Attributes->Stamina <= KINDA_SMALL_NUMBER)
        {
            StopSprint();
        }
    }
    else if (!Attributes->bBlocking && Attributes->Stamina < Attributes->MaxStamina)
    {
        Attributes->RestoreStamina(StaminaRegenerationPerSecond * Elapsed);
    }
}

void AMagicWorldCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}
void AMagicWorldCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}
void AMagicWorldCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AMagicWorldCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void AMagicWorldCharacter::StartSprint()
{
    if (!Attributes || Attributes->bBlocking || Attributes->Stamina <= KINDA_SMALL_NUMBER) return;
    bIsSprinting = true;
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}
void AMagicWorldCharacter::StopSprint()
{
    bIsSprinting = false;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}
void AMagicWorldCharacter::StartLightAttack() { if (Combat) Combat->PerformLightAttack(); }
void AMagicWorldCharacter::StartHeavyAttack() { if (Combat) Combat->PerformHeavyAttack(); }
void AMagicWorldCharacter::StartBlock()
{
    if (bIsSprinting) StopSprint();
    if (Attributes) Attributes->SetBlocking(true);
}
void AMagicWorldCharacter::StopBlock() { if (Attributes) Attributes->SetBlocking(false); }

void AMagicWorldCharacter::Dodge()
{
    if (!Attributes || bDodgeOnCooldown || !Attributes->SpendStamina(DodgeStaminaCost)) return;
    if (bIsSprinting) StopSprint();
    FVector DodgeDirection = GetLastMovementInputVector().GetSafeNormal2D();
    if (DodgeDirection.IsNearlyZero()) DodgeDirection = GetActorForwardVector().GetSafeNormal2D();
    LaunchCharacter(DodgeDirection * DodgeStrength + FVector(0.0f, 0.0f, 80.0f), true, false);
    bDodgeOnCooldown = true;
    GetWorldTimerManager().SetTimer(
        DodgeCooldownTimer, this, &AMagicWorldCharacter::FinishDodgeCooldown,
        FMath::Max(0.1f, DodgeCooldown), false);
}
void AMagicWorldCharacter::FinishDodgeCooldown() { bDodgeOnCooldown = false; }

void AMagicWorldCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AMagicWorldCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AMagicWorldCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AMagicWorldCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AMagicWorldCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AMagicWorldCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AMagicWorldCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("LightAttack"), IE_Pressed, this, &AMagicWorldCharacter::StartLightAttack);
    PlayerInputComponent->BindAction(TEXT("HeavyAttack"), IE_Pressed, this, &AMagicWorldCharacter::StartHeavyAttack);
    PlayerInputComponent->BindAction(TEXT("Block"), IE_Pressed, this, &AMagicWorldCharacter::StartBlock);
    PlayerInputComponent->BindAction(TEXT("Block"), IE_Released, this, &AMagicWorldCharacter::StopBlock);
    PlayerInputComponent->BindAction(TEXT("Dodge"), IE_Pressed, this, &AMagicWorldCharacter::Dodge);
}
