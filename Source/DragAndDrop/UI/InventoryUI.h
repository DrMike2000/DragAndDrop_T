#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DragAndDrop/Inventory.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "InventoryUI.generated.h"

UCLASS()
class DRAGANDDROP_API UInventoryUI : public UUserWidget, public IDDContainer
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UPanelWidget* Container;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UDDSlot* Prefab;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 AllowedTypes;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool ReadOnly = false;

	void SetInventory(FInventory* InInventory);
	FInventory* GetInventory() const { return Inventory; }
	virtual class UInventoryUI* AsInventoryUI() override { return this; }

	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int32 stacks) override;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj) override;
	virtual bool IsReadOnly() override { return ReadOnly; }
	virtual void OnDoubleClicked(int index) override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDoubleClick, int, index);
	FOnDoubleClick OnDoubleClick;

	void Refresh();
	int32 GetStacks(int32 index) const;
	void SetStacks(int32 index, int32 stacks);

protected:
	void CreateSlots();
	FInventory* Inventory = nullptr;
	TArray<class UDDSlot*> Slots;
};
