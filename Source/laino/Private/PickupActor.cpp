#include "PickupActor.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "InventoryComponent.h"

APickupActor::APickupActor()
{
	PrimaryActorTick.bCanEverTick = true;
	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	SetRootComponent(PickupMesh);
	PickupMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	PickupMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void APickupActor::BeginPlay()
{
	Super::BeginPlay();
	if (IsValid(PickupMesh))
	{
		InitialRelativeLocation = PickupMesh->GetRelativeLocation();
		InitialRelativeScale = PickupMesh->GetRelativeScale3D();
	}
	ElapsedTime = FMath::FRandRange(0.0f, TWO_PI);
}

void APickupActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsValid(PickupMesh))
	{
		return;
	}

	ElapsedTime += DeltaTime;

	const float VerticalOffset = BobAmplitude * FMath::Sin(ElapsedTime * BobFrequency);
	PickupMesh->SetRelativeLocation(InitialRelativeLocation + FVector(0.0f, 0.0f, VerticalOffset));

	const float WrappedYaw = FMath::Fmod(ElapsedTime * SpinDegreesPerSecond, 360.0f);
	PickupMesh->SetRelativeRotation(FRotator(0.0f, WrappedYaw, 0.0f));

	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		const float ScaleFactor = GetHighlightScaleForDistance(PlayerPawn->GetActorLocation());
		PickupMesh->SetRelativeScale3D(InitialRelativeScale * ScaleFactor);
	}
}

float APickupActor::GetHighlightScaleForDistance(const FVector& ObserverLocation) const
{
	const float Distance = FVector::Dist(GetActorLocation(), ObserverLocation);
	const float DetectionRadius = FMath::Max(MaxPickupDistance * 2.5f, 1.0f);
	const float ProximityRatio = 1.0f - FMath::Clamp(Distance / DetectionRadius, 0.0f, 1.0f);

	const float SmoothQuadratic = ProximityRatio * ProximityRatio;
	return FMath::Lerp(1.0f, 1.18f, SmoothQuadratic);
}

bool APickupActor::TryInteractWithPlayer(AActor* InteractorActor, const FVector& ViewLocation, const FVector& ViewForward)
{
	if (!IsValid(InteractorActor))
	{
		return false;
	}

	const FVector ToItem = GetActorLocation() - ViewLocation;
	const float DistanceSquared = ToItem.SizeSquared();
	if (DistanceSquared > MaxPickupDistance * MaxPickupDistance)
	{
		return false;
	}

	const FVector ForwardUnit = ViewForward.GetSafeNormal();
	const FVector ToItemUnit = ToItem.GetSafeNormal();
	const float LookDot = FVector::DotProduct(ForwardUnit, ToItemUnit);
	const float MinCosine = FMath::Cos(FMath::DegreesToRadians(MaxLookAngleDegrees));

	if (LookDot < MinCosine)
	{
		return false;
	}

	if (UInventoryComponent* Inventory = InteractorActor->FindComponentByClass<UInventoryComponent>())
	{
		if (!Inventory->AddItem(ItemName, ItemWeight))
		{
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Inventory full or too heavy!"));
			}
			return false;
		}
	}

	Interact();
	return true;
}

void APickupActor::Interact()
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Picked up %s!"), *ItemName));
	}

	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
	}

	Destroy();
}
