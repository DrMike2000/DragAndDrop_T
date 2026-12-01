#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

class IDDContainer
{
public:
	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int32 stacks) = 0;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj) = 0;
	virtual bool IsReadOnly() = 0;
	virtual void OnDoubleClicked(int index) = 0;
	virtual class UInventoryUI* AsInventoryUI() { return nullptr; }
};

#include "DDSlot.generated.h"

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
	virtual void NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual void NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	int Index;
	class IDDContainer* ParentContainer;
	void SetObject(class URPGObject* obj);
	bool CanDrop(class URPGObject* obj, int32 stacks = 1);
protected:
	class UWidgetAnimation* LastAnimation;
};
