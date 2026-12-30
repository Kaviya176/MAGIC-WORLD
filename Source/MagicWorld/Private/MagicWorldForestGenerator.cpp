#include "MagicWorldForestGenerator.h"

#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AMagicWorldForestGenerator::AMagicWorldForestGenerator()
{
    PrimaryActorTick.bCanEverTick = false;

    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("ForestRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));

    Ground = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ForestGround"));
    Ground->SetupAttachment(SceneRoot);
    if (CubeMesh.Succeeded())
    {
        Ground->SetStaticMesh(CubeMesh.Object);
    }
    Ground->SetRelativeLocation(FVector(0.0f, 0.0f, -105.0f));
    Ground->SetRelativeScale3D(FVector(125.0f, 125.0f, 1.0f));
    Ground->SetCollisionProfileName(TEXT("BlockAll"));

    TreeTrunks = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("TreeTrunks"));
    TreeTrunks->SetupAttachment(SceneRoot);
    if (CylinderMesh.Succeeded())
    {
        TreeTrunks->SetStaticMesh(CylinderMesh.Object);
    }
    TreeTrunks->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    TreeCanopies = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("TreeCanopies"));
    TreeCanopies->SetupAttachment(SceneRoot);
    if (SphereMesh.Succeeded())
    {
        TreeCanopies->SetStaticMesh(SphereMesh.Object);
    }
    TreeCanopies->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Understory = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("ForestUnderstory"));
    Understory->SetupAttachment(SceneRoot);
    if (SphereMesh.Succeeded())
    {
        Understory->SetStaticMesh(SphereMesh.Object);
    }
    Understory->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Rocks = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("ForestRocks"));
    Rocks->SetupAttachment(SceneRoot);
    if (SphereMesh.Succeeded())
    {
        Rocks->SetStaticMesh(SphereMesh.Object);
    }
    Rocks->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    CrystalGrowths = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("CrystalGrowths"));
    CrystalGrowths->SetupAttachment(SceneRoot);
    if (ConeMesh.Succeeded())
    {
        CrystalGrowths->SetStaticMesh(ConeMesh.Object);
    }
    CrystalGrowths->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    GrassClumps = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("GrassClumps"));
    GrassClumps->SetupAttachment(SceneRoot);
    if (ConeMesh.Succeeded())
    {
        GrassClumps->SetStaticMesh(ConeMesh.Object);
    }
    GrassClumps->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMagicWorldForestGenerator::BeginPlay()
{
    Super::BeginPlay();
    GenerateForest();
}

void AMagicWorldForestGenerator::GenerateForest()
{
    FRandomStream Random(RandomSeed);

    auto RandomPoint = [&Random, this](float InnerRadius)
    {
        const float Angle = Random.FRandRange(0.0f, 2.0f * PI);
        const float Radius = FMath::Sqrt(Random.FRandRange(InnerRadius * InnerRadius, ForestRadius * ForestRadius));
        return FVector(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, 0.0f);
    };

    // Keep a clear starting area around the player spawn.
    for (int32 Index = 0; Index < TreeCount; ++Index)
    {
        const FVector Location = RandomPoint(1250.0f);
        const float Height = Random.FRandRange(5.0f, 8.5f);
        const float CanopyScale = Random.FRandRange(4.0f, 6.5f);
        const FRotator Rotation(0.0f, Random.FRandRange(0.0f, 360.0f), 0.0f);

        TreeTrunks->AddInstance(FTransform(Rotation, Location + FVector(0.0f, 0.0f, 280.0f), FVector(0.65f, 0.65f, Height)));
        TreeCanopies->AddInstance(FTransform(Rotation, Location + FVector(0.0f, 0.0f, Random.FRandRange(650.0f, 850.0f)), FVector(CanopyScale, CanopyScale, CanopyScale * 0.9f)));
    }

    for (int32 Index = 0; Index < UnderstoryCount; ++Index)
    {
        const FVector Location = RandomPoint(250.0f);
        const float Scale = Random.FRandRange(0.65f, 1.5f);
        Understory->AddInstance(FTransform(FRotator(0.0f, Random.FRandRange(0.0f, 360.0f), 0.0f), Location + FVector(0.0f, 0.0f, 65.0f), FVector(Scale * 1.5f, Scale * 1.5f, Scale)));
    }

    for (int32 Index = 0; Index < RockCount; ++Index)
    {
        const FVector Location = RandomPoint(350.0f);
        const float Scale = Random.FRandRange(0.7f, 2.2f);
        Rocks->AddInstance(FTransform(FRotator(Random.FRandRange(-18.0f, 18.0f), Random.FRandRange(0.0f, 360.0f), Random.FRandRange(-18.0f, 18.0f)), Location + FVector(0.0f, 0.0f, 35.0f), FVector(Scale * 1.5f, Scale, Scale * 0.7f)));
    }

    for (int32 Index = 0; Index < GrassCount; ++Index)
    {
        const FVector Location = RandomPoint(180.0f);
        const float Scale = Random.FRandRange(0.35f, 0.8f);
        GrassClumps->AddInstance(FTransform(FRotator(0.0f, Random.FRandRange(0.0f, 360.0f), 0.0f), Location + FVector(0.0f, 0.0f, 22.0f), FVector(Scale, Scale, Scale * 1.8f)));
    }

    // Small magical crystal clusters are intentionally sparse landmarks.
    for (int32 Index = 0; Index < 12; ++Index)
    {
        const FVector Location = RandomPoint(1900.0f);
        const float Scale = Random.FRandRange(1.2f, 2.0f);
        CrystalGrowths->AddInstance(FTransform(FRotator(0.0f, Random.FRandRange(0.0f, 360.0f), 0.0f), Location + FVector(0.0f, 0.0f, 80.0f), FVector(Scale * 0.65f, Scale * 0.65f, Scale * 2.2f)));
    }
}
