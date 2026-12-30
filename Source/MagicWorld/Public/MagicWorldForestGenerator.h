#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MagicWorldForestGenerator.generated.h"

class UHierarchicalInstancedStaticMeshComponent;
class UStaticMeshComponent;

UCLASS()
class MAGICWORLD_API AMagicWorldForestGenerator : public AActor
{
    GENERATED_BODY()

public:
    AMagicWorldForestGenerator();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category="Forest|Components")
    TObjectPtr<UStaticMeshComponent> Ground;

    UPROPERTY(VisibleAnywhere, Category="Forest|Instances")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> TreeTrunks;

    UPROPERTY(VisibleAnywhere, Category="Forest|Instances")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> TreeCanopies;

    UPROPERTY(VisibleAnywhere, Category="Forest|Instances")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Understory;

    UPROPERTY(VisibleAnywhere, Category="Forest|Instances")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Rocks;

    UPROPERTY(VisibleAnywhere, Category="Forest|Instances")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> CrystalGrowths;

    UPROPERTY(VisibleAnywhere, Category="Forest|Instances")
    TObjectPtr<UHierarchicalInstancedStaticMeshComponent> GrassClumps;

    UPROPERTY(EditAnywhere, Category="Forest|Generation", meta=(ClampMin="1"))
    int32 RandomSeed = 80421;

    UPROPERTY(EditAnywhere, Category="Forest|Generation", meta=(ClampMin="0", ClampMax="500"))
    int32 TreeCount = 95;

    UPROPERTY(EditAnywhere, Category="Forest|Generation", meta=(ClampMin="0", ClampMax="1000"))
    int32 UnderstoryCount = 180;

    UPROPERTY(EditAnywhere, Category="Forest|Generation", meta=(ClampMin="0", ClampMax="500"))
    int32 RockCount = 85;

    UPROPERTY(EditAnywhere, Category="Forest|Generation", meta=(ClampMin="0", ClampMax="500"))
    int32 GrassCount = 220;

    UPROPERTY(EditAnywhere, Category="Forest|Generation", meta=(ClampMin="500.0"))
    float ForestRadius = 5200.0f;

    void GenerateForest();
};
