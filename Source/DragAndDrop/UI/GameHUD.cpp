// Copyright Epic Games, Inc. All Rights Reserved.

#include "DragAndDrop/UI/GameHUD.h"

#include "DragAndDrop/DragAndDropCharacter.h"
#include "DragAndDrop/UI/InventoryUI.h"
#include "DragAndDrop/UI/RPGEquipScreen.h"

void UGameHUD::NativeConstruct()
{
	Super::NativeConstruct();

	BackPack->OnDoubleClick.AddDynamic(this, &UGameHUD::OnBackPackDoubleClick);
	Belt->OnDoubleClick.AddDynamic(this, &UGameHUD::OnBeltDoubleClick);
	EquipScreen->OnDoubleClick.AddDynamic(this, &UGameHUD::OnEquipmentDoubleClick);
}

void UGameHUD::SetCharacter(ADragAndDropCharacter* ch)
{
	Character = ch;

	BackPack->SetInventory(&ch->BackPack);
	Belt->SetInventory(&ch->Belt);
	EquipScreen->SetCharacter(ch);
}

void UGameHUD::OnBackPackDoubleClick(int index)
{
	if (Character.IsValid() && Character->BackPack.Items.IsValidIndex(index))
	{
		URPGObject* obj = Character->BackPack.Items[index].Item;
		if (obj)
		{
			switch (obj->ItemType)
			{
			case Potion:
			{
				for (int32 swapIndex = 0; swapIndex < Character->Belt.Items.Num(); ++swapIndex)
				{
					if (Character->Belt.Items[swapIndex].Item == nullptr)
					{
						Character->Belt.Items[swapIndex].Item = Character->BackPack.Items[index].Item;
						Character->BackPack.Items[index].Item = nullptr;
						BackPack->Refresh();
						Belt->Refresh();
						return;
					}
				}
			}
			break;
			case Helmet:
			{
				Character->BackPack.Items[index].Item = Character->EquippedHelmet;
				EquipScreen->SetObject(0, obj);
				BackPack->Refresh();
			}
			break;
			case Weapon:
			{
				Character->BackPack.Items[index].Item = Character->EquippedWeapon;
				EquipScreen->SetObject(1, obj);
				BackPack->Refresh();
			}
			break;
			case Scroll:
			{
				Character->BackPack.Items[index].Item = Character->EquippedScroll;
				EquipScreen->SetObject(2, obj);
				BackPack->Refresh();
			}
			break;
			}
		}
	}
}

void UGameHUD::OnBeltDoubleClick(int index)
{
	if (Character.IsValid() && Character->Belt.Items.IsValidIndex(index))
	{
		for (int32 swapIndex = 0; swapIndex < Character->BackPack.Items.Num(); ++swapIndex)
		{
			if (Character->BackPack.Items[swapIndex].Item == nullptr)
			{
				Character->BackPack.Items[swapIndex].Item = Character->Belt.Items[index].Item;
				Character->Belt.Items[index].Item = nullptr;
				BackPack->Refresh();
				Belt->Refresh();
				return;
			}
		}
	}
}

void UGameHUD::OnEquipmentDoubleClick(int index)
{
	if (Character.IsValid())
	{
		for (int32 swapIndex = 0; swapIndex < Character->BackPack.Items.Num(); ++swapIndex)
		{
			if (Character->BackPack.Items[swapIndex].Item == nullptr)
			{
				Character->BackPack.Items[swapIndex].Item = EquipScreen->GetObject(index);
				EquipScreen->SetObject(index, nullptr);
				BackPack->Refresh();
				return;
			}
		}
	}
}
