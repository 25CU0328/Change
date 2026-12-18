#pragma once

#include "AbilityBase.h"

class FShotAbility : public FAbilityBase
{
public:
	//コンストラクタ
	FShotAbility(
		AMainCharacter* InMainCharacter,
		EAbilityInputType InputType
	);
	// デストラクタ
	~FShotAbility();

	// 毎フレームの更新処理
	void Tick(double DeltaTime) override;

protected:
	// 能力発動時の処理
	void OnActivate() override;
	// 能力解除時の処理
	void OnDeactivate() override;

private:
	// タイマー
	float mTimer;
};