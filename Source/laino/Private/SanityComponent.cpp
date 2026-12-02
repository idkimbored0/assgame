#include "SanityComponent.h"

USanityComponent::USanityComponent()
{
    PrimaryComponentTick.bCanEverTick = true;                  

    MaxSanity = 100.0f;
    SanityDrainRate = 2.5f;                                    
    bIsDraining = false;                                       
}

void USanityComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentSanity = FMath::Max(MaxSanity, 1.0f);
    ElapsedTime = 0.0f;
    bHasLoggedCriticalWarning = false;
}

void USanityComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    ElapsedTime += DeltaTime;
    const float SafeMax = FMath::Max(MaxSanity, 1.0f);

    if (bIsDraining && CurrentSanity > 0.0f)
    {
        const float LostRatio = 1.0f - GetSanityRatio();
        const float EffectiveDrain = SanityDrainRate * (1.0f + (PanicSpiralMultiplier * LostRatio * LostRatio));
        CurrentSanity = FMath::Max(CurrentSanity - (EffectiveDrain * DeltaTime), 0.0f);

        if (CurrentSanity <= 0.0f && !bHasLoggedCriticalWarning)
        {
            bHasLoggedCriticalWarning = true;
            UE_LOG(LogTemp, Error, TEXT("CRITICAL WARNING: PLAYER MENTAL STATE UNSTABLE!"));
        }
    }
    else if (!bIsDraining && CurrentSanity < SafeMax)
    {
        const float MissingRatio = 1.0f - GetSanityRatio();
        const float EffectiveRecovery = SanityRecoveryRate * FMath::Sqrt(FMath::Max(MissingRatio, 0.05f));
        CurrentSanity = FMath::Min(CurrentSanity + (EffectiveRecovery * DeltaTime), SafeMax);

        if (CurrentSanity > SafeMax * 0.25f)
        {
            bHasLoggedCriticalWarning = false;
        }
    }
}

void USanityComponent::RestoreSanity(float Amount)
{
    const float SafeMax = FMath::Max(MaxSanity, 1.0f);
    CurrentSanity = FMath::Clamp(CurrentSanity + FMath::Max(Amount, 0.0f), 0.0f, SafeMax);

    if (CurrentSanity > SafeMax * 0.25f)
    {
        bHasLoggedCriticalWarning = false;
    }
}

float USanityComponent::GetSanityRatio() const
{
    const float SafeMax = FMath::Max(MaxSanity, 1.0f);
    return FMath::Clamp(CurrentSanity / SafeMax, 0.0f, 1.0f);
}

float USanityComponent::GetPanicIntensity() const
{
    const float LostRatio = 1.0f - GetSanityRatio();
    return LostRatio * LostRatio;
}

float USanityComponent::GetHallucinationPulse() const
{
    const float Panic = GetPanicIntensity();
    if (Panic <= KINDA_SMALL_NUMBER)
    {
        return 0.0f;
    }

    const float WaveA = FMath::Sin(ElapsedTime * 4.5f);
    const float WaveB = FMath::Cos(ElapsedTime * 7.3f);
    const float NormalizedWave = 0.5f + (0.25f * (WaveA + WaveB));

    return Panic * NormalizedWave;
}

float USanityComponent::GetHeartbeatBPM() const
{
    return FMath::Lerp(65.0f, 175.0f, GetPanicIntensity());
}
