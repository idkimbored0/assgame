#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "JumpscareTrigger.generated.h"

UCLASS()
class LAINO_API AJumpscareTrigger : public AActor
{
	GENERATED_BODY()

public:
	AJumpscareTrigger();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Horror Jumpscare")
	UBoxComponent* TriggerVolume;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare")
	AActor* ActorToActivate = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare")
	USoundBase* JumpscareSound = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare", meta=(ClampMin="0.0"))
	float DisplayDuration = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare")
	bool bHasTriggered = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare|Math Curves")
	bool bRequirePlayerFacing = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare|Math Curves", meta=(ClampMin="10.0", ClampMax="180.0"))
	float MaxTriggerViewAngle = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare|Math Curves", meta=(ClampMin="0.0"))
	float LungeDistance = 180.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare|Math Curves", meta=(ClampMin="0.05"))
	float LungeDuration = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Jumpscare|Math Curves", meta=(ClampMin="0.0"))
	float ShakeAmplitude = 8.0f;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void EndJumpscare();

protected:
	virtual void BeginPlay() override;

	bool IsPlayerLookingAtScare(const APawn* PlayerPawn) const;

	FTimerHandle JumpscareTimerHandle;
	FVector ScareStartLocation = FVector::ZeroVector;
	FVector ScareTargetLocation = FVector::ZeroVector;
	float ScareElapsedTime = 0.0f;
	bool bIsAnimatingScare = false;
};
