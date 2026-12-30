#include "MagicWorldCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"

AMagicWorldCharacter::AMagicWorldCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    Attributes = CreateDefaultSubobject<UMagicWorldAttributeComponent>(TEXT("Attributes"));
    Inventory = CreateDefaultSubobject<UMagicWorldInventoryComponent>(TEXT("Inventory"));
    Combat = CreateDefaultSubobject<UMagicWorldCombatComponent>(TEXT("Combat"));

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

void AMagicWorldCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AMagicWorldCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AMagicWorldCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AMagicWorldCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AMagicWorldCharacter::StartLightAttack()
{
    if (Combat)
    {
        Combat->PerformLightAttack();
    }
}

void AMagicWorldCharacter::StartHeavyAttack()
{
    if (Combat)
    {
        Combat->PerformHeavyAttack();
    }
}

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
}
