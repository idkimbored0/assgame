#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HorrorEnemyCharacter.generated.h"

UCLASS()
class LAINO_API AHorrorEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AHorrorEnemyCharacter();

protected:
    virtual void BeginPlay() override;

public:    
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror AI")
    float InvestigationSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror AI")
    float HuntingSprintSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror AI")
    float LightDetectionRadius;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror AI")
    float VisualSightDistance;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror AI|Math Cone", meta = (ClampMin = "10.0", ClampMax = "180.0"))
    float FieldOfViewDegrees = 95.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror AI|Math Cone", meta = (ClampMin = "0.0"))
    float PeripheralRadius = 250.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror AI|Math Cone", meta = (ClampMin = "0.0"))
    float StalkPulseAmplitude = 60.0f;

protected:
    bool bIsHuntingPlayer;
    bool bInvestigatingLight;

    FVector LastKnownLightLocation;
    float HuntElapsedTime = 0.0f;

    void ProcessSensoryOverhaul(float DeltaTime);
    bool IsTargetInsideVisionCone(const FVector& TargetLocation) const;
};
