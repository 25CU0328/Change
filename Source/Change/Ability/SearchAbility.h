#pragma once

#include "AbilityBase.h"

class FSearchAbility : public FAbilityBase
{
public:
	// コンストラクタ
	FSearchAbility(AMainCharacter* InMainCharacter);
	// デストラクタ
	~FSearchAbility();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;
protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;

private:
	// 目標 Scale
	FVector TargetScale = FVector(8.0f, 8.0f, 8.0f);

	// スケール補間を行う時の速度
	float ScaleInterpSpeed = 0.35f;
};