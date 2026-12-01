// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "DragAndDrop/Inventory.h"
#include "DragAndDropCharacter.generated.h"

UCLASS(config=Game)
class ADragAndDropCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* MoveAction;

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

protected:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay();

public:
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};
