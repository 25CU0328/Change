#pragma once

#include "AbilityBase.h"

class FJumpAbility : public FAbilityBase
{
public:
	// コンストラクタ
	FJumpAbility(
		AMainCharacter* InMainCharacter,
		EAbilityInputType InputType
	);
	// デストラクタ
	~FJumpAbility();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;
protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;


	FVector GetJumpLocation(FVector p1, FVector p2, FVector p3, float t);
private:
	FVector Start_Jump; // ジャンプ開始位置
	FVector Controlpoint; // ジャンプの制御点
	FVector End_Jump; // ジャンプ終了位置

	float JumpDistance = 48.0f; // ジャンプ距離

	// スケール補間を行う時の速度
	float ScaleInterpSpeed = 0.35f;

	float Progress = 0.0f; // ジャンプの進行度
};