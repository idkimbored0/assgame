#include "KeyLockComponent.h"
#include "DoorComponent.h"
#include "Engine/Engine.h"

UKeyLockComponent::UKeyLockComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bIsLocked = true;
}

void UKeyLockComponent::BeginPlay()
{
	Super::BeginPlay();
}

bool UKeyLockComponent::HasAllRequiredKeys(const TArray<FString>& PlayerInventory) const
{
	if (!RequiredKeyID.IsEmpty() && !PlayerInventory.Contains(RequiredKeyID))
	{
		return false;
	}

	for (int32 i = 0; i < AdditionalRequiredKeyIDs.Num(); ++i)
	{
		const FString& ExtraKey = AdditionalRequiredKeyIDs[i];
		if (!ExtraKey.IsEmpty() && !PlayerInventory.Contains(ExtraKey))
		{
			return false;
		}
	}

	return true;
}

bool UKeyLockComponent::TryUnlock(const TArray<FString>& PlayerInventory)
{
	if (!bIsLocked)
	{
		ApplyUnlockToOwnerDoor();
		return true;
	}

	if (HasAllRequiredKeys(PlayerInventory))
	{
		bIsLocked = false;
		ApplyUnlockToOwnerDoor();
		return true;
	}

	ShowMissingKeyWarning(GetKeyCompletionRatio(PlayerInventory));
	return false;
}

bool UKeyLockComponent::TryUnlockFromTransform(const TArray<FString>& PlayerInventory, const FVector& PlayerViewLocation, const FVector& PlayerViewForward)
{
	AActor* OwnerActor = GetOwner();
	if (!IsValid(OwnerActor))
	{
		return false;
	}

	const FVector ToLock = OwnerActor->GetActorLocation() - PlayerViewLocation;
	const float DistanceSquared = ToLock.SizeSquared();
	if (DistanceSquared > MaxInteractDistance * MaxInteractDistance)
	{
		return false;
	}

	const FVector ForwardUnit = PlayerViewForward.GetSafeNormal();
	const FVector ToLockUnit = ToLock.GetSafeNormal();
	const float ViewDot = FVector::DotProduct(ForwardUnit, ToLockUnit);
	const float MinCosine = FMath::Cos(FMath::DegreesToRadians(MaxInteractAngleDegrees));

	if (ViewDot < MinCosine)
	{
		return false;
	}

	return TryUnlock(PlayerInventory);
}

bool UKeyLockComponent::IsLocked() const
{
	return bIsLocked;
}

FString UKeyLockComponent::GetRequiredKeyID() const
{
	return RequiredKeyID;
}

float UKeyLockComponent::GetKeyCompletionRatio(const TArray<FString>& PlayerInventory) const
{
	int32 TotalRequired = 0;
	int32 MatchedCount = 0;

	if (!RequiredKeyID.IsEmpty())
	{
		TotalRequired++;
		if (PlayerInventory.Contains(RequiredKeyID))
		{
			MatchedCount++;
		}
	}

	for (int32 i = 0; i < AdditionalRequiredKeyIDs.Num(); ++i)
	{
		const FString& ExtraKey = AdditionalRequiredKeyIDs[i];
		if (!ExtraKey.IsEmpty())
		{
			TotalRequired++;
			if (PlayerInventory.Contains(ExtraKey))
			{
				MatchedCount++;
			}
		}
	}

	if (TotalRequired <= 0)
	{
		return 1.0f;
	}

	return FMath::Clamp(static_cast<float>(MatchedCount) / static_cast<float>(TotalRequired), 0.0f, 1.0f);
}

float UKeyLockComponent::GetProximityLockPulse(const FVector& PlayerLocation, float ElapsedTime) const
{
	AActor* OwnerActor = GetOwner();
	if (!IsValid(OwnerActor) || !bIsLocked)
	{
		return 0.0f;
	}

	const float Distance = FVector::Dist(OwnerActor->GetActorLocation(), PlayerLocation);
	const float MaxRadius = FMath::Max(MaxInteractDistance * 3.0f, 1.0f);
	const float ProximityRatio = 1.0f - FMath::Clamp(Distance / MaxRadius, 0.0f, 1.0f);

	const float QuadraticFalloff = ProximityRatio * ProximityRatio;
	const float PulseWave = 0.5f + (0.5f * FMath::Sin(ElapsedTime * 6.0f));

	return QuadraticFalloff * PulseWave;
}

int32 UKeyLockComponent::ComputeKeySignatureChecksum() const
{
	int32 WeightedSum = 0;
	for (int32 i = 0; i < RequiredKeyID.Len(); ++i)
	{
		const int32 CharCode = static_cast<int32>(RequiredKeyID[i]);
		WeightedSum += CharCode * (i + 1);
	}

	for (int32 k = 0; k < AdditionalRequiredKeyIDs.Num(); ++k)
	{
		const FString& ExtraKey = AdditionalRequiredKeyIDs[k];
		for (int32 i = 0; i < ExtraKey.Len(); ++i)
		{
			const int32 CharCode = static_cast<int32>(ExtraKey[i]);
			WeightedSum += CharCode * (i + 1) * (k + 2);
		}
	}

	return WeightedSum % 9973;
}

void UKeyLockComponent::ApplyUnlockToOwnerDoor()
{
	AActor* OwnerActor = GetOwner();
	if (!IsValid(OwnerActor))
	{
		return;
	}

	ADoorComponent* OwnerDoor = Cast<ADoorComponent>(OwnerActor);
	if (!IsValid(OwnerDoor))
	{
		return;
	}

	OwnerDoor->bIsLocked = false;
	OwnerDoor->OpenDoor();
}

void UKeyLockComponent::ShowMissingKeyWarning(float CompletionRatio) const
{
	if (GEngine == nullptr)
	{
		return;
	}

	const int32 Percent = FMath::RoundToInt(CompletionRatio * 100.0f);
	const FString WarningMessage = FString::Printf(TEXT("Missing key: %s (%d%% unlocked)"), *RequiredKeyID, Percent);
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, WarningMessage);
}
