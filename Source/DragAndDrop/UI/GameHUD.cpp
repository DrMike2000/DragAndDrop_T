// Fill out your copyright notice in the Description page of Project Settings.


#include "DragAndDrop/UI/GameHUD.h"
#include "DragAndDrop/UI/RPGEquipScreen.h"
#include "DragAndDrop/UI/InventoryUI.h"
#include "DragAndDrop/DragAndDropCharacter.h"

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
   if (ch)
   {
      BackPack->SetInventory(&ch->BackPack);
      Belt->SetInventory(&ch->Belt);
      EquipScreen->SetCharacter(ch);
   }
}

void UGameHUD::OnBackPackDoubleClick(int index)
{
   //depends on the type of item...
   if (Character.IsValid() && Character->BackPack.Items.IsValidIndex(index))
   {
      FInventoryItem& bpItem = Character->BackPack.Items[index];
      URPGObject* obj = bpItem.Item;
      if (obj)
      {
         const int bpStacks = FMath::Max(1, bpItem.Stacks);
         auto TryEquipFromBackPack = [&](int equipIndex, URPGObject* currentlyEquipped)
         {
            if (bpStacks > 1)
            {
               // Non-stacking equipment slot: only allow equipping 1 stack into an empty slot
               if (currentlyEquipped == nullptr)
               {
                  bpItem.Stacks = bpStacks - 1;
                  EquipScreen->SetObject(equipIndex, obj);
                  BackPack->Refresh();
               }
            }
            else
            {
               bpItem.Item = currentlyEquipped;
               bpItem.Stacks = currentlyEquipped ? 1 : 0;
               EquipScreen->SetObject(equipIndex, obj);
               BackPack->Refresh();
            }
         };

         switch (obj->ItemType)
         {
         case Potion:
         {
            // First try to stack onto an identical potion already in the belt
            for (int swapIndex = 0; swapIndex < Character->Belt.Items.Num(); swapIndex++)
            {
               if (Character->Belt.Items[swapIndex].Item == obj)
               {
                  Character->Belt.Items[swapIndex].Stacks = FMath::Max(1, Character->Belt.Items[swapIndex].Stacks) + bpStacks;
                  bpItem.Item = nullptr;
                  bpItem.Stacks = 0;
                  BackPack->Refresh();
                  Belt->Refresh();
                  return;
               }
            }
            // Otherwise move into the first empty slot in the belt
            for (int swapIndex = 0; swapIndex < Character->Belt.Items.Num(); swapIndex++)
            {
               if (Character->Belt.Items[swapIndex].Item == nullptr)
               {
                  Character->Belt.Items[swapIndex].Item = obj;
                  Character->Belt.Items[swapIndex].Stacks = bpStacks;
                  bpItem.Item = nullptr;
                  bpItem.Stacks = 0;
                  BackPack->Refresh();
                  Belt->Refresh();
                  return;
               }
            }
         }
         break;
         case Helmet:
         {
            TryEquipFromBackPack(0, Character->EquippedHelmet);
         }
         break;
         case Weapon:
         {
            TryEquipFromBackPack(1, Character->EquippedWeapon);
         }
         break;
         case Scroll:
         {
            TryEquipFromBackPack(2, Character->EquippedScroll);
         }
         break;
         }
      }
   }
}

void UGameHUD::OnBeltDoubleClick(int index)
{
   // move clicked item from belt into a slot in the backpack
   if (Character.IsValid() && Character->Belt.Items.IsValidIndex(index))
   {
      FInventoryItem& beltItem = Character->Belt.Items[index];
      URPGObject* obj = beltItem.Item;
      if (!obj)
         return;

      const int beltStacks = FMath::Max(1, beltItem.Stacks);

      // First try to stack onto an identical item in the backpack
      for (int swapIndex = 0; swapIndex < Character->BackPack.Items.Num(); swapIndex++)
      {
         if (Character->BackPack.Items[swapIndex].Item == obj)
         {
            Character->BackPack.Items[swapIndex].Stacks = FMath::Max(1, Character->BackPack.Items[swapIndex].Stacks) + beltStacks;
            beltItem.Item = nullptr;
            beltItem.Stacks = 0;
            BackPack->Refresh();
            Belt->Refresh();
            return;
         }
      }

      for (int swapIndex = 0; swapIndex < Character->BackPack.Items.Num(); swapIndex++)
      {
         if (Character->BackPack.Items[swapIndex].Item == nullptr)
         {
            Character->BackPack.Items[swapIndex].Item = obj;
            Character->BackPack.Items[swapIndex].Stacks = beltStacks;
            beltItem.Item = nullptr;
            beltItem.Stacks = 0;
            BackPack->Refresh();
            Belt->Refresh();
            return;
         }
      }
   }
}

void UGameHUD::OnEquipmentDoubleClick(int index)
{
   // move clicked item from equipment into a slot in the backpack
   if (Character.IsValid())
   {
      URPGObject* eqObj = EquipScreen->GetObject(index);
      if (!eqObj)
         return;

      // First try to stack onto an identical item in the backpack
      for (int swapIndex = 0; swapIndex < Character->BackPack.Items.Num(); swapIndex++)
      {
         if (Character->BackPack.Items[swapIndex].Item == eqObj)
         {
            Character->BackPack.Items[swapIndex].Stacks = FMath::Max(1, Character->BackPack.Items[swapIndex].Stacks) + 1;
            EquipScreen->SetObject(index, nullptr);
            BackPack->Refresh();
            return;
         }
      }

      for (int swapIndex = 0; swapIndex < Character->BackPack.Items.Num(); swapIndex++)
      {
         if (Character->BackPack.Items[swapIndex].Item == nullptr)
         {
            Character->BackPack.Items[swapIndex].Item = eqObj;
            Character->BackPack.Items[swapIndex].Stacks = 1;
            EquipScreen->SetObject(index, nullptr);
            BackPack->Refresh();
            return;
         }
      }
   }
}
