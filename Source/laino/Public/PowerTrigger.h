#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/PointLightComponent.h"
#include "PowerTrigger.generated.h"

UCLASS()
class LAINO_API APowerTrigger : public AActor
{
    GENERATED_BODY()
    
public:    
    APowerTrigger();

    virtual void Tick(float DeltaTime) override;

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Power")
    UStaticMeshComponent* SwitchMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Power")
    TArray<AActor*> TargetedLightActors;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Power")
    bool bIsPowerOn;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Power|Math", meta = (ClampMin = "100.0"))
    float CircuitWaveSpeed = 1800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Power|Math", meta = (ClampMin = "0.05"))
    float WarmUpDuration = 0.65f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Power|Math")
    float LeverThrowAngle = 55.0f;

    UFUNCTION(BlueprintCallable, Category = "Horror Power")
    void TogglePower();

    UFUNCTION(BlueprintPure, Category = "Horror Power|Math")
    float GetCircuitSpanRadius() const;

    UFUNCTION(BlueprintPure, Category = "Horror Power|Math")
    int32 CountActiveLights() const;

private:
    TArray<ULightComponent*> CachedLights;
    TArray<float> OriginalIntensities;
    TArray<float> ActivationDelays;

    FRotator BaseSwitchRotation = FRotator::ZeroRotator;
    float TransitionElapsedTime = 0.0f;
    float TotalTransitionWindow = 0.0f;
    bool bIsTransitioning = false;
};
