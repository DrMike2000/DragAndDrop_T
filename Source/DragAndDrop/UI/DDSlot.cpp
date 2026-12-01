#include "DragAndDrop/UI/DDSlot.h"

#include "DragRPGObjectUI.h"
#include "DragAndDrop/UI/InventoryUI.h"
#include "DragAndDrop/UI/RPGObjectArrayUI.h"
#include "DragAndDrop/UI/RPGObjectUI.h"
#include "Blueprint/DragDropOperation.h"

void UDDSlot::NativeConstruct()
{
	Super::NativeConstruct();
	if (Object)
		Object->ParentSlot = this;
}

void UDDSlot::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	UDDSlot* SourceSlot = InOperation ? Cast<UDDSlot>(InOperation->Payload.Get()) : nullptr;
	if (!SourceSlot || !Object || !SourceSlot->Object)
		return;

	URPGObject* TargetObject = Object->GetObj();
	URPGObject* SourceObject = SourceSlot->Object->GetObj();
	const int32 SourceStacks = SourceSlot->Object->GetStackCount();
	LastAnimation = (CanDrop(SourceObject, SourceStacks) && SourceSlot->CanDrop(TargetObject, 1))
		? OpenToDrop : CloseVsDrop;
	if (LastAnimation)
		PlayAnimation(LastAnimation);
}

void UDDSlot::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);
	if (LastAnimation)
	{
		PlayAnimation(LastAnimation, 1, 1, EUMGSequencePlayMode::Reverse);
		LastAnimation = nullptr;
	}
}

bool UDDSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	bool bHandled = Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
	UDDSlot* SourceSlot = InOperation ? Cast<UDDSlot>(InOperation->Payload.Get()) : nullptr;

	if (SourceSlot && SourceSlot != this && Object && SourceSlot->Object)
	{
		URPGObject* TargetObject = Object->GetObj();
		URPGObject* SourceObject = SourceSlot->Object->GetObj();
		const int32 SourceStacks = FMath::Max(1, SourceSlot->Object->GetStackCount());

		if (CanDrop(SourceObject, SourceStacks) && SourceSlot->CanDrop(TargetObject, 1))
		{
			UInventoryUI* SourceInventory = SourceSlot->ParentContainer
				? SourceSlot->ParentContainer->AsInventoryUI() : nullptr;
			UInventoryUI* TargetInventory = ParentContainer
				? ParentContainer->AsInventoryUI() : nullptr;
			const bool bSameInventory = SourceInventory != nullptr && SourceInventory == TargetInventory;
			bool bDidDrop = false;

			// Merge matching items into the destination inventory slot.
			if (SourceInventory && TargetInventory && SourceObject && SourceObject == TargetObject)
			{
				const int32 TargetStacks = Object->GetStackCount();
				SourceSlot->SetObject(nullptr);
				TargetInventory->SetStacks(Index, TargetStacks + SourceStacks);
				bDidDrop = true;
			}
			// Split an inventory stack into two slots in the same inventory.
			else if (bSameInventory && SourceObject && TargetObject == nullptr && SourceStacks > 1)
			{
				const int32 SourceRemainder = SourceStacks / 2;
				const int32 TargetShare = (SourceStacks + 1) / 2;
				SourceSlot->SetObject(SourceObject);
				SetObject(SourceObject);
				SourceInventory->SetStacks(SourceSlot->Index, SourceRemainder);
				TargetInventory->SetStacks(Index, TargetShare);
				bDidDrop = true;
			}
			// Non-stacking targets accept one item in an empty slot; any remainder stays in the source.
			else if (TargetInventory == nullptr && SourceStacks > 1 && TargetObject == nullptr)
			{
				SourceSlot->SetObject(SourceObject);
				SetObject(SourceObject);
				if (SourceInventory)
					SourceInventory->SetStacks(SourceSlot->Index, SourceStacks - 1);
				bDidDrop = true;
			}
			// A multi-stack item cannot be dropped onto an occupied non-stacking slot.
			else if (!(TargetInventory == nullptr && SourceStacks > 1 && TargetObject != nullptr))
			{
				const int32 TargetStacks = Object->GetStackCount();
				SourceSlot->SetObject(TargetObject);
				SetObject(SourceObject);
				if (SourceInventory)
					SourceInventory->SetStacks(SourceSlot->Index, TargetStacks);
				if (TargetInventory)
					TargetInventory->SetStacks(Index, SourceStacks);
				bDidDrop = true;
			}

			if (bDidDrop)
			{
				if (SourceInventory)
					SourceInventory->Refresh();
				if (TargetInventory && TargetInventory != SourceInventory)
					TargetInventory->Refresh();
				if (UDragRPGObjectUI* DragObjectUI = Cast<UDragRPGObjectUI>(SourceSlot->Object))
					DragObjectUI->EndDrag();
				bHandled = true;
			}
		}
	}

	if (LastAnimation)
	{
		PlayAnimation(LastAnimation, 1, 1, EUMGSequencePlayMode::Reverse);
		LastAnimation = nullptr;
	}
	return bHandled;
}

void UDDSlot::SetObject(URPGObject* Obj)
{
	if (!ParentContainer || !ParentContainer->IsReadOnly())
	{
		if (Object)
			Object->SetObject(Obj);
	}
	if (ParentContainer)
		ParentContainer->Drop(this, Obj);
}

bool UDDSlot::CanDrop(URPGObject* Obj, int32 Stacks)
{
	return ParentContainer == nullptr || ParentContainer->CanDrop(this, Obj, Stacks);
}
