// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Inventory.h"
#include "DragAndDropCharacter.generated.h"


UCLASS(config=Game)
class ADragAndDropCharacter : public ACharacter
{
	GENERATED_BODY()
   	
	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LookAction;

public:
	ADragAndDropCharacter();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=RPG)
	class URPGObject* EquippedHelmet;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=RPG)
	class URPGObject* EquippedWeapon;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=RPG)
	class URPGObject* EquippedScroll;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=RPG)
	FInventory Belt;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=RPG)
	FInventory BackPack;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=RPG)
	TSubclassOf<class ARPGItemActor> ItemActorClass;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=RPG)
	float DropDistance = 150.0f;

	/** Sensitivity multiplier when rotating the camera via right-mouse drag while cursor is visible */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category=Camera)
	float MouseDragRotationSensitivity = 0.07f;

	UFUNCTION(BlueprintCallable, Category=RPG)
	bool AddItemToBackPack(class URPGObject* Item, int Stacks = 1);

	UFUNCTION(BlueprintCallable, Category=RPG)
	class ARPGItemActor* DropItemInFront(class URPGObject* Item);

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
			

protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// To add mapping context
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	bool bIsRightMouseDragging = false;
	bool bLookInputReceivedThisFrame = false;
	FVector2D LastMousePosition = FVector2D::ZeroVector;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

