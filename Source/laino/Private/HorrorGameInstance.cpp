#include "HorrorGameInstance.h"                               

UHorrorGameInstance::UHorrorGameInstance()
{
    SelectedDifficulty = EGameDifficulty::Normal;
}

int32 UHorrorGameInstance::GetDifficultyTierIndex() const
{
    return FMath::Clamp(static_cast<int32>(SelectedDifficulty), 0, 4);
}

float UHorrorGameInstance::GetEnemyAggressionMultiplier() const
{
    const float Exponent = static_cast<float>(GetDifficultyTierIndex() - 1);
    return FMath::Pow(DifficultyGrowthBase, Exponent);
}

float UHorrorGameInstance::GetResourceSpawnMultiplier() const
{
    const float Exponent = static_cast<float>(GetDifficultyTierIndex() - 1);
    return FMath::Pow(ResourceDecayBase, Exponent);
}

float UHorrorGameInstance::GetBatteryDrainMultiplier() const
{
    const float X = static_cast<float>(GetDifficultyTierIndex());
    return (0.15f * X * X) + (0.25f * X) + 0.60f;
}

float UHorrorGameInstance::EvaluateDynamicTension(float PlayerHealthPercent, float FlashlightBatteryPercent, float NormalizedEnemyDistance) const
{
    const float HealthRisk = 1.0f - FMath::Clamp(PlayerHealthPercent, 0.0f, 1.0f);
    const float BatteryRisk = 1.0f - FMath::Clamp(FlashlightBatteryPercent, 0.0f, 1.0f);
    const float ProximityRisk = FMath::Square(1.0f - FMath::Clamp(NormalizedEnemyDistance, 0.0f, 1.0f));

    const float RawTension = (0.35f * HealthRisk) + (0.20f * BatteryRisk) + (0.45f * ProximityRisk);
    const float ScaledTension = RawTension * FMath::Sqrt(GetEnemyAggressionMultiplier());

    return FMath::Clamp(ScaledTension, 0.0f, 1.0f);
}
