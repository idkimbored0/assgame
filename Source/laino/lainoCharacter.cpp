// Copyright Epic Games, Inc. All Rights Reserved.

#include "lainoCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "laino.h"
#include "PickupActor.h"
#include "DoorComponent.h"
#include "FlashlightComponent.h"
#include "KeyLockComponent.h"
#include "Engine/World.h"

AlainoCharacter::AlainoCharacter()
{
	PrimaryActorTick.bCanEverTick = true; // Enables per-frame updates, similar to opting into Update() in a C# game component.

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraBaseZ = FirstPersonCameraComponent->GetRelativeLocation().Z; // Saves the initial camera height, like caching a Transform's local Y position in C#.
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; // Overrides the template movement default immediately, like assigning a C# component property in the constructor.
}

void AlainoCharacter::BeginPlay() // Runs once when gameplay begins, like a C# Start method.
{ // Opens initial movement-state setup.
	Super::BeginPlay(); // Preserves the base Actor startup behavior.
	CurrentStamina = FMath::Max(MaxStamina, 0.0f); // Starts stamina at the configured capacity, clamped to a valid nonnegative amount.
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; // Applies the configured walking speed before any sprint input is received.
} // Ends initial movement-state setup.

void AlainoCharacter::Tick(float DeltaTime) // Receives the elapsed frame time, like Unity's Update(float deltaTime).
{ // Opens the per-frame camera-bobbing update.
	Super::Tick(DeltaTime); // Preserves the base Actor and Character frame updates.

	const bool bIsMoving = GetVelocity().SizeSquared2D() > 1.0f; // Detects meaningful horizontal movement, like checking a C# velocity magnitude.
	const bool bIsMovingOnGround = GetCharacterMovement()->IsMovingOnGround() && bIsMoving; // Requires grounded motion for camera bobbing, like checking a C# movement state.
	if (bSprinting && bIsMoving) // Drains stamina while sprint input is active and the character is moving, including in the air.
	{ // Opens sprint stamina processing.
		CurrentStamina = FMath::Max(CurrentStamina - FMath::Max(SprintDrainRate, 0.0f) * DeltaTime, 0.0f); // Applies a time-scaled drain so stamina use is frame-rate independent.
		if (CurrentStamina <= 0.0f) // Detects when the stamina pool is exhausted.
		{ // Opens the exhausted-stamina case.
			bSprinting = false; // Cancels sprint until the sprint input is released and pressed again.
			OnSprintExhausted(); // Lets derived classes update sprint-state UI or events when stamina reaches zero.
		} // Ends the exhausted-stamina case.
	} // Ends sprint stamina processing.
	else // Regenerates stamina whenever sprinting is not actively consuming it.
	{ // Opens stamina regeneration.
		CurrentStamina = FMath::Min(CurrentStamina + FMath::Max(StaminaRegenRate, 0.0f) * DeltaTime, FMath::Max(MaxStamina, 0.0f)); // Restores stamina over elapsed time without exceeding its configured capacity.
	} // Ends stamina regeneration.

	const bool bMovingBackwardOrStrafing = MoveInputForward < -0.1f || FMath::Abs(MoveInputRight) > 0.1f; // Identifies reverse or lateral input, like checking C# movement-axis values.
	const float DirectionalSpeedMultiplier = bMovingBackwardOrStrafing ? 0.75f : 1.0f; // Reduces reverse and strafe speed to 75 percent while preserving forward speed.
	const float DesiredMaxWalkSpeed = (bSprinting ? SprintSpeed : WalkSpeed) * DirectionalSpeedMultiplier; // Selects walking or sprinting speed and applies the direction penalty.
	GetCharacterMovement()->MaxWalkSpeed = FMath::Max(DesiredMaxWalkSpeed, 0.0f); // Updates CharacterMovement's speed cap, like assigning a C# movement property.

	const bool bShouldBob = bEnableHeadBob && bIsMovingOnGround; // Combines the editor toggle with the movement condition.
	if (bShouldBob) // Advances the wave only while bobbing should be active.
	{
		HeadBobTime += DeltaTime * BobSpeed; // Scales the wave phase by elapsed time so motion is frame-rate independent.
	} // Ends the active-bobbing condition.

	const float TargetHeadBobOffset = bShouldBob ? FMath::Sin(HeadBobTime) * BobAmount : 0.0f; // Uses a sine wave for vertical movement and returns to the baseline when idle.
	CurrentHeadBobOffset = FMath::FInterpTo(CurrentHeadBobOffset, TargetHeadBobOffset, DeltaTime, FMath::Max(BobSpeed, 1.0f)); // Smoothly follows the wave, like interpolating a C# value each frame.
	FVector CameraRelativeLocation = FirstPersonCameraComponent->GetRelativeLocation(); // Reads the camera's local position without changing its attachment.
	CameraRelativeLocation.Z = FirstPersonCameraBaseZ + CurrentHeadBobOffset; // Applies bob only to height while preserving the original camera position.
	FirstPersonCameraComponent->SetRelativeLocation(CameraRelativeLocation); // Writes the updated local position, similar to setting a C# Transform's local position.
} // Ends the per-frame camera-bobbing update.

void AlainoCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AlainoCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AlainoCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AlainoCharacter::MoveInput);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &AlainoCharacter::ResetMoveInput); // Clears movement axes when the input action is released.
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Canceled, this, &AlainoCharacter::ResetMoveInput); // Clears movement axes when the input action is interrupted.

		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Triggered, this, &AlainoCharacter::StartSprint); // Triggered calls the C++ callback while IA_Sprint is active, like a C# input-pressed event.
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AlainoCharacter::StopSprint); // Completed calls the release callback, like a C# input-released event.
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Canceled, this, &AlainoCharacter::StopSprint); // Also stops sprint when Enhanced Input cancels the action.

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AlainoCharacter::OnInteract);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AlainoCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AlainoCharacter::LookInput);
	}
	else
	{
		UE_LOG(Loglaino, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}
void AlainoCharacter::OnInteract()
{
	UWorld* World = GetWorld();
	if (!IsValid(World) || !IsValid(FirstPersonCameraComponent))
	{
		return;
	}

	const FVector TraceStart = FirstPersonCameraComponent->GetComponentLocation();
	const FVector TraceEnd = TraceStart + (FirstPersonCameraComponent->GetForwardVector() * InteractionDistance);

	FHitResult Hit;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	if (!World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
	{
		return;
	}

	AActor* HitActor = Hit.GetActor();
	if (!IsValid(HitActor))
	{
		return;
	}

	if (APickupActor* Pickup = Cast<APickupActor>(HitActor))
	{
		if (IsValid(Pickup))
		{
			CharacterInventory.Add(Pickup->ItemName);
			Pickup->SetActorEnableCollision(false);
			Pickup->SetActorHiddenInGame(true);
			Pickup->Interact();
			return;
		}
	}

	// Door actors in this project are ADoorComponent; their lock is UKeyLockComponent.
	// FindComponentByClass cannot search for ADoorComponent because that type is an Actor, not a UActorComponent.
	if (UKeyLockComponent* KeyLock = HitActor->FindComponentByClass<UKeyLockComponent>())
	{
		if (IsValid(KeyLock))
		{
			KeyLock->TryUnlock(CharacterInventory);
			return;
		}
	}

	if (ADoorComponent* Door = Cast<ADoorComponent>(HitActor))
	{
		if (IsValid(Door))
		{
			Door->TryUnlock(CharacterInventory);
			return;
		}
	}

	if (UFlashlightComponent* Flashlight = HitActor->FindComponentByClass<UFlashlightComponent>())
	{
		if (IsValid(Flashlight))
		{
			Flashlight->ToggleFlashlight();
		}
	}
}

void AlainoCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void AlainoCharacter::ResetMoveInput() // Runs when the movement action ends or is canceled.
{ // Opens movement-axis cleanup.
	MoveInputRight = 0.0f; // Removes remembered lateral input so strafing penalties do not persist after release.
	MoveInputForward = 0.0f; // Removes remembered forward input so reverse penalties do not persist after release.
} // Ends movement-axis cleanup.

void AlainoCharacter::StartSprint() // Runs once when IA_Sprint transitions into its Started state.
{ // Opens sprint-start handling.
	if (bSprinting || CurrentStamina <= 0.0f) return; // Ignores repeated Triggered callbacks and prevents sprinting without stamina.
	bSprinting = true; // Records sprint as active so Tick continues using sprint movement and drains stamina while moving.
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; // Directly overrides the movement speed cap on press, like assigning a C# movement component property.
} // Ends sprint-start handling.

void AlainoCharacter::StopSprint() // Runs when IA_Sprint is released or its action is canceled.
{ // Opens sprint-stop handling.
	bSprinting = false; // Records sprint as inactive so Tick returns to walking speed and regenerates stamina.
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; // Directly restores the walking speed cap on release, like assigning a C# movement component property.
} // Ends sprint-stop handling.

void AlainoCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void AlainoCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AlainoCharacter::DoMove(float Right, float Forward)
{
	MoveInputRight = Right; // Stores this frame's lateral input so Tick can determine whether to apply the strafe penalty.
	MoveInputForward = Forward; // Stores this frame's forward/backward input so Tick can determine whether to apply the reverse penalty.

	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AlainoCharacter::OnSprintExhausted() // Runs when sprinting consumes the last available stamina.
{ // Opens the default exhaustion hook.
} // Ends the default exhaustion hook.

void AlainoCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AlainoCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}
