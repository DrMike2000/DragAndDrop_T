// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RPGObject.h"
#include "Inventory.generated.h"

USTRUCT(BlueprintType)
struct DRAGANDDROP_API FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	class URPGObject* Item = nullptr;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int Stacks = 1;
};

USTRUCT(BlueprintType)
struct DRAGANDDROP_API FInventory
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FInventoryItem> Items;

	DECLARE_EVENT(FInventory, FOnChanged)
	FOnChanged OnChanged;

	/** Adds stacks to the first matching item, or falls back to AddToFirstEmptySlot. */
	bool AddItem(class URPGObject* Item, int Stacks = 1);

	/** Places Item with Stacks into the first empty slot in Items. */
	bool AddToFirstEmptySlot(class URPGObject* Item, int Stacks = 1);
};
