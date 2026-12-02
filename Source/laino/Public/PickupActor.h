#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "PickupActor.generated.h"

class USoundBase;

UCLASS()
class LAINO_API APickupActor : public AActor
{
	GENERATED_BODY()

public:
	APickupActor();

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pickup")
	UStaticMeshComponent* PickupMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup")
	FString ItemName = TEXT("DefaultItem");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup")
	FString ItemType = TEXT("Key");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup")
	USoundBase* PickupSound = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup|Math", meta=(ClampMin="0.0"))
	float ItemWeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup|Math", meta=(ClampMin="0.0"))
	float BobAmplitude = 6.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup|Math", meta=(ClampMin="0.0"))
	float BobFrequency = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup|Math")
	float SpinDegreesPerSecond = 45.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup|Math", meta=(ClampMin="10.0"))
	float MaxPickupDistance = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pickup|Math", meta=(ClampMin="5.0", ClampMax="180.0"))
	float MaxLookAngleDegrees = 45.0f;

	UFUNCTION(BlueprintCallable, Category="Pickup")
	void Interact();

	UFUNCTION(BlueprintCallable, Category="Pickup|Math")
	bool TryInteractWithPlayer(AActor* InteractorActor, const FVector& ViewLocation, const FVector& ViewForward);

	UFUNCTION(BlueprintPure, Category="Pickup|Math")
	float GetHighlightScaleForDistance(const FVector& ObserverLocation) const;

protected:
	virtual void BeginPlay() override;

	FVector InitialRelativeLocation = FVector::ZeroVector;
	FVector InitialRelativeScale = FVector::OneVector;
	float ElapsedTime = 0.0f;
};
