// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GimmickBase.h"
#include "Water.generated.h"

/**
 * 
 */
UCLASS()
class CHANGE_API AWater : public AGimmickBase
{
	GENERATED_BODY()

public:
	// 毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;

protected:
	// 衝突開始時呼び出される
	virtual void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	)override;

	// 衝突終了時呼び出される
	virtual void OnOverlapEnd(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	)override;;

	// 対象の動物かどうかチェック
	virtual bool IsAnimalcheck(ETransformState etrasnformstate)override;

public:
	// ギミックの能力
	virtual void Gimmick()override;

private:
	// 送信するイベント種類
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event", meta = (AllowPrivateAccess = "true"))
	EGameEvent PressedEvent;

	// 送信するイベントのメッセージ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event", meta = (AllowPrivateAccess = "true"))
	FString PressedEventMessage;

};