// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

class IDDContainer
{
public:
	virtual ~IDDContainer() = default;
	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int stacks = 1) = 0;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj, int stacks = 1) = 0;
	virtual bool IsReadOnly() = 0;
	virtual bool SupportsStacks() { return false; }
	virtual int GetStacks(class UDDSlot* slot) { return 1; }
	virtual bool OnDroppedInWorld(class UDDSlot* slot) { return false; }
	virtual void OnDoubleClicked(int index) = 0;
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

	void SetObject(class URPGObject* obj, int stacks = 1);
	bool CanDrop(class URPGObject* obj, int stacks = 1);
	int GetStacks() const;

protected:
	bool CanAcceptDrop(UDDSlot* sourceSlot);

	class UWidgetAnimation* LastAnimation;
};
