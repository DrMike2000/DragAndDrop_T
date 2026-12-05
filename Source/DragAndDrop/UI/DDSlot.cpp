// Fill out your copyright notice in the Description page of Project Settings.


#include "DragAndDrop/UI/DDSlot.h"

#include <ObjectArray.h>

#include "DragRPGObjectUI.h"
#include "RPGObjectArrayUI.h"
#include "RPGObjectUI.h"
#include "Blueprint/DragDropOperation.h"

void UDDSlot::NativeConstruct()
{
	Super::NativeConstruct();
	Object->ParentSlot = this;
}

void UDDSlot::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);

	if (!InOperation)
		return;

	// look at the object hovered over us and see if we can accept it as a valid drop
	UDDSlot* sourceSlot = Cast<UDDSlot>(InOperation->Payload.Get());
	if (sourceSlot && sourceSlot != this)
	{
		// find the appropriate animation - validate the operation both ways
		LastAnimation = CanAcceptDrop(sourceSlot) ? OpenToDrop : CloseVsDrop;
		if (LastAnimation)
			PlayAnimation(LastAnimation);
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


bool UDDSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                           UDragDropOperation* InOperation)
{
	bool result = Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);

	if (!InOperation)
		return result;

	UDDSlot* sourceSlot = Cast<UDDSlot>(InOperation->Payload.Get());
	if (sourceSlot)
	{
		if (UDragRPGObjectUI* srcDrag = Cast<UDragRPGObjectUI>(sourceSlot->Object))
		{
			srcDrag->NotifyDropAttemptedOnSlot();
		}

		if (CanAcceptDrop(sourceSlot))
		{
			URPGObject* objMine = Object->GetObj();
			URPGObject* objTheirs = sourceSlot->Object->GetObj();
			int stacksMine = GetStacks();
			int stacksTheirs = sourceSlot->GetStacks();
			const bool bTargetSupportsStacks = ParentContainer && ParentContainer->SupportsStacks();

			if (objMine != nullptr && objMine == objTheirs && bTargetSupportsStacks)
			{
				// Identical item onto stacking container: combine stacks at destination, empty source
				sourceSlot->SetObject(nullptr, 0);
				SetObject(objTheirs, stacksMine + stacksTheirs);
			}
			else if (objMine == nullptr && stacksTheirs > 1 && !bTargetSupportsStacks)
			{
				// Multi-stack into empty non-stacking container: drop 1 stack, keep remainder at source
				sourceSlot->SetObject(objTheirs, stacksTheirs - 1);
				SetObject(objTheirs, 1);
			}
			else if (objMine == nullptr && stacksTheirs > 1 && ParentContainer != nullptr && ParentContainer == sourceSlot->ParentContainer && bTargetSupportsStacks)
			{
				// Multi-stack into empty slot in same container: split evenly, odd remainder to target
				int remainInSource = stacksTheirs / 2;
				int moveToTarget = stacksTheirs - remainInSource;
				sourceSlot->SetObject(objTheirs, remainInSource);
				SetObject(objTheirs, moveToTarget);
			}
			else
			{
				// Standard swap or full-stack move
				sourceSlot->SetObject(objMine, stacksMine);
				SetObject(objTheirs, stacksTheirs);
			}

			result = true;

			UDragRPGObjectUI* dragObjectUI = Cast<UDragRPGObjectUI>(sourceSlot->Object);
			if (dragObjectUI)
			{
				if (!sourceSlot->ParentContainer || !sourceSlot->ParentContainer->IsReadOnly())
					dragObjectUI->EndDrag();
				else
					UDragRPGObjectUI::RestoreMouse(GetWorld());
			}
		}

		if (LastAnimation)
		{
			PlayAnimation(LastAnimation, 1, 1, EUMGSequencePlayMode::Reverse);
			LastAnimation = nullptr;
		}
	}

	return result;
}

void UDDSlot::SetObject(URPGObject* obj, int stacks)
{
	if (!ParentContainer || !ParentContainer->IsReadOnly())
		Object->SetObject(obj, stacks);
	if (ParentContainer)
		ParentContainer->Drop(this, obj, stacks);
}

bool UDDSlot::CanDrop(URPGObject* obj, int stacks)
{
	return ParentContainer == nullptr || ParentContainer->CanDrop(this, obj, stacks);
}

int UDDSlot::GetStacks() const
{
	if (!Object || Object->GetObj() == nullptr)
		return 0;
	if (ParentContainer)
		return ParentContainer->GetStacks(const_cast<UDDSlot*>(this));
	return 1;
}

bool UDDSlot::CanAcceptDrop(UDDSlot* sourceSlot)
{
	if (!sourceSlot || sourceSlot == this || !Object || !sourceSlot->Object)
		return false;

	URPGObject* objMine = Object->GetObj();
	URPGObject* objTheirs = sourceSlot->Object->GetObj();
	int stacksMine = GetStacks();
	int stacksTheirs = sourceSlot->GetStacks();

	if (objTheirs == nullptr)
		return false;

	const bool bTargetSupportsStacks = ParentContainer && ParentContainer->SupportsStacks();

	// Combining identical items into a stacking container leaves sourceSlot empty
	if (objMine != nullptr && objMine == objTheirs && bTargetSupportsStacks)
	{
		return CanDrop(objTheirs, stacksTheirs) && sourceSlot->CanDrop(nullptr, 0);
	}

	// Moving / splitting / dropping 1 stack into an empty slot
	if (objMine == nullptr)
	{
		return CanDrop(objTheirs, stacksTheirs) && sourceSlot->CanDrop(nullptr, 0);
	}

	// Standard two-way swap between two occupied slots
	return CanDrop(objTheirs, stacksTheirs) && sourceSlot->CanDrop(objMine, stacksMine);
}
