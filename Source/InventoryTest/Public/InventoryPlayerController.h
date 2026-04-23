#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InventoryPlayerController.generated.h"

class UInputAction;
class UInventory;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class INVENTORYTEST_API AInventoryPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> IMC_Inventory;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_SelectNum1;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_SelectNum2;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_SelectNum3;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_SelectNum4;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_SelectNum5;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_UseSelectedItem;
	
private:
	void OnSelectSlot1(const FInputActionValue& Value);
	void OnSelectSlot2(const FInputActionValue& Value);
	void OnSelectSlot3(const FInputActionValue& Value);
	void OnSelectSlot4(const FInputActionValue& Value);
	void OnSelectSlot5(const FInputActionValue& Value);
	void OnUseSelectedItem(const FInputActionValue& Value);

	void SelectItem(int32 Index);
	
	
	UPROPERTY()
	TObjectPtr<UInventory> Inventory;
	
	int32 SelectedIndex;
};
