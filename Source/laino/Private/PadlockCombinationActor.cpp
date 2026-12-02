#include "PadlockCombinationActor.h"
#include "Engine/Engine.h"

APadlockCombinationActor::APadlockCombinationActor()
{
    PrimaryActorTick.bCanEverTick = false;
    TargetCombinationCode = TEXT("1234");
    LinkedLockedDoorActor = nullptr;
}

bool APadlockCombinationActor::AttemptUnlock(FString EnteredCode)
{
    if (bIsUnlocked)
    {
        return true;
    }

    if (EnteredCode.Equals(TargetCombinationCode))
    {
        bIsUnlocked = true;
        UE_LOG(LogTemp, Warning, TEXT("PUZZLE SOLVED: CLAMP SHACKLES OPENED!"));
        
        if (LinkedLockedDoorActor)
        {
            LinkedLockedDoorActor->SetActorEnableCollision(true); 
        }
        return true;
    }

    FailedAttemptCount++;
    const int32 ExactDigits = CountExactMatchingDigits(EnteredCode);
    const int32 AccuracyPercent = FMath::RoundToInt(CalculateModularDialAccuracy(EnteredCode) * 100.0f);

    if (GEngine)
    {
        const FString Feedback = FString::Printf(
            TEXT("COMBINATION INCORRECT (%d/%d exact digits | %d%% dial proximity)"),
            ExactDigits,
            TargetCombinationCode.Len(),
            AccuracyPercent
        );
        GEngine->AddOnScreenDebugMessage(-1, 2.5f, FColor::Red, Feedback);
    }

    return false;
}

void APadlockCombinationActor::GenerateRandomNumericCode(int32 DigitCount)
{
    const int32 SafeLength = FMath::Clamp(DigitCount, 1, 10);
    FString NewCode;
    NewCode.Reserve(SafeLength);

    for (int32 i = 0; i < SafeLength; ++i)
    {
        const int32 RandomDigit = FMath::RandRange(0, 9);
        NewCode.AppendInt(RandomDigit);
    }

    TargetCombinationCode = NewCode;
    FailedAttemptCount = 0;
    bIsUnlocked = false;
}

int32 APadlockCombinationActor::CountExactMatchingDigits(const FString& EnteredCode) const
{
    const int32 CompareLength = FMath::Min(EnteredCode.Len(), TargetCombinationCode.Len());
    int32 ExactMatches = 0;

    for (int32 i = 0; i < CompareLength; ++i)
    {
        if (EnteredCode[i] == TargetCombinationCode[i])
        {
            ExactMatches++;
        }
    }

    return ExactMatches;
}

float APadlockCombinationActor::CalculateModularDialAccuracy(const FString& EnteredCode) const
{
    const int32 TargetLength = TargetCombinationCode.Len();
    if (TargetLength <= 0 || EnteredCode.Len() != TargetLength)
    {
        return 0.0f;
    }

    float TotalWheelScore = 0.0f;

    for (int32 i = 0; i < TargetLength; ++i)
    {
        const int32 EnteredDigit = FMath::Clamp(static_cast<int32>(EnteredCode[i]) - static_cast<int32>('0'), 0, 9);
        const int32 TargetDigit = FMath::Clamp(static_cast<int32>(TargetCombinationCode[i]) - static_cast<int32>('0'), 0, 9);

        const int32 RawDiff = FMath::Abs(EnteredDigit - TargetDigit);
        const int32 ShortestCircularSteps = FMath::Min(RawDiff, 10 - RawDiff);

        const float WheelAccuracy = 1.0f - (static_cast<float>(ShortestCircularSteps) / 5.0f);
        TotalWheelScore += WheelAccuracy;
    }

    return FMath::Clamp(TotalWheelScore / static_cast<float>(TargetLength), 0.0f, 1.0f);
}

float APadlockCombinationActor::GetDialRotationAngleDegrees(int32 DigitValue) const
{
    const int32 WrappedDigit = ((DigitValue % 10) + 10) % 10;
    return static_cast<float>(WrappedDigit) * 36.0f;
}

int64 APadlockCombinationActor::GetTotalPossibleCombinations() const
{
    const int32 Length = FMath::Clamp(TargetCombinationCode.Len(), 1, 12);
    int64 Permutations = 1;
    for (int32 i = 0; i < Length; ++i)
    {
        Permutations *= 10;
    }
    return Permutations;
}
