#include "DragAndDrop/UI/InventoryUI.h"

#include "DragAndDrop/UI/RPGObjectUI.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "DragAndDrop/RPGObject.h"
#include "Components/PanelWidget.h"
#include "Components/GridSlot.h"
#include "Components/TextBlock.h"

void UInventoryUI::SetInventory(FInventory* InInventory)
{
	Inventory = InInventory;
	CreateSlots();
}

bool UInventoryUI::CanDrop(UDDSlot* slot, URPGObject* obj, int32 stacks)
{
	if (obj == nullptr || ReadOnly)
		return true;
	const uint8 type = static_cast<uint8>(obj->ItemType.GetValue());
	return (type & AllowedTypes) != 0;
}

void UInventoryUI::Drop(UDDSlot* slot, URPGObject* obj)
{
	if (ReadOnly || Inventory == nullptr || !Inventory->Items.IsValidIndex(slot->Index))
		return;
	Inventory->Items[slot->Index].Item = obj;
	if (obj == nullptr)
		Inventory->Items[slot->Index].Stacks = 1;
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
		slot->Object->SetObject(Inventory->Items[i].Item, Inventory->Items[i].Stacks);
		slot->Index = i;
		slot->ParentContainer = this;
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
	for (int32 i = 0; i < Inventory->Items.Num() && Slots.IsValidIndex(i); ++i)
		Slots[i]->Object->SetObject(Inventory->Items[i].Item, Inventory->Items[i].Stacks);
}

int32 UInventoryUI::GetStacks(int32 index) const
{
	return Inventory && Inventory->Items.IsValidIndex(index) && Inventory->Items[index].Item
		? FMath::Max(1, Inventory->Items[index].Stacks) : 1;
}

void UInventoryUI::SetStacks(int32 index, int32 stacks)
{
	if (Inventory && Inventory->Items.IsValidIndex(index))
		Inventory->Items[index].Stacks = Inventory->Items[index].Item ? FMath::Max(1, stacks) : 1;
}
