#include "JumpscareTrigger.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

AJumpscareTrigger::AJumpscareTrigger()
{
	PrimaryActorTick.bCanEverTick = true;
	TriggerVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerVolume"));
	SetRootComponent(TriggerVolume);
	TriggerVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerVolume->SetGenerateOverlapEvents(true);
	bHasTriggered = false;
}

void AJumpscareTrigger::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(TriggerVolume))
	{
		return;
	}
	TriggerVolume->OnComponentBeginOverlap.AddDynamic(this, &AJumpscareTrigger::OnOverlapBegin);
}

bool AJumpscareTrigger::IsPlayerLookingAtScare(const APawn* PlayerPawn) const
{
	if (!bRequirePlayerFacing || !IsValid(PlayerPawn))
	{
		return true;
	}

	const FVector TargetPos = IsValid(ActorToActivate) ? ActorToActivate->GetActorLocation() : GetActorLocation();
	const FVector LookDirection = PlayerPawn->GetControlRotation().Vector().GetSafeNormal();
	const FVector ToScareDirection = (TargetPos - PlayerPawn->GetActorLocation()).GetSafeNormal();

	const float AlignmentDot = FVector::DotProduct(LookDirection, ToScareDirection);
	const float HalfAngleRad = FMath::DegreesToRadians(MaxTriggerViewAngle * 0.5f);
	const float MinCosine = FMath::Cos(HalfAngleRad);

	return AlignmentDot >= MinCosine;
}

void AJumpscareTrigger::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHasTriggered)
	{
		return;
	}
	if (!IsValid(OtherActor) || OtherActor == this)
	{
		return;
	}
	APawn* OtherPawn = Cast<APawn>(OtherActor);
	if (!IsValid(OtherPawn) || !OtherPawn->IsPlayerControlled())
	{
		return;
	}
	if (!IsPlayerLookingAtScare(OtherPawn))
	{
		return;
	}

	bHasTriggered = true;
	ScareElapsedTime = 0.0f;
	bIsAnimatingScare = true;

	if (IsValid(ActorToActivate))
	{
		ActorToActivate->SetActorHiddenInGame(false);
		ScareStartLocation = ActorToActivate->GetActorLocation();

		const FVector ToPlayerFlat = (OtherPawn->GetActorLocation() - ScareStartLocation).GetSafeNormal2D();
		ScareTargetLocation = ScareStartLocation + (ToPlayerFlat * LungeDistance);
	}

	if (IsValid(JumpscareSound))
	{
		const float DistanceToPlayer = FVector::Dist(GetActorLocation(), OtherPawn->GetActorLocation());
		const float ClampedDist = FMath::Clamp(DistanceToPlayer / 1000.0f, 0.0f, 1.0f);
		const float VolumeScale = FMath::Lerp(1.25f, 0.75f, ClampedDist * ClampedDist);
		const float PitchScale = FMath::FRandRange(0.94f, 1.06f);

		UGameplayStatics::PlaySoundAtLocation(this, JumpscareSound, GetActorLocation(), VolumeScale, PitchScale);
	}

	if (!IsValid(GetWorld()))
	{
		return;
	}
	GetWorldTimerManager().SetTimer(JumpscareTimerHandle, this, &AJumpscareTrigger::EndJumpscare, DisplayDuration, false);
}

void AJumpscareTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsAnimatingScare || !IsValid(ActorToActivate))
	{
		return;
	}

	ScareElapsedTime += DeltaTime;

	const float SafeDuration = FMath::Max(LungeDuration, 0.05f);
	const float Alpha = FMath::Clamp(ScareElapsedTime / SafeDuration, 0.0f, 1.0f);

	const float InverseAlpha = 1.0f - Alpha;
	const float CubicEaseOut = 1.0f - (InverseAlpha * InverseAlpha * InverseAlpha);
	const FVector LungePos = FMath::Lerp(ScareStartLocation, ScareTargetLocation, CubicEaseOut);

	const float TremorSide = ShakeAmplitude * FMath::Sin(ScareElapsedTime * 65.0f);
	const float TremorUp = (ShakeAmplitude * 0.5f) * FMath::Cos(ScareElapsedTime * 48.0f);
	const FVector RightVector = ActorToActivate->GetActorRightVector();
	const FVector UpVector = FVector::UpVector;

	ActorToActivate->SetActorLocation(LungePos + (RightVector * TremorSide) + (UpVector * TremorUp));
}

void AJumpscareTrigger::EndJumpscare()
{
	bIsAnimatingScare = false;
	if (IsValid(ActorToActivate))
	{
		ActorToActivate->Destroy();
		ActorToActivate = nullptr;
	}
	Destroy();
}
