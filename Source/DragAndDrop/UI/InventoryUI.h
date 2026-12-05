// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DragAndDrop/Inventory.h"
#include "DragAndDrop/RPGObject.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "InventoryUI.generated.h"

/**
 * 
 */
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

	// set this to true to have an inventory that does not get modified, eg a palette
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool ReadOnly = false;

	void SetInventory(FInventory* inventory);
	void UnbindInventory();
	FInventory* GetInventory() { return Inventory; }

	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int stacks = 1) override;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj, int stacks = 1) override;
	virtual bool IsReadOnly() override { return ReadOnly; }
	virtual bool SupportsStacks() override { return true; }
	virtual int GetStacks(class UDDSlot* slot) override;
	virtual bool OnDroppedInWorld(class UDDSlot* slot) override;
	virtual void OnDoubleClicked(int index) override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDoubleClick, int, index);
	FOnDoubleClick OnDoubleClick;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDropInWorld, int, index);
	FOnDropInWorld OnDropInWorld;

	void Refresh();

protected:
	void CreateSlots();

	FInventory* Inventory = nullptr;
	FDelegateHandle OnChangedHandle;
	TArray<class UDDSlot*> Slots;
};
