#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

UCLASS(ClassGroup=(Horror), meta=(BlueprintSpawnableComponent))
class LAINO_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Inventory", meta = (ClampMin = "1"))
	int32 MaxSlots = 8;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Inventory", meta = (ClampMin = "1.0"))
	float MaxCarryWeight = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror Inventory|Math Curves", meta = (ClampMin = "0.1", ClampMax = "1.0"))
	float MinSpeedMultiplier = 0.55f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Inventory")
	TArray<FString> Items;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror Inventory")
	TArray<float> ItemWeights;

	UFUNCTION(BlueprintCallable, Category = "Horror Inventory")
	bool AddItem(const FString& ItemID, float Weight = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Horror Inventory")
	bool RemoveItem(const FString& ItemID);

	UFUNCTION(BlueprintPure, Category = "Horror Inventory")
	bool HasItem(const FString& ItemID) const;

	UFUNCTION(BlueprintPure, Category = "Horror Inventory")
	const TArray<FString>& GetInventoryItems() const;

	UFUNCTION(BlueprintPure, Category = "Horror Inventory|Math")
	float GetTotalWeight() const;

	UFUNCTION(BlueprintPure, Category = "Horror Inventory|Math")
	float GetEncumbranceRatio() const;

	UFUNCTION(BlueprintPure, Category = "Horror Inventory|Math")
	float CalculateMovementSpeedMultiplier() const;

	UFUNCTION(BlueprintPure, Category = "Horror Inventory|Math")
	int32 FindClosestLocationIndex(const FVector& OriginLocation, const TArray<FVector>& CandidateLocations) const;
};
