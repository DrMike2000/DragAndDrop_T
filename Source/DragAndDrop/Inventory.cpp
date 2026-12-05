// Fill out your copyright notice in the Description page of Project Settings.

#include "Inventory.h"

bool FInventory::AddItem(URPGObject* Item, int Stacks)
{
	if (!Item || Stacks <= 0)
		return false;

	// First try adding stacks to the first matching item
	for (FInventoryItem& Slot : Items)
	{
		if (Slot.Item == Item)
		{
			Slot.Stacks = FMath::Max(1, Slot.Stacks) + Stacks;
			OnChanged.Broadcast();
			return true;
		}
	}

	return AddToFirstEmptySlot(Item, Stacks);
}

bool FInventory::AddToFirstEmptySlot(URPGObject* Item, int Stacks)
{
	if (!Item || Stacks <= 0)
		return false;

	for (FInventoryItem& Slot : Items)
	{
		if (Slot.Item == nullptr)
		{
			Slot.Item = Item;
			Slot.Stacks = Stacks;
			OnChanged.Broadcast();
			return true;
		}
	}

	return false;
}
