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

	// 상점 창 표시용 이름
	FText GetItemName() const;	// 물건 이름 꺼내줌

	// 상점 창 표시용 가격 
	int32 GetPrice() const;  // 가격을 꺼내 주는 함수

protected:
	// 판매할 물건 이름
	UPROPERTY(EditAnywhere, Category = "Shop")	// BP_Shop 디테일 창에서 값 적기 가능
	FText ItemName;

	UPROPERTY(EditAnywhere, Category = "Shop")
	int32 Price = 300;

	// 상점 창으로 띄울 위젯 
	UPROPERTY(EditAnywhere, Category = "Shop")
	TSubclassOf<class UShopWidget> ShopWidgetClass;

	// 생성된 상점 창 (한 번 생성하고 재사용)
	UPROPERTY()
	class UShopWidget* ShopWidget;
};
