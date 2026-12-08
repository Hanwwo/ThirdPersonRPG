// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableActor.h"
#include "ShopActor.generated.h"

/**
 * 
 */
UCLASS()
class THIRDPERSONRPG_API AShopActor : public AInteractableActor
{
	GENERATED_BODY()
	
public:
	AShopActor();

	// 부모의 Interact()를 상점 기능으로 재정의
	virtual void Interact(AActor* Interactor) override;

	virtual FText GetInteractPrompt() override;

	// 구매 시도 시, 골드 차감 (성공 시 true)
	bool TryPurchase(AActor* Buyer);

protected:
	UPROPERTY(EditAnywhere, Category = "Shop")
	int32 Price = 300;

	// 상점 창으로 띄울 위젯 
	UPROPERTY(EditAnywhere, Category = "Shop")
	TSubclassOf<class UShopWidget> ShopWidgetClass;

	// 생성된 상점 창 (한 번 생성하고 재사용)
	UPROPERTY()
	class UShopWidget* ShopWidget;
};
