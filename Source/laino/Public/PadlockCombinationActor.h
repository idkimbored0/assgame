#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PadlockCombinationActor.generated.h"

UCLASS()
class LAINO_API APadlockCombinationActor : public AActor
{
    GENERATED_BODY()
    
public:    
    APadlockCombinationActor();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Puzzle")
    FString TargetCombinationCode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Puzzle")
    AActor* LinkedLockedDoorActor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Puzzle|Math", meta = (ClampMin = "1"))
    int32 MaxFailedAttempts = 5;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Puzzle|Math")
    int32 FailedAttemptCount = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Puzzle|Math")
    bool bIsUnlocked = false;

    UFUNCTION(BlueprintCallable, Category = "Horror Puzzle")
    bool AttemptUnlock(FString EnteredCode);

    UFUNCTION(BlueprintCallable, Category = "Horror Puzzle|Math")
    void GenerateRandomNumericCode(int32 DigitCount = 4);

    UFUNCTION(BlueprintPure, Category = "Horror Puzzle|Math")
    int32 CountExactMatchingDigits(const FString& EnteredCode) const;

    UFUNCTION(BlueprintPure, Category = "Horror Puzzle|Math")
    float CalculateModularDialAccuracy(const FString& EnteredCode) const;

    UFUNCTION(BlueprintPure, Category = "Horror Puzzle|Math")
    float GetDialRotationAngleDegrees(int32 DigitValue) const;

    UFUNCTION(BlueprintPure, Category = "Horror Puzzle|Math")
    int64 GetTotalPossibleCombinations() const;
};
