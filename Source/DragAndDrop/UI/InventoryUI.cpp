// Fill out your copyright notice in the Description page of Project Settings.


#include "DragAndDrop/UI/InventoryUI.h"

#include "DragAndDrop/UI/RPGObjectUI.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "Components/PanelWidget.h"
#include "Components/GridSlot.h"

void UInventoryUI::SetInventory(FInventory* inventory)
{
	Inventory = inventory;
	if (Inventory)
	{
		OnChangedHandle = Inventory->OnChanged.AddUObject(this, &UInventoryUI::Refresh);
	}
	CreateSlots();
}

void UInventoryUI::UnbindInventory()
{
	if (Inventory && OnChangedHandle.IsValid())
	{
		Inventory->OnChanged.Remove(OnChangedHandle);
		OnChangedHandle.Reset();
	}
	Inventory = nullptr;
}

bool UInventoryUI::CanDrop(UDDSlot* slot, URPGObject* obj, int stacks)
{
	if (obj == nullptr)
		return true;

	// a readonly inventory wont get written to, so this is fine
	if (ReadOnly)
		return true;

	uint8 type = static_cast<uint8>(obj->ItemType.GetValue());
	return (type & AllowedTypes) != 0;
}

void UInventoryUI::Drop(UDDSlot* slot, URPGObject* obj, int stacks)
{
	if (ReadOnly)
		return;

	if (Inventory && slot && Inventory->Items.IsValidIndex(slot->Index))
	{
		Inventory->Items[slot->Index].Item = obj;
		Inventory->Items[slot->Index].Stacks = (obj != nullptr) ? stacks : 0;
	}
}

int UInventoryUI::GetStacks(UDDSlot* slot)
{
	if (Inventory && slot && Inventory->Items.IsValidIndex(slot->Index))
	{
		const FInventoryItem& invItem = Inventory->Items[slot->Index];
		return invItem.Item != nullptr ? FMath::Max(1, invItem.Stacks) : 0;
	}
	return 0;
}

bool UInventoryUI::OnDroppedInWorld(UDDSlot* slot)
{
	if (!ReadOnly && slot && OnDropInWorld.IsBound())
	{
		OnDropInWorld.Broadcast(slot->Index);
		return true;
	}
	return false;
}

void UInventoryUI::OnDoubleClicked(int index)
{
	OnDoubleClick.Broadcast(index);
}

void UInventoryUI::CreateSlots()
{
	int numColumns = 4;
	Slots.Empty();

	if (Inventory == nullptr)
		return;

	// create a copy of the prefab and set for each element
	for (int i = 0; i < Inventory->Items.Num(); i++)
	{
		UDDSlot* slot = DuplicateObject<UDDSlot>(Prefab, Container);

		Container->AddChild(slot);
		const FInventoryItem& invItem = Inventory->Items[i];
		slot->Object->SetObject(invItem.Item, invItem.Item ? FMath::Max(1, invItem.Stacks) : 0);
		slot->Index = i;
		slot->ParentContainer = this;
		Slots.Add(slot);

		// deal with Grid Layouts
		UGridSlot* gridSlot = Cast<UGridSlot>(slot->Slot);
		if (gridSlot)
		{
			gridSlot->SetColumn(i % numColumns);
			gridSlot->SetRow(i / numColumns);
		}
	}

	// hide the prefab
	Prefab->SetVisibility(ESlateVisibility::Collapsed);
}

void UInventoryUI::Refresh()
{
	if (Inventory != nullptr)
	{
		const int count = FMath::Min(Inventory->Items.Num(), Slots.Num());
		for (int i = 0; i < count; i++)
		{
			const FInventoryItem& invItem = Inventory->Items[i];
			Slots[i]->Object->SetObject(invItem.Item, invItem.Item ? FMath::Max(1, invItem.Stacks) : 0);
		}
	}
}
