#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "Components/SpotLightComponent.h"
#include "FlashlightComponent.generated.h"

UCLASS(ClassGroup=(Horror), meta=(BlueprintSpawnableComponent))
class LAINO_API UFlashlightComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UFlashlightComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Horror Flashlight")
	USpotLightComponent* FlashlightBeam;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight")
	bool bIsOn = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight", meta=(ClampMin="0.0"))
	float MaxBattery = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Horror Flashlight")
	float CurrentBattery = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight", meta=(ClampMin="0.0"))
	float BatteryDrainRate = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight", meta=(ClampMin="0.0", ClampMax="100.0"))
	float LowBatteryWarningPercent = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight|Math Curves", meta=(ClampMin="0.0"))
	float MaxBeamIntensity = 8000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight|Math Curves", meta=(ClampMin="0.0"))
	float MinBeamIntensity = 1200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight|Math Curves", meta=(ClampMin="0.0"))
	float SwayAmplitudeDegrees = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Horror Flashlight|Math Curves", meta=(ClampMin="0.0"))
	float SwayFrequency = 2.5f;

	UFUNCTION(BlueprintCallable, Category="Horror Flashlight")
	void ToggleFlashlight();

	UFUNCTION(BlueprintCallable, Category="Horror Flashlight")
	void RechargeBattery(float Amount);

	UFUNCTION(BlueprintPure, Category="Horror Flashlight")
	bool IsFlashlightOn() const;

	UFUNCTION(BlueprintPure, Category="Horror Flashlight")
	float GetCurrentBattery() const;

	UFUNCTION(BlueprintPure, Category="Horror Flashlight")
	float GetBatteryRatio() const;

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void ApplyBeamEnabledState();
	void DrainBattery(float DeltaTime);
	void UpdateBeamMath(float DeltaTime);
	void ShowBatteryWarning(const FString& Message, const FColor& Color);

	bool bHasShownLowBatteryWarning = false;
	float ElapsedTime = 0.0f;
	FRotator BaseBeamRotation = FRotator::ZeroRotator;
};
