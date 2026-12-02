#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SanityComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LAINO_API USanityComponent : public UActorComponent
{
    GENERATED_BODY()

public:    
    USanityComponent();

protected:
    virtual void BeginPlay() override;

public:    
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Sanity", meta = (ClampMin = "1.0"))
    float MaxSanity;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Sanity")
    float CurrentSanity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Sanity", meta = (ClampMin = "0.0"))
    float SanityDrainRate;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Sanity", meta = (ClampMin = "0.0"))
    float SanityRecoveryRate = 1.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Sanity")
    bool bIsDraining;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Sanity|Math", meta = (ClampMin = "0.0", ClampMax = "2.0"))
    float PanicSpiralMultiplier = 0.85f;

    UFUNCTION(BlueprintCallable, Category = "Horror Sanity|Math")
    void RestoreSanity(float Amount);

    UFUNCTION(BlueprintPure, Category = "Horror Sanity|Math")
    float GetSanityRatio() const;

    UFUNCTION(BlueprintPure, Category = "Horror Sanity|Math")
    float GetPanicIntensity() const;

    UFUNCTION(BlueprintPure, Category = "Horror Sanity|Math")
    float GetHallucinationPulse() const;

    UFUNCTION(BlueprintPure, Category = "Horror Sanity|Math")
    float GetHeartbeatBPM() const;

private:
    float ElapsedTime = 0.0f;
    bool bHasLoggedCriticalWarning = false;
};
