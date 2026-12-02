#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "SurveillanceCameraActor.generated.h"

UCLASS()
class LAINO_API ASurveillanceCameraActor : public AActor
{
    GENERATED_BODY()
    
public:    
    ASurveillanceCameraActor();

protected:
    virtual void BeginPlay() override;

public:    
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Camera")
    UStaticMeshComponent* BaseMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Camera")
    UStaticMeshComponent* TrackingLensMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Camera|Math", meta = (ClampMin = "100.0"))
    float DetectionRadius = 1500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Camera|Math", meta = (ClampMin = "10.0", ClampMax = "170.0"))
    float FieldOfViewDegrees = 75.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Camera|Math", meta = (ClampMin = "0.0", ClampMax = "170.0"))
    float PatrolSweepAngle = 55.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Camera|Math", meta = (ClampMin = "0.0"))
    float PatrolSweepFrequency = 1.25f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Camera|Math", meta = (ClampMin = "0.5"))
    float TrackingTurnSpeed = 3.5f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Camera|Math")
    bool bIsPlayerDetected = false;

    UFUNCTION(BlueprintPure, Category = "Horror Camera|Math")
    bool IsTargetInCameraCone(const FVector& TargetLocation) const;

    UFUNCTION(BlueprintPure, Category = "Horror Camera|Math")
    FRotator ComputeTrigLookAtRotation(const FVector& TargetLocation) const;

    UFUNCTION(BlueprintPure, Category = "Horror Camera|Math")
    float GetDetectionConfidence(const FVector& TargetLocation) const;

private:
    FRotator BaseLensRotation = FRotator::ZeroRotator;
    float ElapsedTime = 0.0f;
};
