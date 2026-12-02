#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KeyLockComponent.generated.h"

class ADoorComponent;

UCLASS(ClassGroup=(Horror), meta=(BlueprintSpawnableComponent))
class LAINO_API UKeyLockComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UKeyLockComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Key Lock")
	FString RequiredKeyID = TEXT("BasementKey");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Key Lock")
	TArray<FString> AdditionalRequiredKeyIDs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Key Lock")
	bool bIsLocked = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Key Lock|Math", meta=(ClampMin="10.0"))
	float MaxInteractDistance = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Key Lock|Math", meta=(ClampMin="5.0", ClampMax="180.0"))
	float MaxInteractAngleDegrees = 55.0f;

	UFUNCTION(BlueprintCallable, Category="Horror Key Lock")
	bool TryUnlock(const TArray<FString>& PlayerInventory);

	UFUNCTION(BlueprintCallable, Category="Horror Key Lock|Math")
	bool TryUnlockFromTransform(const TArray<FString>& PlayerInventory, const FVector& PlayerViewLocation, const FVector& PlayerViewForward);

	UFUNCTION(BlueprintPure, Category="Horror Key Lock")
	bool IsLocked() const;

	UFUNCTION(BlueprintPure, Category="Horror Key Lock")
	FString GetRequiredKeyID() const;

	UFUNCTION(BlueprintPure, Category="Horror Key Lock|Math")
	float GetKeyCompletionRatio(const TArray<FString>& PlayerInventory) const;

	UFUNCTION(BlueprintPure, Category="Horror Key Lock|Math")
	float GetProximityLockPulse(const FVector& PlayerLocation, float ElapsedTime) const;

	UFUNCTION(BlueprintPure, Category="Horror Key Lock|Math")
	int32 ComputeKeySignatureChecksum() const;

protected:
	virtual void BeginPlay() override;

	bool HasAllRequiredKeys(const TArray<FString>& PlayerInventory) const;
	void ApplyUnlockToOwnerDoor();
	void ShowMissingKeyWarning(float CompletionRatio) const;
};
