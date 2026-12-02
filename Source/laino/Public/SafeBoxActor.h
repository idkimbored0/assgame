#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "SafeBoxActor.generated.h"

UCLASS()
class LAINO_API ASafeBoxActor : public AActor
{
    GENERATED_BODY()
    
public:    
    ASafeBoxActor();

    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Container")
    UStaticMeshComponent* BaseBoxMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Container")
    UStaticMeshComponent* LidMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container")
    FString RequiredToolName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container")
    UClass* InsideRewardItemClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container|Math", meta = (ClampMin = "10.0"))
    float MaxInteractDistance = 220.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container|Math", meta = (ClampMin = "10.0", ClampMax = "180.0"))
    float FrontFacingConeDegrees = 110.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container|Math")
    float LidOpenAngle = 105.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container|Math", meta = (ClampMin = "0.05"))
    float LidOpenDuration = 0.55f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container|Math", meta = (ClampMin = "0.0"))
    float RewardPopHeight = 65.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Container|Math", meta = (ClampMin = "0.0"))
    float RewardForwardOffset = 45.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Container")
    bool bIsOpened = false;

    UFUNCTION(BlueprintCallable, Category = "Horror Container")
    void InteractWithContainer(AActor* InstigatingPlayer);

    UFUNCTION(BlueprintPure, Category = "Horror Container|Math")
    bool IsPlayerInFrontCone(const AActor* PlayerActor) const;

    UFUNCTION(BlueprintPure, Category = "Horror Container|Math")
    FVector EvaluateParabolicRewardArc(float Alpha) const;

protected:
    virtual void BeginPlay() override;

private:
    FRotator ClosedLidRotation = FRotator::ZeroRotator;
    AActor* SpawnedRewardActor = nullptr;
    FVector RewardStartPos = FVector::ZeroVector;
    FVector RewardEndPos = FVector::ZeroVector;

    float OpenElapsedTime = 0.0f;
    float PryShakeTimer = -1.0f;
    bool bIsAnimatingOpen = false;
};
