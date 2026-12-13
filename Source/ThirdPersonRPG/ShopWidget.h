// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopWidget.generated.h"

/**
 * 
 */
UCLASS()
class THIRDPERSONRPG_API UShopWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// 상점 창 닫기 
	UFUNCTION()
	void CloseShop();

	// 상점 정보로 창 채우기
	void InitShop(class AShopActor* InShop);

protected:
	// 위젯이 화면에 생성될 때, 1회 호출 (X 버튼과 연결)
	virtual void NativeOnInitialized() override;

	// 창이 화면에 붙을 때마다 호출
	virtual void NativeConstruct() override;

	// 구매 버튼 클릭 시
	UFUNCTION()
	void OnBuyClicked();

	// 창이 키보드 입력을 받았을 때 호출 (ESC 처리)
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	// 닫기(X) 버튼 - WBP의 버튼 이름과 같아야 자동연결
	UPROPERTY(meta = (BindWidget))
	class UButton* CloseButton;

	// 물건 이름 표시
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* ItemNameText;

	// 가격 표시
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* PriceText;

	// 구매 버튼
	UPROPERTY(meta = (BindWidget))
	class UButton* BuyButton;

	// 골드 부족 문구
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* NotEnoughGoldText;

	// 이 창을 연 상점 액터
	UPROPERTY()
	class AShopActor* OwningShop;
};
