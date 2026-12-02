#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "HorrorGameInstance.generated.h"

UENUM(BlueprintType)
enum class EGameDifficulty : uint8
{
    Easy         UMETA(DisplayName = "Easy"),
    Normal       UMETA(DisplayName = "Normal"),
    Hard         UMETA(DisplayName = "Hard"),
    Extreme      UMETA(DisplayName = "Extreme"),
    Masochistic  UMETA(DisplayName = "Masochistic")
};

UCLASS()
class LAINO_API UHorrorGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    UHorrorGameInstance();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Progression")
    EGameDifficulty SelectedDifficulty;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Progression|Math Scaling", meta = (ClampMin = "1.05", ClampMax = "2.5"))
    float DifficultyGrowthBase = 1.35f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Progression|Math Scaling", meta = (ClampMin = "0.1", ClampMax = "0.95"))
    float ResourceDecayBase = 0.72f;

    UFUNCTION(BlueprintPure, Category = "Horror Progression|Math Scaling")
    int32 GetDifficultyTierIndex() const;

    UFUNCTION(BlueprintPure, Category = "Horror Progression|Math Scaling")
    float GetEnemyAggressionMultiplier() const;

    UFUNCTION(BlueprintPure, Category = "Horror Progression|Math Scaling")
    float GetResourceSpawnMultiplier() const;

    UFUNCTION(BlueprintPure, Category = "Horror Progression|Math Scaling")
    float GetBatteryDrainMultiplier() const;

    UFUNCTION(BlueprintPure, Category = "Horror Progression|Math Scaling")
    float EvaluateDynamicTension(float PlayerHealthPercent, float FlashlightBatteryPercent, float NormalizedEnemyDistance) const;
};
