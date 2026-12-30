#include "MagicWorldCombatComponent.h"

#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "MagicWorldAttributeComponent.h"
#include "MagicWorldEquipmentComponent.h"
#include "TimerManager.h"

UMagicWorldCombatComponent::UMagicWorldCombatComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool UMagicWorldCombatComponent::PerformLightAttack()
{
    return PerformAttack(false);
}

bool UMagicWorldCombatComponent::PerformHeavyAttack()
{
    return PerformAttack(true);
}

bool UMagicWorldCombatComponent::PerformAttack(bool bHeavyAttack)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character || !Character->GetWorld() || bAttackOnCooldown)
    {
        return false;
    }

    UMagicWorldAttributeComponent* Attributes =
        Character->FindComponentByClass<UMagicWorldAttributeComponent>();

    const float StaminaCost = bHeavyAttack ? HeavyAttackStaminaCost : LightAttackStaminaCost;
    if (Attributes && !Attributes->SpendStamina(StaminaCost))
    {
        return false;
    }

    bAttackOnCooldown = true;
    const float Cooldown = bHeavyAttack ? HeavyAttackCooldown : LightAttackCooldown;
    Character->GetWorldTimerManager().SetTimer(
        AttackCooldownTimer, this, &UMagicWorldCombatComponent::FinishAttackCooldown,
        FMath::Max(0.05f, Cooldown), false);

    OnAttackStarted.Broadcast(bHeavyAttack);

    UAnimMontage* Montage = bHeavyAttack ? HeavyAttackMontage.Get() : LightAttackMontage.Get();
    if (Montage && Character->GetMesh())
    {
        if (UAnimInstance* AnimInstance = Character->GetMesh()->GetAnimInstance())
        {
            AnimInstance->Montage_Play(Montage);
        }
    }

    const UMagicWorldEquipmentComponent* Equipment =
        Character->FindComponentByClass<UMagicWorldEquipmentComponent>();
    const float EquipmentDamageBonus = Equipment ? Equipment->GetTotalAttackBonus() : 0.0f;
    ApplyAttackHit((bHeavyAttack ? HeavyAttackDamage : LightAttackDamage) + EquipmentDamageBonus);
    return true;
}

void UMagicWorldCombatComponent::ApplyAttackHit(float Damage)
{
    AActor* OwnerActor = GetOwner();
    UWorld* World = GetWorld();
    if (!OwnerActor || !World || Damage <= 0.0f)
    {
        return;
    }

    const FVector Start = OwnerActor->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    const FVector Forward = OwnerActor->GetActorForwardVector();
    const FVector Center = Start + Forward * AttackRange;

    FCollisionObjectQueryParams ObjectQuery;
    ObjectQuery.AddObjectTypesToQuery(ECC_Pawn);

    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(MagicWorldMeleeAttack), false);
    QueryParams.AddIgnoredActor(OwnerActor);

    TArray<FOverlapResult> Hits;
    World->OverlapMultiByObjectType(
        Hits, Center, FQuat::Identity, ObjectQuery,
        FCollisionShape::MakeSphere(AttackRadius), QueryParams);

    TSet<AActor*> DamagedActors;
    for (const FOverlapResult& Hit : Hits)
    {
        AActor* Target = Hit.GetActor();
        if (!Target || DamagedActors.Contains(Target))
        {
            continue;
        }

        if (UMagicWorldAttributeComponent* TargetAttributes =
            Target->FindComponentByClass<UMagicWorldAttributeComponent>())
        {
            DamagedActors.Add(Target);
            TargetAttributes->ApplyDamage(Damage);
        }
    }
}

void UMagicWorldCombatComponent::FinishAttackCooldown()
{
    bAttackOnCooldown = false;
}
