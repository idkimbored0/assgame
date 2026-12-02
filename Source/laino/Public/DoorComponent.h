#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "KeyLockComponent.h"
#include "DoorComponent.generated.h"

UCLASS()
class LAINO_API ADoorComponent : public AActor
{
	GENERATED_BODY()

public:
	ADoorComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Horror Door")
	UStaticMeshComponent* DoorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door")
	bool bIsClosed = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Horror Door")
	UKeyLockComponent* KeyLock;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door")
	bool bIsLocked = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door")
	float OpenAngle = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door|Physics Math")
	float SpringStiffness = 18.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door|Physics Math")
	float DampingRatio = 0.72f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door|Physics Math")
	float HingeFrictionTorque = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door|Physics Math")
	float LockedRattleAmplitude = 3.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Door|Physics Math")
	float LockedRattleFrequency = 42.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Horror Door")
	FRotator TargetRotation = FRotator::ZeroRotator;

	UFUNCTION(BlueprintCallable, Category="Horror Door")
	void ToggleDoor();

	UFUNCTION(BlueprintCallable, Category="Horror Door")
	void ToggleDoorDirectional(const FVector& InteractorWorldLocation);

	UFUNCTION(BlueprintCallable, Category="Horror Door")
	bool TryUnlock(const TArray<FString>& PlayerInventory);

	UFUNCTION(BlueprintCallable, Category="Horror Door")
	void OpenDoor();

	UFUNCTION(BlueprintPure, Category="Horror Door|Physics Math")
	float GetAngularVelocity() const { return CurrentAngularVelocity; }

	UFUNCTION(BlueprintPure, Category="Horror Door|Physics Math")
	float GetKineticEnergy() const;

protected:
	virtual void BeginPlay() override;

	FQuat ClosedQuat = FQuat::Identity;
	FQuat OpenQuat = FQuat::Identity;
	FRotator ClosedRotation = FRotator::ZeroRotator;
	FRotator OpenRotation = FRotator::ZeroRotator;

	float CurrentYawOffset = 0.0f;
	float TargetYawOffset = 0.0f;
	float CurrentAngularVelocity = 0.0f;
	float SwingSign = 1.0f;
	float RattleElapsedTime = -1.0f;

public:
	virtual void Tick(float DeltaTime) override;
};
