#include "SafeBoxActor.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "InventoryComponent.h"

ASafeBoxActor::ASafeBoxActor()
{
    PrimaryActorTick.bCanEverTick = true;

    BaseBoxMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseBoxMesh"));
    RootComponent = BaseBoxMesh;

    LidMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LidMesh"));
    LidMesh->SetupAttachment(BaseBoxMesh);

    RequiredToolName = TEXT("Crowbar");
    InsideRewardItemClass = nullptr;
}

void ASafeBoxActor::BeginPlay()
{
    Super::BeginPlay();
    if (IsValid(LidMesh))
    {
        ClosedLidRotation = LidMesh->GetRelativeRotation();
    }
}

bool ASafeBoxActor::IsPlayerInFrontCone(const AActor* PlayerActor) const
{
    if (!IsValid(PlayerActor))
    {
        return false;
    }

    const FVector ToPlayer = PlayerActor->GetActorLocation() - GetActorLocation();
    if (ToPlayer.SizeSquared() > MaxInteractDistance * MaxInteractDistance)
    {
        return false;
    }

    const FVector BoxForward = GetActorForwardVector().GetSafeNormal();
    const FVector ToPlayerUnit = ToPlayer.GetSafeNormal();
    const float Dot = FVector::DotProduct(BoxForward, ToPlayerUnit);

    const float HalfConeRadians = FMath::DegreesToRadians(FrontFacingConeDegrees * 0.5f);
    return Dot >= FMath::Cos(HalfConeRadians);
}

FVector ASafeBoxActor::EvaluateParabolicRewardArc(float Alpha) const
{
    const float ClampedAlpha = FMath::Clamp(Alpha, 0.0f, 1.0f);
    const FVector FlatLerp = FMath::Lerp(RewardStartPos, RewardEndPos, ClampedAlpha);

    const float ParabolaHeight = 4.0f * RewardPopHeight * ClampedAlpha * (1.0f - ClampedAlpha);
    return FlatLerp + FVector(0.0f, 0.0f, ParabolaHeight);
}

void ASafeBoxActor::InteractWithContainer(AActor* InstigatingPlayer)
{
    if (!IsValid(InstigatingPlayer) || bIsOpened)
    {
        return;
    }

    if (!IsPlayerInFrontCone(InstigatingPlayer))
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Move in front of the safe box to pry it open."));
        }
        return;
    }

    bool bHasTool = RequiredToolName.IsEmpty();
    if (!bHasTool)
    {
        if (UInventoryComponent* Inventory = InstigatingPlayer->FindComponentByClass<UInventoryComponent>())
        {
            bHasTool = Inventory->HasItem(RequiredToolName);
        }
    }

    if (!bHasTool)
    {
        PryShakeTimer = 0.0f;
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, FString::Printf(TEXT("Locked! Requires tool: %s"), *RequiredToolName));
        }
        return;
    }

    bIsOpened = true;
    bIsAnimatingOpen = true;
    OpenElapsedTime = 0.0f;

    UE_LOG(LogTemp, Warning, TEXT("Container pried open with %s!"), *RequiredToolName);

    if (InsideRewardItemClass && IsValid(GetWorld()))
    {
        RewardStartPos = GetActorLocation() + FVector(0.0f, 0.0f, 15.0f);
        RewardEndPos = GetActorLocation() + (GetActorForwardVector().GetSafeNormal() * RewardForwardOffset) + FVector(0.0f, 0.0f, 35.0f);

        SpawnedRewardActor = GetWorld()->SpawnActor<AActor>(InsideRewardItemClass, RewardStartPos, GetActorRotation());
        InsideRewardItemClass = nullptr;
    }
}

void ASafeBoxActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (PryShakeTimer >= 0.0f && IsValid(BaseBoxMesh))
    {
        PryShakeTimer += DeltaTime;
        const float ShrinkFactor = FMath::Max(1.0f - (PryShakeTimer / 0.35f), 0.0f);
        const float ShakeYaw = 3.0f * ShrinkFactor * FMath::Sin(PryShakeTimer * 55.0f);
        BaseBoxMesh->SetRelativeRotation(FRotator(0.0f, ShakeYaw, 0.0f));

        if (ShrinkFactor <= 0.0f)
        {
            PryShakeTimer = -1.0f;
            BaseBoxMesh->SetRelativeRotation(FRotator::ZeroRotator);
        }
    }

    if (!bIsAnimatingOpen)
    {
        return;
    }

    OpenElapsedTime += DeltaTime;
    const float SafeDuration = FMath::Max(LidOpenDuration, 0.05f);
    const float Alpha = FMath::Clamp(OpenElapsedTime / SafeDuration, 0.0f, 1.0f);

    const float Inv = 1.0f - Alpha;
    const float CubicEaseOut = 1.0f - (Inv * Inv * Inv);

    if (IsValid(LidMesh))
    {
        LidMesh->SetRelativeRotation(ClosedLidRotation + FRotator(-LidOpenAngle * CubicEaseOut, 0.0f, 0.0f));
    }

    if (IsValid(SpawnedRewardActor))
    {
        SpawnedRewardActor->SetActorLocation(EvaluateParabolicRewardArc(Alpha));
    }

    if (Alpha >= 1.0f)
    {
        bIsAnimatingOpen = false;
    }
}
