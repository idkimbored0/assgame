#include "InventoryComponent.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UInventoryComponent::AddItem(const FString& ItemID, float Weight)
{
	if (ItemID.IsEmpty() || Items.Num() >= MaxSlots)
	{
		return false;
	}

	const float SafeWeight = FMath::Max(Weight, 0.0f);
	if (GetTotalWeight() + SafeWeight > MaxCarryWeight)
	{
		return false;
	}

	Items.Add(ItemID);
	ItemWeights.Add(SafeWeight);
	return true;
}

bool UInventoryComponent::RemoveItem(const FString& ItemID)
{
	const int32 FoundIndex = Items.IndexOfByKey(ItemID);
	if (FoundIndex == INDEX_NONE)
	{
		return false;
	}

	Items.RemoveAt(FoundIndex);
	if (ItemWeights.IsValidIndex(FoundIndex))
	{
		ItemWeights.RemoveAt(FoundIndex);
	}
	return true;
}

bool UInventoryComponent::HasItem(const FString& ItemID) const
{
	return Items.Contains(ItemID);
}

const TArray<FString>& UInventoryComponent::GetInventoryItems() const
{
	return Items;
}

float UInventoryComponent::GetTotalWeight() const
{
	float Sum = 0.0f;
	for (int32 i = 0; i < ItemWeights.Num(); ++i)
	{
		Sum += ItemWeights[i];
	}
	return Sum;
}

float UInventoryComponent::GetEncumbranceRatio() const
{
	if (MaxCarryWeight <= 0.0f)
	{
		return 0.0f;
	}
	return FMath::Clamp(GetTotalWeight() / MaxCarryWeight, 0.0f, 1.0f);
}

float UInventoryComponent::CalculateMovementSpeedMultiplier() const
{
	const float WeightRatio = GetEncumbranceRatio();
	const float SlotRatio = FMath::Clamp(static_cast<float>(Items.Num()) / FMath::Max(MaxSlots, 1), 0.0f, 1.0f);

	const float CombinedLoad = (0.75f * WeightRatio) + (0.25f * SlotRatio);
	const float QuadraticPenalty = CombinedLoad * CombinedLoad;

	return FMath::Lerp(1.0f, MinSpeedMultiplier, QuadraticPenalty);
}

int32 UInventoryComponent::FindClosestLocationIndex(const FVector& OriginLocation, const TArray<FVector>& CandidateLocations) const
{
	int32 BestIndex = INDEX_NONE;
	float LowestDistanceSquared = FLT_MAX;

	for (int32 i = 0; i < CandidateLocations.Num(); ++i)
	{
		const float Dx = CandidateLocations[i].X - OriginLocation.X;
		const float Dy = CandidateLocations[i].Y - OriginLocation.Y;
		const float Dz = CandidateLocations[i].Z - OriginLocation.Z;
		const float DistSq = (Dx * Dx) + (Dy * Dy) + (Dz * Dz);

		if (DistSq < LowestDistanceSquared)
		{
			LowestDistanceSquared = DistSq;
			BestIndex = i;
		}
	}

	return BestIndex;
}
