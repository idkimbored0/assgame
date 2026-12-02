#include "RandomSpawner.h"
#include "Engine/World.h"
#include "HorrorGameInstance.h"

ARandomSpawner::ARandomSpawner()
{
    PrimaryActorTick.bCanEverTick = false;                    
}

void ARandomSpawner::BeginPlay()
{
    Super::BeginPlay();
    ExecuteWeightedSpawn();
}

void ARandomSpawner::ExecuteWeightedSpawn()
{
    UWorld* World = GetWorld();
    if (!IsValid(World) || ItemClassesToSpawn.Num() == 0 || SpawnLocationAnchors.Num() == 0)
    {
        return;
    }

    TArray<AActor*> ValidAnchors;
    for (AActor* Anchor : SpawnLocationAnchors)
    {
        if (IsValid(Anchor))
        {
            ValidAnchors.Add(Anchor);
        }
    }

    if (ValidAnchors.Num() == 0)
    {
        return;
    }

    for (int32 i = ValidAnchors.Num() - 1; i > 0; --i)
    {
        const int32 SwapIndex = FMath::RandRange(0, i);
        ValidAnchors.Swap(i, SwapIndex);
    }

    float DifficultyScale = 1.0f;
    if (bScaleCountWithDifficulty)
    {
        if (UHorrorGameInstance* GameInst = Cast<UHorrorGameInstance>(World->GetGameInstance()))
        {
            DifficultyScale = GameInst->GetResourceSpawnMultiplier();
        }
    }

    const int32 BaseSpawnCount = FMath::Min(ItemClassesToSpawn.Num(), ValidAnchors.Num());
    const int32 ScaledSpawnCount = FMath::Clamp(FMath::RoundToInt(static_cast<float>(BaseSpawnCount) * DifficultyScale), 1, ValidAnchors.Num());
    const float MinSpacingSquared = MinSpacingDistance * MinSpacingDistance;

    TArray<FVector> UsedSpawnLocations;

    for (int32 i = 0; i < ScaledSpawnCount; ++i)
    {
        const int32 ChosenClassIndex = SelectWeightedClassIndex();
        if (!ItemClassesToSpawn.IsValidIndex(ChosenClassIndex) || !ItemClassesToSpawn[ChosenClassIndex])
        {
            continue;
        }

        AActor* CandidateAnchor = nullptr;
        for (int32 a = 0; a < ValidAnchors.Num(); ++a)
        {
            const FVector CandidatePos = ValidAnchors[a]->GetActorLocation();
            bool bTooClose = false;

            for (int32 u = 0; u < UsedSpawnLocations.Num(); ++u)
            {
                if (FVector::DistSquared(CandidatePos, UsedSpawnLocations[u]) < MinSpacingSquared)
                {
                    bTooClose = true;
                    break;
                }
            }

            if (!bTooClose)
            {
                CandidateAnchor = ValidAnchors[a];
                ValidAnchors.RemoveAt(a);
                break;
            }
        }

        if (!IsValid(CandidateAnchor))
        {
            break;
        }

        const FVector BaseLocation = CandidateAnchor->GetActorLocation();
        const FVector FinalLocation = BaseLocation + ComputePolarJitterOffset();
        const float RandomYaw = FMath::FRandRange(0.0f, 360.0f);
        const FRotator FinalRotation(0.0f, RandomYaw, 0.0f);

        World->SpawnActor<AActor>(ItemClassesToSpawn[ChosenClassIndex], FinalLocation, FinalRotation);
        UsedSpawnLocations.Add(BaseLocation);
    }
}

int32 ARandomSpawner::SelectWeightedClassIndex() const
{
    const int32 ClassCount = ItemClassesToSpawn.Num();
    if (ClassCount <= 0)
    {
        return INDEX_NONE;
    }

    float TotalWeight = 0.0f;
    for (int32 i = 0; i < ClassCount; ++i)
    {
        const float Weight = ItemSpawnWeights.IsValidIndex(i) ? FMath::Max(ItemSpawnWeights[i], 0.0f) : 1.0f;
        TotalWeight += Weight;
    }

    if (TotalWeight <= KINDA_SMALL_NUMBER)
    {
        return FMath::RandRange(0, ClassCount - 1);
    }

    const float RandomRoll = FMath::FRandRange(0.0f, TotalWeight);
    float CumulativeWeight = 0.0f;

    for (int32 i = 0; i < ClassCount; ++i)
    {
        const float Weight = ItemSpawnWeights.IsValidIndex(i) ? FMath::Max(ItemSpawnWeights[i], 0.0f) : 1.0f;
        CumulativeWeight += Weight;
        if (RandomRoll <= CumulativeWeight)
        {
            return i;
        }
    }

    return ClassCount - 1;
}

FVector ARandomSpawner::ComputePolarJitterOffset() const
{
    if (PolarScatterRadius <= 0.0f)
    {
        return FVector::ZeroVector;
    }

    const float Radius = PolarScatterRadius * FMath::Sqrt(FMath::FRand());
    const float Theta = FMath::FRandRange(0.0f, TWO_PI);

    const float OffsetX = Radius * FMath::Cos(Theta);
    const float OffsetY = Radius * FMath::Sin(Theta);

    return FVector(OffsetX, OffsetY, 0.0f);
}

int64 ARandomSpawner::CalculatePermutationCount() const
{
    const int32 N = SpawnLocationAnchors.Num();
    const int32 K = FMath::Min(ItemClassesToSpawn.Num(), N);

    if (N <= 0 || K <= 0)
    {
        return 0;
    }

    int64 Permutations = 1;
    for (int32 i = 0; i < K; ++i)
    {
        Permutations *= static_cast<int64>(N - i);
    }
    return Permutations;
}
