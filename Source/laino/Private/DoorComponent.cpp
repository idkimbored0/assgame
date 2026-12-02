#include "DoorComponent.h"
#include "Engine/Engine.h"

ADoorComponent::ADoorComponent()
{
	PrimaryActorTick.bCanEverTick = true;
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	SetRootComponent(DoorMesh);
	KeyLock = CreateDefaultSubobject<UKeyLockComponent>(TEXT("KeyLock"));
	bIsLocked = true;
}

void ADoorComponent::BeginPlay()
{
	Super::BeginPlay();
	ClosedRotation = DoorMesh->GetRelativeRotation();
	ClosedQuat = ClosedRotation.Quaternion();
	OpenRotation = ClosedRotation + FRotator(0.0f, OpenAngle, 0.0f);
	OpenQuat = OpenRotation.Quaternion();
}

void ADoorComponent::ToggleDoor()
{
	if (bIsLocked)
	{
		RattleElapsedTime = 0.0f;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Door is Locked!"));
		}
		return;
	}

	bIsClosed = !bIsClosed;
	TargetYawOffset = bIsClosed ? 0.0f : (OpenAngle * SwingSign);
}

void ADoorComponent::ToggleDoorDirectional(const FVector& InteractorWorldLocation)
{
	if (bIsLocked)
	{
		RattleElapsedTime = 0.0f;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Door is Locked!"));
		}
		return;
	}

	if (bIsClosed)
	{
		const FVector DoorForward = GetActorForwardVector().GetSafeNormal();
		const FVector ToInteractor = (InteractorWorldLocation - GetActorLocation()).GetSafeNormal();
		const float Dot = FVector::DotProduct(DoorForward, ToInteractor);
		SwingSign = (Dot >= 0.0f) ? -1.0f : 1.0f;
	}

	bIsClosed = !bIsClosed;
	TargetYawOffset = bIsClosed ? 0.0f : (OpenAngle * SwingSign);
}

bool ADoorComponent::TryUnlock(const TArray<FString>& PlayerInventory)
{
	if (!IsValid(KeyLock))
	{
		return false;
	}

	const bool bDidUnlock = KeyLock->TryUnlock(PlayerInventory);
	bIsLocked = KeyLock->IsLocked();
	return bDidUnlock;
}

void ADoorComponent::OpenDoor()
{
	bIsClosed = false;
	TargetYawOffset = OpenAngle * SwingSign;
}

float ADoorComponent::GetKineticEnergy() const
{
	const float AngularVelRad = FMath::DegreesToRadians(CurrentAngularVelocity);
	return 0.5f * AngularVelRad * AngularVelRad;
}

void ADoorComponent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!IsValid(DoorMesh) || DeltaTime <= KINDA_SMALL_NUMBER)
	{
		return;
	}

	const float ClampedDt = FMath::Min(DeltaTime, 0.05f);

	const float Omega = FMath::Sqrt(FMath::Max(SpringStiffness, 0.01f));
	const float Displacement = CurrentYawOffset - TargetYawOffset;
	const float SpringForce = -SpringStiffness * Displacement;
	const float DampingForce = -2.0f * DampingRatio * Omega * CurrentAngularVelocity;
	const float FrictionForce = -HingeFrictionTorque * FMath::Sign(CurrentAngularVelocity) * FMath::Min(FMath::Abs(CurrentAngularVelocity), 1.0f);

	const float AngularAcceleration = SpringForce + DampingForce + FrictionForce;
	CurrentAngularVelocity += AngularAcceleration * ClampedDt;
	CurrentYawOffset += CurrentAngularVelocity * ClampedDt;

	if (FMath::Abs(Displacement) < 0.02f && FMath::Abs(CurrentAngularVelocity) < 0.05f)
	{
		CurrentYawOffset = TargetYawOffset;
		CurrentAngularVelocity = 0.0f;
	}

	float RattleOffset = 0.0f;
	if (RattleElapsedTime >= 0.0f)
	{
		RattleElapsedTime += ClampedDt;
		const float DecayEnvelope = FMath::Exp(-8.5f * RattleElapsedTime);
		RattleOffset = LockedRattleAmplitude * DecayEnvelope * FMath::Sin(LockedRattleFrequency * RattleElapsedTime);

		if (DecayEnvelope < 0.01f)
		{
			RattleElapsedTime = -1.0f;
			RattleOffset = 0.0f;
		}
	}

	const float TotalYawRadians = FMath::DegreesToRadians(CurrentYawOffset + RattleOffset);
	const FQuat DeltaSwingQuat(FVector::UpVector, TotalYawRadians);
	const FQuat ComputedQuat = (ClosedQuat * DeltaSwingQuat).GetNormalized();

	const float Alpha = FMath::Clamp(FMath::Abs(CurrentYawOffset) / FMath::Max(OpenAngle, 1.0f), 0.0f, 1.0f);
	OpenQuat = (ClosedQuat * FQuat(FVector::UpVector, FMath::DegreesToRadians(OpenAngle * SwingSign))).GetNormalized();
	const FQuat BlendedReferenceQuat = FQuat::Slerp(ClosedQuat, OpenQuat, Alpha);

	TargetRotation = BlendedReferenceQuat.Rotator();
	DoorMesh->SetRelativeRotation(ComputedQuat);
}
