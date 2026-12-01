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

	UDDSlot* sourceSlot = Cast<UDDSlot>(InOperation->Payload.Get());
	if (sourceSlot)
	{
		URPGObject* objMine = Object->GetObj();
		URPGObject* objTheirs = sourceSlot->Object->GetObj();
		const int32 stacksMine = ParentContainer ? ParentContainer->GetStacks(Index) : (objMine ? 1 : 0);
		const int32 stacksTheirs = sourceSlot->ParentContainer
			? sourceSlot->ParentContainer->GetStacks(sourceSlot->Index)
			: (objTheirs ? 1 : 0);
		LastAnimation = (CanDrop(objTheirs, stacksTheirs) && sourceSlot->CanDrop(objMine, stacksMine))
			? OpenToDrop
			: CloseVsDrop;
		if (LastAnimation)
			PlayAnimation(LastAnimation);
	}
}

void UDDSlot::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);
	if (LastAnimation)
	{
		PlayAnimation(LastAnimation,1,1,EUMGSequencePlayMode::Reverse);
		LastAnimation = nullptr;
	}
}

bool UDDSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                           UDragDropOperation* InOperation)
{
	bool result = Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);

	UDDSlot* sourceSlot = Cast<UDDSlot>(InOperation->Payload.Get());
	if (sourceSlot && sourceSlot != this)
	{
		URPGObject* objMine = Object->GetObj();
		URPGObject* objTheirs = sourceSlot->Object->GetObj();
		const int32 stacksMine = ParentContainer
			? ParentContainer->GetStacks(Index)
			: (objMine ? 1 : 0);
		const int32 stacksTheirs = sourceSlot->ParentContainer
			? sourceSlot->ParentContainer->GetStacks(sourceSlot->Index)
			: (objTheirs ? 1 : 0);

		if (CanDrop(objTheirs, stacksTheirs) && sourceSlot->CanDrop(objMine, stacksMine))
		{
			const bool bCanMergeStacks = objMine != nullptr
				&& objMine == objTheirs
				&& ParentContainer != nullptr
				&& ParentContainer->SupportsStacks()
				&& sourceSlot->ParentContainer != nullptr
				&& !sourceSlot->ParentContainer->IsReadOnly();

			const bool bCanSplitStacks = objMine == nullptr
				&& objTheirs != nullptr
				&& stacksTheirs > 1
				&& ParentContainer != nullptr
				&& ParentContainer == sourceSlot->ParentContainer
				&& ParentContainer->SupportsStacks()
				&& !ParentContainer->IsReadOnly();

			const bool bCanTransferSingleStack = objMine == nullptr
				&& objTheirs != nullptr
				&& stacksTheirs > 1
				&& ParentContainer != nullptr
				&& !ParentContainer->SupportsStacks()
				&& sourceSlot->ParentContainer != nullptr
				&& sourceSlot->ParentContainer->SupportsStacks()
				&& !sourceSlot->ParentContainer->IsReadOnly();

			if (bCanMergeStacks)
			{
				SetObject(objMine, stacksMine + stacksTheirs);
				sourceSlot->SetObject(nullptr, 0);
			}
			else if (bCanSplitStacks)
			{
				const int32 DestinationStacks = (stacksTheirs + 1) / 2;
				const int32 SourceStacks = stacksTheirs / 2;
				sourceSlot->SetObject(objTheirs, SourceStacks);
				SetObject(objTheirs, DestinationStacks);
			}
			else if (bCanTransferSingleStack)
			{
				// Non-stack containers can hold only one item; leave the rest in the source slot.
				sourceSlot->SetObject(objTheirs, stacksTheirs - 1);
				SetObject(objTheirs, 1);
			}
			else
			{
				sourceSlot->SetObject(objMine, stacksMine);
				SetObject(objTheirs, stacksTheirs);
			}

			result = true;

			UDragRPGObjectUI* dragObjectUI = Cast<UDragRPGObjectUI>(sourceSlot->Object);
			if (dragObjectUI)
				dragObjectUI->EndDrag();
		}

		if (LastAnimation)
		{
			PlayAnimation(LastAnimation,1,1,EUMGSequencePlayMode::Reverse);
			LastAnimation = nullptr;
		}
	}

	return result;
}

void UDDSlot::SetObject(URPGObject* obj, int32 stacks)
{
	if (ParentContainer && !ParentContainer->IsReadOnly())
	{
		Object->SetObject(obj);
		Object->SetStacks(obj ? FMath::Max(1, stacks) : 0);
	}
	if (ParentContainer)
		ParentContainer->Drop(this, obj, obj ? FMath::Max(1, stacks) : 0);
}

bool UDDSlot::CanDrop(URPGObject* obj, int32 stacks)
{
	return ParentContainer == nullptr || ParentContainer->CanDrop(this, obj, stacks);
}
