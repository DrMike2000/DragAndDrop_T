#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RPGObjectUI.generated.h"

UCLASS()
class DRAGANDDROP_API URPGObjectUI : public UUserWidget
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UImage* Icon;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	class UTextBlock* Name;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	class UTextBlock* Stacks;

	void SetObject(class URPGObject* obj, int32 stackCount = 1);
	class URPGObject* GetObj() const { return Obj; }
	int32 GetStackCount() const { return StackCount; }
	class UDDSlot* ParentSlot;
	virtual FReply NativeOnMouseButtonDoubleClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

protected:
	class URPGObject* Obj;
	int32 StackCount = 1;
};
