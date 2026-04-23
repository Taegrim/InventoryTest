#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Item.h"
#include "ItemData.h"
#include "Inventory.generated.h"


UCLASS()
class INVENTORYTEST_API UInventory : public UObject
{
	GENERATED_BODY()
	
public:
	UInventory();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(const FName& ItemID, int32 Count = 1);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void PrintItemInfo(int32 Index) const;
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TryUseItem(int32 Index);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool CanUseItem(int32 Index) const;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TMap<FName, FItemData> ItemDatabase;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FItem> Items;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TSet<FName> Titles;
	
private:
	void InitializeItemDataBase();
	void InitializeItems();
	
    FString GetItemTypeString(EItemType ItemType) const;
	
	void PrintInventory();
	void PrintTitles();
};
