#include "FlashlightComponent.h"
#include "Engine/Engine.h"

UFlashlightComponent::UFlashlightComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	FlashlightBeam = CreateDefaultSubobject<USpotLightComponent>(TEXT("FlashlightBeam"));
	FlashlightBeam->SetupAttachment(this);
	FlashlightBeam->Intensity = MaxBeamIntensity;
	FlashlightBeam->InnerConeAngle = 12.0f;
	FlashlightBeam->OuterConeAngle = 28.0f;
	FlashlightBeam->AttenuationRadius = 1800.0f;
	FlashlightBeam->SetVisibility(false);
	FlashlightBeam->SetActive(false);
	bIsOn = false;
	CurrentBattery = MaxBattery;
}

void UFlashlightComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentBattery = FMath::Max(MaxBattery, 0.0f);
	bHasShownLowBatteryWarning = false;
	ElapsedTime = 0.0f;
	if (FlashlightBeam != nullptr)
	{
		BaseBeamRotation = FlashlightBeam->GetRelativeRotation();
	}
	ApplyBeamEnabledState();
}

void UFlashlightComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	DrainBattery(DeltaTime);
	UpdateBeamMath(DeltaTime);
}

void UFlashlightComponent::ToggleFlashlight()
{
	if (bIsOn)
	{
		bIsOn = false;
		ApplyBeamEnabledState();
		return;
	}

	if (CurrentBattery <= 0.0f)
	{
		ShowBatteryWarning(TEXT("Flashlight battery is empty!"), FColor::Red);
		return;
	}

	bIsOn = true;
	ApplyBeamEnabledState();
}

void UFlashlightComponent::RechargeBattery(float Amount)
{
	const float SafeMax = FMath::Max(MaxBattery, 0.0f);
	CurrentBattery = FMath::Clamp(CurrentBattery + FMath::Max(Amount, 0.0f), 0.0f, SafeMax);

	const float WarningThreshold = SafeMax * (LowBatteryWarningPercent / 100.0f);
	if (CurrentBattery > WarningThreshold)
	{
		bHasShownLowBatteryWarning = false;
	}
}

bool UFlashlightComponent::IsFlashlightOn() const
{
	return bIsOn;
}

float UFlashlightComponent::GetCurrentBattery() const
{
	return CurrentBattery;
}

float UFlashlightComponent::GetBatteryRatio() const
{
	if (MaxBattery <= 0.0f)
	{
		return 0.0f;
	}
	return FMath::Clamp(CurrentBattery / MaxBattery, 0.0f, 1.0f);
}

void UFlashlightComponent::ApplyBeamEnabledState()
{
	if (FlashlightBeam == nullptr)
	{
		return;
	}

	const bool bShouldEnable = bIsOn && CurrentBattery > 0.0f;
	FlashlightBeam->SetVisibility(bShouldEnable);
	FlashlightBeam->SetActive(bShouldEnable);
}

void UFlashlightComponent::DrainBattery(float DeltaTime)
{
	if (!bIsOn)
	{
		return;
	}

	const float SafeDrainRate = FMath::Max(BatteryDrainRate, 0.0f);
	CurrentBattery = FMath::Max(CurrentBattery - SafeDrainRate * DeltaTime, 0.0f);

	const float WarningThreshold = FMath::Max(MaxBattery, 0.0f) * (LowBatteryWarningPercent / 100.0f);
	if (!bHasShownLowBatteryWarning && CurrentBattery > 0.0f && CurrentBattery <= WarningThreshold)
	{
		ShowBatteryWarning(FString::Printf(TEXT("Flashlight battery low: %.0f%%"), GetBatteryRatio() * 100.0f), FColor::Yellow);
		bHasShownLowBatteryWarning = true;
	}
	if (CurrentBattery <= 0.0f && bIsOn)
	{
		bIsOn = false;
		bHasShownLowBatteryWarning = false;
		ApplyBeamEnabledState();
		ShowBatteryWarning(TEXT("Flashlight battery depleted!"), FColor::Red);
	}
}

void UFlashlightComponent::UpdateBeamMath(float DeltaTime)
{
	if (!bIsOn || FlashlightBeam == nullptr)
	{
		return;
	}

	ElapsedTime += DeltaTime;

	const float Ratio = GetBatteryRatio();
	const float CurvedRatio = Ratio * Ratio;
	float ComputedIntensity = FMath::Lerp(MinBeamIntensity, MaxBeamIntensity, CurvedRatio);

	const float LowRatio = FMath::Clamp(LowBatteryWarningPercent / 100.0f, 0.01f, 1.0f);
	if (Ratio <= LowRatio)
	{
		const float WaveA = FMath::Sin(ElapsedTime * 27.0f);
		const float WaveB = FMath::Sin(ElapsedTime * 43.0f);
		const float CombinedWave = 0.5f + 0.25f * (WaveA + WaveB);
		ComputedIntensity *= FMath::Lerp(0.35f, 1.0f, CombinedWave);
	}

	FlashlightBeam->SetIntensity(ComputedIntensity);

	const float PitchSway = SwayAmplitudeDegrees * FMath::Sin(ElapsedTime * SwayFrequency);
	const float YawSway = (SwayAmplitudeDegrees * 0.7f) * FMath::Cos(ElapsedTime * SwayFrequency * 0.5f);
	FlashlightBeam->SetRelativeRotation(BaseBeamRotation + FRotator(PitchSway, YawSway, 0.0f));
}

void UFlashlightComponent::ShowBatteryWarning(const FString& Message, const FColor& Color)
{
	if (GEngine == nullptr)
	{
		return;
	}

	GEngine->AddOnScreenDebugMessage(-1, 2.0f, Color, Message);
}
