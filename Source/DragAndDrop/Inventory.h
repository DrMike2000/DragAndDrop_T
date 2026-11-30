// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DragAndDrop/RPGObject.h"
#include "Inventory.generated.h"

USTRUCT(BlueprintType)
struct DRAGANDDROP_API FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = RPG)
	URPGObject* Item = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = RPG)
	int32 Stacks = 0;
};
