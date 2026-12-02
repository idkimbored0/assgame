#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RandomSpawner.generated.h"

UCLASS()
class LAINO_API ARandomSpawner : public AActor
{
    GENERATED_BODY()
    
public:    
    ARandomSpawner();

protected:
    virtual void BeginPlay() override;

public:	
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    TArray<TSubclassOf<AActor>> ItemClassesToSpawn;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner|Math")
    TArray<float> ItemSpawnWeights;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    TArray<AActor*> SpawnLocationAnchors;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner|Math", meta = (ClampMin = "0.0"))
    float MinSpacingDistance = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner|Math", meta = (ClampMin = "0.0"))
    float PolarScatterRadius = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner|Math")
    bool bScaleCountWithDifficulty = true;

    UFUNCTION(BlueprintCallable, Category = "Spawner|Math")
    void ExecuteWeightedSpawn();

    UFUNCTION(BlueprintPure, Category = "Spawner|Math")
    int32 SelectWeightedClassIndex() const;

    UFUNCTION(BlueprintPure, Category = "Spawner|Math")
    FVector ComputePolarJitterOffset() const;

    UFUNCTION(BlueprintPure, Category = "Spawner|Math")
    int64 CalculatePermutationCount() const;
};
