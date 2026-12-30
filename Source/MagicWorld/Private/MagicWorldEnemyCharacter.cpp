#include "MagicWorldEnemyCharacter.h"

#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Navigation/PathFollowingComponent.h"
#include "MagicWorldAttributeComponent.h"
#include "TimerManager.h"

AMagicWorldEnemyCharacter::AMagicWorldEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    Attributes = CreateDefaultSubobject<UMagicWorldAttributeComponent>(TEXT("Attributes"));
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

void AMagicWorldEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
    GetWorldTimerManager().SetTimer(
        ThinkTimer, this, &AMagicWorldEnemyCharacter::UpdateEnemyAI, 0.35f, true, 0.5f);
}

void AMagicWorldEnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(ThinkTimer);
    Super::EndPlay(EndPlayReason);
}

void AMagicWorldEnemyCharacter::UpdateEnemyAI()
{
    if (!Attributes || !Attributes->IsAlive())
    {
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            AI->StopMovement();
        }
        return;
    }

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player)
    {
        return;
    }

    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    if (Distance > DetectionRange)
    {
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            AI->StopMovement();
        }
        return;
    }

    if (Distance <= AttackRange)
    {
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            AI->StopMovement();
        }
        TryAttack(Player);
        return;
    }

    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        if (AI->GetMoveStatus() != EPathFollowingStatus::Moving)
        {
            AI->MoveToActor(Player, AttackRange * 0.8f);
        }
    }
}

void AMagicWorldEnemyCharacter::TryAttack(AActor* Target)
{
    if (!bCanAttack || !Target)
    {
        return;
    }

    UMagicWorldAttributeComponent* TargetAttributes =
        Target->FindComponentByClass<UMagicWorldAttributeComponent>();
    if (!TargetAttributes || !TargetAttributes->IsAlive())
    {
        return;
    }

    bCanAttack = false;
    TargetAttributes->ApplyDamage(AttackDamage);
    GetWorldTimerManager().SetTimer(
        ThinkTimer, this, &AMagicWorldEnemyCharacter::UpdateEnemyAI, 0.35f, true);
    FTimerHandle LocalAttackTimer;
    GetWorldTimerManager().SetTimer(
        LocalAttackTimer, this, &AMagicWorldEnemyCharacter::ResetAttack,
        FMath::Max(0.2f, AttackInterval), false);
}

void AMagicWorldEnemyCharacter::ResetAttack()
{
    bCanAttack = true;
}
