#include "PowerTrigger.h"
#include "Components/StaticMeshComponent.h"
#include "Components/LightComponent.h"

APowerTrigger::APowerTrigger()
{
    PrimaryActorTick.bCanEverTick = true;

    SwitchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SwitchMesh"));
    RootComponent = SwitchMesh;

    bIsPowerOn = true;
}

void APowerTrigger::BeginPlay()
{
    Super::BeginPlay();

    if (IsValid(SwitchMesh))
    {
        BaseSwitchRotation = SwitchMesh->GetRelativeRotation();
    }

    CachedLights.Empty();
    OriginalIntensities.Empty();
    ActivationDelays.Empty();

    const FVector SwitchOrigin = GetActorLocation();
    const float SafeSpeed = FMath::Max(CircuitWaveSpeed, 100.0f);

    for (AActor* LightActor : TargetedLightActors)
    {
        if (!IsValid(LightActor))
        {
            continue;
        }

        TArray<ULightComponent*> LightComponents;
        LightActor->GetComponents<ULightComponent>(LightComponents);

        for (ULightComponent* LightComp : LightComponents)
        {
            if (IsValid(LightComp))
            {
                const float DistanceFromBox = FVector::Dist(SwitchOrigin, LightComp->GetComponentLocation());
                const float DelaySeconds = DistanceFromBox / SafeSpeed;

                CachedLights.Add(LightComp);
                OriginalIntensities.Add(LightComp->Intensity);
                ActivationDelays.Add(DelaySeconds);

                LightComp->SetVisibility(bIsPowerOn);
            }
        }
    }
}

void APowerTrigger::TogglePower()
{
    bIsPowerOn = !bIsPowerOn;
    TransitionElapsedTime = 0.0f;
    bIsTransitioning = true;

    float MaxDelay = 0.0f;
    for (int32 i = 0; i < ActivationDelays.Num(); ++i)
    {
        if (ActivationDelays[i] > MaxDelay)
        {
            MaxDelay = ActivationDelays[i];
        }
    }

    TotalTransitionWindow = MaxDelay + FMath::Max(WarmUpDuration, 0.05f);

    FString PowerStateMsg = bIsPowerOn ? TEXT("POWER RESTORED!") : TEXT("POWER CUT - DARKNESS ENGAGED!");
    UE_LOG(LogTemp, Warning, TEXT("%s"), *PowerStateMsg);
}

void APowerTrigger::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsTransitioning)
    {
        return;
    }

    TransitionElapsedTime += DeltaTime;

    const float SafeWarmUp = FMath::Max(WarmUpDuration, 0.05f);
    const float LeverAlpha = FMath::Clamp(TransitionElapsedTime / 0.2f, 0.0f, 1.0f);
    const float SmoothLever = LeverAlpha * LeverAlpha * (3.0f - 2.0f * LeverAlpha);
    const float TargetPitch = bIsPowerOn ? -LeverThrowAngle : LeverThrowAngle;

    if (IsValid(SwitchMesh))
    {
        SwitchMesh->SetRelativeRotation(BaseSwitchRotation + FRotator(TargetPitch * SmoothLever, 0.0f, 0.0f));
    }

    for (int32 i = 0; i < CachedLights.Num(); ++i)
    {
        ULightComponent* LightComp = CachedLights[i];
        if (!IsValid(LightComp))
        {
            continue;
        }

        const float LocalTime = TransitionElapsedTime - ActivationDelays[i];
        if (LocalTime <= 0.0f)
        {
            continue;
        }

        const float Progress = FMath::Clamp(LocalTime / SafeWarmUp, 0.0f, 1.0f);

        if (bIsPowerOn)
        {
            LightComp->SetVisibility(true);
            const float CubicRamp = Progress * Progress * Progress;
            const float SurgeWave = 1.0f + (0.25f * FMath::Sin(Progress * PI * 3.0f) * (1.0f - Progress));
            LightComp->SetIntensity(OriginalIntensities[i] * CubicRamp * SurgeWave);
        }
        else
        {
            const float InverseProgress = 1.0f - Progress;
            const float QuadraticDrop = InverseProgress * InverseProgress;
            LightComp->SetIntensity(OriginalIntensities[i] * QuadraticDrop);

            if (Progress >= 1.0f)
            {
                LightComp->SetVisibility(false);
            }
        }
    }

    if (TransitionElapsedTime >= TotalTransitionWindow)
    {
        bIsTransitioning = false;
    }
}

float APowerTrigger::GetCircuitSpanRadius() const
{
    const FVector Origin = GetActorLocation();
    float MaxDistanceSquared = 0.0f;

    for (int32 i = 0; i < CachedLights.Num(); ++i)
    {
        if (IsValid(CachedLights[i]))
        {
            const float DistSq = FVector::DistSquared(Origin, CachedLights[i]->GetComponentLocation());
            if (DistSq > MaxDistanceSquared)
            {
                MaxDistanceSquared = DistSq;
            }
        }
    }

    return FMath::Sqrt(MaxDistanceSquared);
}

int32 APowerTrigger::CountActiveLights() const
{
    int32 ActiveCount = 0;
    for (int32 i = 0; i < CachedLights.Num(); ++i)
    {
        if (IsValid(CachedLights[i]) && CachedLights[i]->IsVisible())
        {
            ActiveCount++;
        }
    }
    return ActiveCount;
}
