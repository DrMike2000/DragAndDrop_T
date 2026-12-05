// Fill out your copyright notice in the Description page of Project Settings.


#include "DragAndDrop/UI/RPGObjectArrayUI.h"

#include "DragAndDrop/UI/RPGObjectUI.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "Components/PanelWidget.h"
#include "Components/GridSlot.h"
#include "RPGObjectArrayUI.h"

void URPGObjectArrayUI::SetObjects(TArray<URPGObject*>* objects)
{
	Objects = objects;
	CreateSlots();
}

bool URPGObjectArrayUI::CanDrop(UDDSlot* slot, URPGObject* obj, int stacks)
{
	if (obj == nullptr)
		return true;

	// a readonly array wont get written to, so this is fine
	if (ReadOnly)
		return true;

	// non-stacking container rejects multi-stack drops onto non-empty slots
	if (stacks > 1 && slot && slot->Object && slot->Object->GetObj() != nullptr)
		return false;
	
	uint8 type = static_cast<uint8>(obj->ItemType.GetValue());
	return (type & AllowedTypes) != 0;
}

void URPGObjectArrayUI::Drop(UDDSlot* slot, URPGObject* obj, int stacks)
{
	if (ReadOnly)
		return;
	
	if (Objects && Objects->IsValidIndex(slot->Index))
		(*Objects)[slot->Index] = obj;
}

int URPGObjectArrayUI::GetStacks(UDDSlot* slot)
{
	return (slot && slot->Object && slot->Object->GetObj() != nullptr) ? 1 : 0;
}

void URPGObjectArrayUI::OnDoubleClicked(int index)
{
	OnDoubleClick.Broadcast(index);
}

void URPGObjectArrayUI::CreateSlots()
{
	int numColumns = 4;
	Slots.Empty();

	// create a copy of the object and set for each element
	for (int i=0; i<Objects->Num(); i++)
	{
		UDDSlot* slot = DuplicateObject<UDDSlot>(Prefab, Container);

		Container->AddChild(slot);
		slot->Object->SetObject((*Objects)[i]);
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


void URPGObjectArrayUI::Refresh()
{
	if (Objects != nullptr)
		for (int i = 0; i < Objects->Num(); i++)
			Slots[i]->Object->SetObject((*Objects)[i]);
}