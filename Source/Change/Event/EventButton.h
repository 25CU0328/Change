// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Change/Event/EGameEvent.h"
#include "EventButton.generated.h"

class UButton;
class UTextBlock;
class UImage;
class UPaperSprite;
// 押されたらイベントを送信するボタン
UCLASS()
class CHANGE_API UEventButton : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// ボタンに表示するスプライトを設定する
	UFUNCTION()
	void SetButtonSprite(UPaperSprite* NewSprite);

protected:
	// Designerで設定するボタンの表示文字
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	FText DisplayText;

	// ボタンに使用するスプライト
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TObjectPtr<UPaperSprite> ButtonSprite;

	// ボタン
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button;

	// ボタンの画像
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> ButtonImage;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ButtonText;

protected:
	virtual void NativePreConstruct() override;

	// 送信するイベントの種類
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Event")
	EGameEvent EventType;

	// イベントメッセージ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game Event")
	FString EventMessage;

	// ボタンが押された時に呼び出される関数
	UFUNCTION()
	void OnButtonClicked();
};
