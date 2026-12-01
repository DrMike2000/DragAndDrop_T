// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

class IDDContainer
{
public:
	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int32 stacks) = 0;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj, int32 stacks) = 0;
	virtual bool IsReadOnly() = 0;
	virtual void OnDoubleClicked(int index) = 0;
	// Non-inventory containers do not track stack counts; occupied slots count as one.
	virtual int32 GetStacks(int index) { return 1; }
	virtual bool SupportsStacks() const { return false; }
};

#include "DDSlot.generated.h"

/**
 * 
 */
UCLASS()
class DRAGANDDROP_API UDDSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class URPGObjectUI* Object;

	UPROPERTY(Transient, meta=(BindWidgetAnimOptional))
		class UWidgetAnimation* OpenToDrop;
	UPROPERTY(Transient, meta=(BindWidgetAnimOptional))
		class UWidgetAnimation* CloseVsDrop;
	
	virtual void NativeConstruct() override;

	// called when a dragged component is hovered over this slot...
	virtual void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	// ...and when it leaves while being dragged
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	// called when a dragged component is dropped on this slot, ie mouse is released
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	int Index;
	class IDDContainer* ParentContainer;

	void SetObject(class URPGObject* obj, int32 stacks = 1);
	bool CanDrop(class URPGObject* obj, int32 stacks = 1);

protected:
	class UWidgetAnimation* LastAnimation;
};
