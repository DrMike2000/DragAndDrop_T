// Fill out your copyright notice in the Description page of Project Settings.


#include "DragAndDrop/UI/RPGObjectArrayUI.h"

#include "DragAndDrop/RPGObject.h"
#include "DragAndDrop/UI/RPGObjectUI.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "Components/PanelWidget.h"
#include "Components/GridSlot.h"

void URPGObjectArrayUI::SetObjects(TArray<URPGObject*>* objects)
{
	Objects = objects;
	CreateSlots();
}

bool URPGObjectArrayUI::CanDrop(UDDSlot* slot, URPGObject* obj, int32 stacks)
{
	if (obj == nullptr)
		return true;

	// a readonly array wont get written to, so this is fine
	if (ReadOnly)
		return true;
	
	uint8 type = static_cast<uint8>(obj->ItemType.GetValue());
	return (type & AllowedTypes) != 0;
}

void URPGObjectArrayUI::Drop(UDDSlot* slot, URPGObject* obj, int32 stacks)
{
	if (ReadOnly || Objects == nullptr)
		return;
	
	if (Objects->IsValidIndex(slot->Index))
		(*Objects)[slot->Index] = obj;
}

int32 URPGObjectArrayUI::GetStacks(int index)
{
	return Objects && Objects->IsValidIndex(index) && (*Objects)[index] ? 1 : 0;
}

void URPGObjectArrayUI::OnDoubleClicked(int index)
{
	OnDoubleClick.Broadcast(index);
}

void URPGObjectArrayUI::CreateSlots()
{
	if (Objects == nullptr || Container == nullptr || Prefab == nullptr)
		return;

	int numColumns = 4;
	Slots.Empty();

	for (int i=0; i<Objects->Num(); i++)
	{
		UDDSlot* slot = DuplicateObject<UDDSlot>(Prefab, Container);

		Container->AddChild(slot);
		slot->Object->SetObject((*Objects)[i]);
		slot->Index = i;
		slot->ParentContainer = this;
		Slots.Add(slot);

		UGridSlot* gridSlot = Cast<UGridSlot>(slot->Slot);
		if (gridSlot)
		{
			gridSlot->SetColumn(i % numColumns);
			gridSlot->SetRow(i / numColumns);
		}
	}

	Prefab->SetVisibility(ESlateVisibility::Collapsed);
}

void URPGObjectArrayUI::Refresh()
{
	if (Objects != nullptr)
		for (int i = 0; i < Objects->Num() && i < Slots.Num(); i++)
			Slots[i]->Object->SetObject((*Objects)[i]);
}
