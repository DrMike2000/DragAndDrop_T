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

	// look at the object hovered over us and see if we can accept it as a valid drop
	UDDSlot* sourceSlot = Cast<UDDSlot>(InOperation->Payload.Get());
	if (sourceSlot)
	{
		URPGObject* objMine = Object->GetObj();
		URPGObject* objTheirs = sourceSlot->Object->GetObj();
		// find the appropriate animation - need to check the swap both ways
		LastAnimation = (CanDrop(objTheirs) && sourceSlot->CanDrop(objMine)) ? OpenToDrop : CloseVsDrop;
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
	bool result  = Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);

	UDDSlot* sourceSlot = Cast<UDDSlot>(InOperation->Payload.Get());
	if (sourceSlot)
	{
		// Swap both objects and transfer the stack counts from their owning containers.
		URPGObject* objMine = Object->GetObj();
		URPGObject* objTheirs = sourceSlot->Object->GetObj();
		const int32 stacksMine = ParentContainer ? ParentContainer->GetStacks(Index) : (objMine ? 1 : 0);
		const int32 stacksTheirs = sourceSlot->ParentContainer
			? sourceSlot->ParentContainer->GetStacks(sourceSlot->Index)
			: (objTheirs ? 1 : 0);

		if (CanDrop(objTheirs) && sourceSlot->CanDrop(objMine))
		{
			sourceSlot->SetObject(objMine, stacksMine);
			SetObject(objTheirs, stacksTheirs);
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

bool UDDSlot::CanDrop(URPGObject* obj)
{
	return ParentContainer == nullptr || ParentContainer->CanDrop(this, obj);
}
