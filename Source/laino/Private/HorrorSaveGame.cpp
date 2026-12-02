#include "HorrorSaveGame.h"

UHorrorSaveGame::UHorrorSaveGame()
{
    SaveSlotName = TEXT("HorrorPlayerProfile");
    GammaBrightnessSetting = 1.0f;
    PlayerCheckpointLocation = FVector::ZeroVector;
}

float UHorrorSaveGame::EvaluateGammaCorrectedBrightness(float RawBrightnessInput) const
{
    const float ClampedInput = FMath::Clamp(RawBrightnessInput, 0.0f, 1.0f);
    const float SafeGamma = FMath::Clamp(GammaBrightnessSetting, 0.5f, 2.5f);
    return FMath::Pow(ClampedInput, 1.0f / SafeGamma);
}

float UHorrorSaveGame::GetCheckpointProgressRatio() const
{
    const FVector TotalPath = LevelExitLocation - LevelStartLocation;
    const float TotalLengthSquared = TotalPath.SizeSquared();

    if (TotalLengthSquared <= KINDA_SMALL_NUMBER)
    {
        return 0.0f;
    }

    const FVector PlayerOffset = PlayerCheckpointLocation - LevelStartLocation;
    const float ProjectedRatio = FVector::DotProduct(PlayerOffset, TotalPath) / TotalLengthSquared;

    return FMath::Clamp(ProjectedRatio, 0.0f, 1.0f);
}

float UHorrorSaveGame::GetDistanceToNextObjective(const FVector& CurrentPlayerLocation) const
{
    const float Dx = LevelExitLocation.X - CurrentPlayerLocation.X;
    const float Dy = LevelExitLocation.Y - CurrentPlayerLocation.Y;
    const float Dz = LevelExitLocation.Z - CurrentPlayerLocation.Z;

    return FMath::Sqrt((Dx * Dx) + (Dy * Dy) + (Dz * Dz));
}

float UHorrorSaveGame::CalculateCompletionPercentage() const
{
    const float PathProgress = GetCheckpointProgressRatio();
    const float ItemRatio = FMath::Clamp(static_cast<float>(ItemsCollectedCount) / FMath::Max(TotalItemsInLevel, 1), 0.0f, 1.0f);

    return ((0.60f * PathProgress) + (0.40f * ItemRatio)) * 100.0f;
}
