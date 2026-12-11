#pragma once

#include "AbilityBase.h"
#include "Change/Gimmick/GroundObject.h"

class FPounceAbility : public FAbilityBase
{
public:
	// コンストラクタ
	FPounceAbility(
		AMainCharacter* InMainCharacter,
		EAbilityInputType InputType
	);
	// デストラクタ
	~FPounceAbility();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;

	// 発見したオブジェクトを追加
	void AddFoundObject(AGroundObject* NewObject);

	// 発見したオブジェクトを削除
	void RemoveFoundObject(AGroundObject* NewObject);

	// 飛びかかる時の位置を計算する
	FVector GetPounceLocation(FVector p1, FVector p2, FVector p3, float t);

	// 一番近いオブジェクトを取得する
	AGroundObject* GetClosestObject();
protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;

private:
	FVector StartPos; // ジャンプ開始位置
	FVector ControlPoint; // ジャンプの制御点
	FVector EndPos; // ジャンプ終了位置

	// 発見したオブジェクトを管理する配列
	TArray<AGroundObject*> FoundObjects;

	float Progress;
};