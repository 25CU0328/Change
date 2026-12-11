// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GimmickBase.h"
#include "PaperSpriteComponent.h"

#include "GroundObject.generated.h"

/**
 * 
 */
UCLASS()
class CHANGE_API AGroundObject : public AGimmickBase
{
	GENERATED_BODY()
	
	enum ObjectState
	{
		Normal,
		Found,
		Dig,
	};

public:
	// 毎フレームの更新処理
	virtual void Tick(float DeltaTime) override;
	
	// ギミックの起動
	void Gimmick();
protected:
	// ゲーム開始時の処理
	void BeginPlay();

	// スプライトを更新する
	void UpdateState(ObjectState NewState);



	// 衝突開始時呼び出される
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// 衝突終了時呼び出される
	void OnOverlapEnd(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

protected:
	UPROPERTY(EditAnywhere)
	float FoundTime = 2.0f;
	float BackToNormalCounter = 0.0f;

	ObjectState CurrentState = ObjectState::Normal;

	UPROPERTY(EditAnywhere, Category = "Sprite")
	TObjectPtr<UPaperSprite> FoundSprite;
	UPROPERTY(EditAnywhere, Category = "Sprite")
	TObjectPtr<UPaperSprite> DivedSprite;

	
};
