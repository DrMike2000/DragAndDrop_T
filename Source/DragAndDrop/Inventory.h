#pragma once

#include "CoreMinimal.h"
#include "Inventory.generated.h"

class URPGObject;

USTRUCT(BlueprintType)
struct DRAGANDDROP_API FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	URPGObject* Item = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 Stacks = 1;
};

USTRUCT(BlueprintType)
struct DRAGANDDROP_API FInventory
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FInventoryItem> Items;
};
