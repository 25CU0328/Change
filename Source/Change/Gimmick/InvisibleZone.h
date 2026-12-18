// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "Components/BoxComponent.h"
#include "PaperSpriteComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

#include "PaperTileMapComponent.h"
#include "PaperTileMapActor.h"

#include "Change/MainCharacter.h"
#include "InvisibleZone.generated.h"

UCLASS()
class CHANGE_API AInvisibleZone : public AActor
{
	GENERATED_BODY()

public:
	// コンストラクタ
	AInvisibleZone();

protected:
	// ゲーム開始時又は生成された時に呼ばれた処理
	virtual void BeginPlay() override;

	// 毎フレーム呼ばれる処理
	virtual void Tick(float DeltaTime) override;
protected:
	// 接触し始めた時に呼ばれるイベント関数
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	// 離れ始めた時に呼ばれるイベント関数
	UFUNCTION()
	void OnOverlapEnd(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex
	);

	// ルームリセット時の処理
	void OnRoomReset(const FString& EventName, const FString& Param);

protected:
	// ボックスコライダー
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UBoxComponent> BoxComponent;
	// スプライトコンポーネント
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UPaperSpriteComponent> SpriteComponent;
	// ルートシーンコンポーネント
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> RootSceneComponent;
	// マスクマテリアルのインスタンス
	TObjectPtr<UMaterialInstanceDynamic> MaskMaterialInstance;

	TObjectPtr<AMainCharacter> MainCharacter;

	// ルームのタイルマップ
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	TObjectPtr<UPaperTileMapComponent> Tilemap;

protected:
	const float TileSize = 32.0f;
	// マスクマテリアル
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UMaterial> MaskMaterial;

	// 効果が適応されたかのフラグ
	bool bIsApplyEffect;
	// 探知能力で探知されたか
	bool bIsDetectedBySearchAbility;
	// プレイヤーは今範囲内にいるかのフラグ
	bool bIsPlayerInside;

	// 表示時間
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float revealTime = 2.0f;

	float revealCounter = 0.0f;

	// マスクの表示範囲
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float NormalDisplayRange = 1.0f;

	

	// マスクの表示範囲
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FoxDisplayRange = 1.0f;

	// 探知能力を使用する時の表示範囲
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SearchDisplayRange = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BoaderGradationRange = 1.0f;

	// 表示範囲外グラデーションをする範囲
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GradationRange = 10.0f;
};
