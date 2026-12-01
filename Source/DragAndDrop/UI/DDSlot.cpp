#include "DragAndDrop/UI/DDSlot.h"
#include "DragRPGObjectUI.h"
#include "RPGObjectArrayUI.h"
#include "InventoryUI.h"
#include "RPGObjectUI.h"
#include "Blueprint/DragDropOperation.h"

void UDDSlot::NativeConstruct()
{
	Super::NativeConstruct();
	if (Object) Object->ParentSlot = this;
}

void UDDSlot::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);
	UDDSlot* sourceSlot = InOperation ? Cast<UDDSlot>(InOperation->Payload.Get()) : nullptr;
	if (sourceSlot)
	{
		const int32 stacks = sourceSlot->Object ? sourceSlot->Object->GetStackCount() : 1;
		const URPGObject* mine = Object ? Object->GetObj() : nullptr;
		const URPGObject* theirs = sourceSlot->Object ? sourceSlot->Object->GetObj() : nullptr;
		LastAnimation = (CanDrop(const_cast<URPGObject*>(theirs), stacks) && sourceSlot->CanDrop(const_cast<URPGObject*>(mine), 1)) ? OpenToDrop : CloseVsDrop;
		if (LastAnimation) PlayAnimation(LastAnimation);
	}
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
	bool result = Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
	UDDSlot* sourceSlot = InOperation ? Cast<UDDSlot>(InOperation->Payload.Get()) : nullptr;
	if (sourceSlot && sourceSlot != this && sourceSlot->Object && Object)
	{
		URPGObject* sourceObject = sourceSlot->Object->GetObj();
		URPGObject* destinationObject = Object->GetObj();
		const int32 sourceStacks = sourceSlot->Object->GetStackCount();
		if (CanDrop(sourceObject, sourceStacks) && sourceSlot->CanDrop(destinationObject, destinationObject ? 1 : 1))
		{
			UInventoryUI* sourceInventory = Cast<UInventoryUI>(sourceSlot->ParentContainer);
			UInventoryUI* destinationInventory = Cast<UInventoryUI>(ParentContainer);
			const bool sameInventory = sourceInventory && sourceInventory == destinationInventory;
			const bool supportsStacks = destinationInventory != nullptr;

			if (sourceObject && destinationObject && sourceObject == destinationObject && supportsStacks)
			{
				const int32 destinationStacks = Object->GetStackCount();
				destinationInventory->SetStacks(Index, destinationStacks + sourceStacks);
				sourceSlot->SetObject(nullptr);
				result = true;
			}
			else if (sourceObject && destinationObject == nullptr && sameInventory && sourceStacks > 1)
			{
				const int32 destinationStacks = (sourceStacks + 1) / 2;
				sourceInventory->SetStacks(sourceSlot->Index, sourceStacks / 2);
				destinationInventory->SetStacks(Index, destinationStacks);
				sourceSlot->SetObject(sourceObject);
				SetObject(sourceObject);
				result = true;
			}
			else if (sourceObject && destinationInventory == nullptr && sourceStacks > 1 && destinationObject)
			{
				// Non-stacking targets cannot accept a multi-stack drop onto an occupied slot.
			}
			else if (sourceObject && destinationInventory == nullptr && sourceStacks > 1 && destinationObject == nullptr)
			{
				sourceSlot->SetObject(sourceObject);
				SetObject(sourceObject);
				if (sourceInventory)
					sourceInventory->SetStacks(sourceSlot->Index, sourceStacks - 1);
				result = true;
			}
			else
			{
				const int32 targetStacks = Object->GetStackCount();
				sourceSlot->SetObject(destinationObject);
				SetObject(sourceObject);
				if (sourceInventory && destinationInventory)
				{
					sourceInventory->SetStacks(sourceSlot->Index, targetStacks);
					destinationInventory->SetStacks(Index, sourceStacks);
				}
				else if (sourceInventory)
				{
					sourceInventory->SetStacks(sourceSlot->Index, targetStacks);
				}
				else if (destinationInventory)
				{
					destinationInventory->SetStacks(Index, 1);
				}
				result = true;
			}

			if (result)
			{
				if (sourceInventory) sourceInventory->Refresh();
				if (destinationInventory && destinationInventory != sourceInventory) destinationInventory->Refresh();
				if (UDragRPGObjectUI* dragObjectUI = Cast<UDragRPGObjectUI>(sourceSlot->Object)) dragObjectUI->EndDrag();
			}
		}
	}
	if (LastAnimation)
	{
		PlayAnimation(LastAnimation, 1, 1, EUMGSequencePlayMode::Reverse);
		LastAnimation = nullptr;
	}
	return result;
}

void UDDSlot::SetObject(URPGObject* obj)
{
	if (!ParentContainer || !ParentContainer->IsReadOnly())
	{
		if (Object) Object->SetObject(obj);
	}
	if (ParentContainer) ParentContainer->Drop(this, obj);
}

bool UDDSlot::CanDrop(URPGObject* obj, int32 stacks)
{
	return ParentContainer == nullptr || ParentContainer->CanDrop(this, obj, stacks);
}
