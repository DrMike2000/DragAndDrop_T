#include "DragAndDrop/UI/RPGObjectArrayUI.h"
#include "DragAndDrop/UI/RPGObjectUI.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "Components/PanelWidget.h"
#include "Components/GridSlot.h"
#include "DragAndDrop/RPGObject.h"

void URPGObjectArrayUI::SetObjects(TArray<URPGObject*>* objects)
{
	Objects = objects;
	CreateSlots();
}

bool URPGObjectArrayUI::CanDrop(UDDSlot* slot, URPGObject* obj, int32 stacks)
{
	if (obj == nullptr || ReadOnly)
		return true;
	const uint8 type = static_cast<uint8>(obj->ItemType.GetValue());
	return (type & AllowedTypes) != 0;
}

void URPGObjectArrayUI::Drop(UDDSlot* slot, URPGObject* obj)
{
	if (!ReadOnly && Objects && Objects->IsValidIndex(slot->Index))
		(*Objects)[slot->Index] = obj;
}

void URPGObjectArrayUI::OnDoubleClicked(int index)
{
	OnDoubleClick.Broadcast(index);
}

void URPGObjectArrayUI::CreateSlots()
{
	if (!Objects || !Container || !Prefab)
		return;
	const int32 NumColumns = 4;
	Slots.Empty();
	for (int32 i = 0; i < Objects->Num(); ++i)
	{
		UDDSlot* slot = DuplicateObject<UDDSlot>(Prefab, Container);
		Container->AddChild(slot);
		slot->Object->SetObject((*Objects)[i]);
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

void URPGObjectArrayUI::Refresh()
{
	if (Objects)
		for (int32 i = 0; i < Objects->Num() && Slots.IsValidIndex(i); ++i)
			Slots[i]->Object->SetObject((*Objects)[i]);
}
