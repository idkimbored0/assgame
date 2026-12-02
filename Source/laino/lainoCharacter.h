// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "lainoCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class AlainoCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, Category="Input") // Lets the character Blueprint choose the Enhanced Input action mapped to E or LMB, like assigning a C# InputAction.started callback.
	UInputAction* InteractAction; // Stores the action whose Started event calls OnInteract() once; nothing traces until that press.

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Horror Interaction") // Shows collected key names in Details as read-only, like a public List<string> { get; } in C#.
	TArray<FString> CharacterInventory; // Holds the detective inventory; TArray<FString> is Unreal's dynamic array, equivalent to C# List<string>.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Interaction", meta=(ClampMin="0.0")) // Lets designers tune how far ahead the on-demand interact trace reaches.
	float InteractionDistance = 200.0f; // Sets the Interact() line trace to 200 Unreal units, as required by the detective framework.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement", meta=(ClampMin="0.0")) // Exposes the normal movement speed in the editor and to Blueprints, like a C# property.
	float WalkSpeed = 300.0f; // Sets the default walk speed to 300 Unreal units per second, like a C# float initializer.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement", meta=(ClampMin="0.0")) // Exposes the sprint movement speed in the editor and to Blueprints, like a C# property.
	float SprintSpeed = 550.0f; // Sets the default sprint speed to 550 Unreal units per second, like a C# float initializer.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stamina", meta=(ClampMin="0.0")) // Makes the stamina capacity adjustable in the editor and Blueprints, like a C# property.
	float MaxStamina = 100.0f; // Sets the default stamina capacity to 100 points, like a C# float initializer.

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Stamina") // Lets the editor and Blueprints read the runtime stamina value, like a C# read-only property.
	float CurrentStamina = 100.0f; // Starts at the default capacity and is reset to MaxStamina when play begins.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stamina", meta=(ClampMin="0.0")) // Makes sprint drain adjustable, like a C# property.
	float SprintDrainRate = 25.0f; // Drains 25 stamina points per second while sprinting, like a C# float initializer.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stamina", meta=(ClampMin="0.0")) // Makes stamina regeneration adjustable, like a C# property.
	float StaminaRegenRate = 15.0f; // Restores 15 stamina points per second when not actively sprinting, like a C# float initializer.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera") // Makes the toggle editable in Unreal and accessible to Blueprints, similar to a public C# property.
	bool bEnableHeadBob = true; // Enables camera bob by default, like a C# bool initialized to true.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera") // Exposes the bob frequency in the editor and to Blueprints, like a C# property.
	float BobSpeed = 14.0f; // Sets the sine-wave angular speed to 14 radians per second, like a C# float initializer.

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera") // Exposes the bob height in the editor and to Blueprints, like a C# property.
	float BobAmount = 0.05f; // Sets the vertical bob distance to 0.05 Unreal units, like a C# float initializer.
	
public:
	AlainoCharacter();

	UPROPERTY(EditAnywhere, Category="Input") // Exposes the IA_Sprint asset in the editor, like a public serialized C# input-action field.
	UInputAction* SprintAction; // Supplies the Enhanced Input action bound below to the sprint callbacks.

protected:
	virtual void BeginPlay() override; // Initializes runtime movement state when play starts, similar to a C# Start method.
	virtual void Tick(float DeltaTime) override; // Runs each frame so the camera offset can be updated smoothly, like Unity's Update with deltaTime.

	float HeadBobTime = 0.0f; // Stores the sine-wave phase between frames, like a C# float field.
	float CurrentHeadBobOffset = 0.0f; // Stores the smoothed vertical offset, like a C# float field.
	float FirstPersonCameraBaseZ = 0.0f; // Remembers the camera's starting relative height so bobbing does not accumulate.
	bool bSprinting = false; // Tracks whether sprint input is active, like a C# bool field.
	float MoveInputRight = 0.0f; // Remembers the latest right/left input axis so Tick can apply the strafe speed penalty.
	float MoveInputForward = 0.0f; // Remembers the latest forward/backward input axis so Tick can apply the reverse speed penalty.

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	void ResetMoveInput(); // Clears remembered direction axes when the movement action ends.

	void StartSprint(); // Starts sprinting when Enhanced Input reports the sprint action as pressed.
	void StopSprint(); // Stops sprinting when Enhanced Input reports the sprint action as released or canceled.

	UFUNCTION(BlueprintCallable, Category="Horror Interaction")
	void OnInteract();

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	virtual void OnSprintExhausted(); // Provides derived characters a hook to notify sprint-state listeners when stamina runs out.

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	

public:

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

};
