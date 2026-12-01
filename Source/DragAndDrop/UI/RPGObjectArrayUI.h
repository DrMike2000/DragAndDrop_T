#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DragAndDrop/UI/DDSlot.h"
#include "RPGObjectArrayUI.generated.h"

UCLASS()
class DRAGANDDROP_API URPGObjectArrayUI : public UUserWidget, public IDDContainer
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
	void SetObjects(TArray<class URPGObject*>* objects);
	TArray<class URPGObject*>* GetObjectsArray() { return Objects; }
	virtual bool CanDrop(class UDDSlot* slot, class URPGObject* obj, int32 stacks) override;
	virtual void Drop(class UDDSlot* slot, class URPGObject* obj) override;
	virtual bool IsReadOnly() override { return ReadOnly; }
	virtual void OnDoubleClicked(int index) override;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDoubleClick, int, index);
	FOnDoubleClick OnDoubleClick;
	void Refresh();
protected:
	void CreateSlots();
	TArray<class URPGObject*>* Objects;
	TArray<class UDDSlot*> Slots;
};
