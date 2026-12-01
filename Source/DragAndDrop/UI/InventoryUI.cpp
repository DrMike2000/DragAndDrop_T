// Copyright Epic Games, Inc. All Rights Reserved.

#include "DragAndDrop/UI/InventoryUI.h"

#include "Components/GridSlot.h"
#include "Components/PanelWidget.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "DragAndDrop/UI/RPGObjectUI.h"
#include "DragAndDrop/RPGObject.h"

void UInventoryUI::SetInventory(FInventory* inventory)
{
	Inventory = inventory;
	CreateSlots();
}

bool UInventoryUI::CanDrop(UDDSlot* slot, URPGObject* obj, int32 stacks)
{
	if (obj == nullptr || ReadOnly)
		return true;

	const uint8 type = static_cast<uint8>(obj->ItemType.GetValue());
	return (type & AllowedTypes) != 0;
}

void UInventoryUI::Drop(UDDSlot* slot, URPGObject* obj, int32 stacks)
{
	if (ReadOnly || Inventory == nullptr || !Inventory->Items.IsValidIndex(slot->Index))
		return;

	Inventory->Items[slot->Index].Item = obj;
	Inventory->Items[slot->Index].Stacks = obj ? FMath::Max(1, stacks) : 0;
}

int32 UInventoryUI::GetStacks(int index)
{
	if (Inventory == nullptr || !Inventory->Items.IsValidIndex(index) || Inventory->Items[index].Item == nullptr)
		return 0;

	return FMath::Max(1, Inventory->Items[index].Stacks);
}

void UInventoryUI::OnDoubleClicked(int index)
{
	OnDoubleClick.Broadcast(index);
}

void UInventoryUI::CreateSlots()
{
	if (Inventory == nullptr || Container == nullptr || Prefab == nullptr)
		return;

	const int32 NumColumns = 4;
	Slots.Empty();

	for (int32 i = 0; i < Inventory->Items.Num(); ++i)
	{
		UDDSlot* slot = DuplicateObject<UDDSlot>(Prefab, Container);
		Container->AddChild(slot);
		slot->Index = i;
		slot->ParentContainer = this;
		slot->SetObject(Inventory->Items[i].Item, Inventory->Items[i].Stacks);
		Slots.Add(slot);

		if (UGridSlot* gridSlot = Cast<UGridSlot>(slot->Slot))
		{
			gridSlot->SetColumn(i % NumColumns);
			gridSlot->SetRow(i / NumColumns);
		}
	}

	Prefab->SetVisibility(ESlateVisibility::Collapsed);
}

void UInventoryUI::Refresh()
{
	if (Inventory == nullptr)
		return;

	const int32 NumSlots = FMath::Min(Inventory->Items.Num(), Slots.Num());
	for (int32 i = 0; i < NumSlots; ++i)
	{
		Slots[i]->Object->SetObject(Inventory->Items[i].Item);
		Slots[i]->Object->SetStacks(Inventory->Items[i].Item ? FMath::Max(1, Inventory->Items[i].Stacks) : 0);
	}
}
