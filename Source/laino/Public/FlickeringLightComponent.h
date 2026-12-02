#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/LightComponent.h"
#include "FlickeringLightComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LAINO_API UFlickeringLightComponent : public UActorComponent
{
    GENERATED_BODY()

public:    
    UFlickeringLightComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
    virtual void BeginPlay() override;

    void TriggerFlicker();

    FTimerHandle FlickerTimerHandle;
    ULightComponent* ParentLightComp;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Flicker")
    float MinFlickerDelay;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Flicker")
    float MaxFlickerDelay;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Flicker|Math Curves")
    float HumAmplitude = 0.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Flicker|Math Curves")
    float DelayCurveExponent = 2.5f;

    float BaseIntensity = 5000.0f;
    float ElapsedTime = 0.0f;
};
