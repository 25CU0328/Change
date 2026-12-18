#pragma once

#include "AbilityBase.h"
#include "Change/Gimmick/GroundObject.h"
class FSearchAbility : public FAbilityBase
{
public:
	// コンストラクタ
	FSearchAbility(
		AMainCharacter* InMainCharacter, 
		EAbilityInputType InputType
	);
	// デストラクタ
	~FSearchAbility();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;

	// 発見したオブジェクトを追加
	void AddFoundObject(AGroundObject* NewObject);

	// 発見したオブジェクトを削除
	void RemoveFoundObject(AGroundObject* NewObject);
protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;

private:
	// スプライトの初期 Scale
	FVector SpriteInitScale = FVector(0.3f, 0.3f, 0.3f);
	// スプライトの目標 Scale
	FVector SpriteTargetScale = FVector(8.0f, 8.0f, 8.0f);

	// コライダーの初期 Scale
	FVector CollliderInitScale = FVector(1.0f, 1.0f, 1.0f);
	// コライダーの目標 Scale
	FVector ColliderTargetScale = FVector(20.0f, 20.0f, 20.0f);

	// スケール補間を行う時の速度
	float ScaleInterpSpeed = 0.35f;

	// 発見したオブジェクトを管理する配列
	TArray<AGroundObject*> FoundObjects;
};