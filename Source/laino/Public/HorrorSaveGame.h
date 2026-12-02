#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "HorrorSaveGame.generated.h"

UCLASS()
class LAINO_API UHorrorSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UHorrorSaveGame();

    UPROPERTY(VisibleAnywhere, Category = "SaveData")
    FString SaveSlotName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveData", meta = (ClampMin = "0.5", ClampMax = "2.5"))
    float GammaBrightnessSetting;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveData")
    FVector PlayerCheckpointLocation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveData|Math Tracking")
    FVector LevelStartLocation = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveData|Math Tracking")
    FVector LevelExitLocation = FVector(10000.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveData|Math Tracking", meta = (ClampMin = "0"))
    int32 ItemsCollectedCount = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SaveData|Math Tracking", meta = (ClampMin = "1"))
    int32 TotalItemsInLevel = 10;

    UFUNCTION(BlueprintPure, Category = "SaveData|Math")
    float EvaluateGammaCorrectedBrightness(float RawBrightnessInput) const;

    UFUNCTION(BlueprintPure, Category = "SaveData|Math")
    float GetCheckpointProgressRatio() const;

    UFUNCTION(BlueprintPure, Category = "SaveData|Math")
    float GetDistanceToNextObjective(const FVector& CurrentPlayerLocation) const;

    UFUNCTION(BlueprintPure, Category = "SaveData|Math")
    float CalculateCompletionPercentage() const;
};
