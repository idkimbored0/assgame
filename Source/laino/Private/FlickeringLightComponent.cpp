#include "FlickeringLightComponent.h"
#include "TimerManager.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"


UFlickeringLightComponent::UFlickeringLightComponent()
{
    PrimaryComponentTick.bCanEverTick = true;                  
    MinFlickerDelay = 0.05f;
    MaxFlickerDelay = 0.6f;
}

void UFlickeringLightComponent::BeginPlay()
{
    Super::BeginPlay();
    
    ParentLightComp = GetOwner()->FindComponentByClass<ULightComponent>();

    if (ParentLightComp)
    {
        BaseIntensity = ParentLightComp->Intensity;
        TriggerFlicker();                                      
    }
}

void UFlickeringLightComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (ParentLightComp && ParentLightComp->IsVisible())
    {
        ElapsedTime += DeltaTime;

        // 1. Adding Three Prime-Speed Sine Waves for Organic Voltage Hum
        const float Wave1 = FMath::Sin(ElapsedTime * 19.0f);
        const float Wave2 = FMath::Sin(ElapsedTime * 31.0f);
        const float Wave3 = FMath::Sin(ElapsedTime * 53.0f);
        const float AverageWave = (Wave1 + Wave2 + Wave3) / 3.0f;

        // 2. Linear Mapping from [-1, 1] to Brightness Multiplier
        const float BrightnessMultiplier = 1.0f + (HumAmplitude * AverageWave);
        ParentLightComp->SetIntensity(BaseIntensity * FMath::Max(BrightnessMultiplier, 0.05f));
    }
}

void UFlickeringLightComponent::TriggerFlicker()
{
    if (ParentLightComp)
    {
        ParentLightComp->SetVisibility(!ParentLightComp->IsVisible());

        // 3. Power Curve Distribution (y = x^p) for Realistic Delay Skew
        const float UniformRandom = FMath::FRand();
        const float SkewedRatio = FMath::Pow(UniformRandom, DelayCurveExponent);
        const float CurvedDelay = FMath::Lerp(MinFlickerDelay, MaxFlickerDelay, SkewedRatio);

        GetWorld()->GetTimerManager().SetTimer(FlickerTimerHandle, this, &UFlickeringLightComponent::TriggerFlicker, CurvedDelay, false);
    }
}
