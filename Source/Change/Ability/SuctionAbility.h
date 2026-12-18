#pragma once

#include "AbilityBase.h"

class FSuctionAbility : public FAbilityBase
{
public:
	//コンストラクタ
	FSuctionAbility(
		AMainCharacter* InMainCharacter,
		EAbilityInputType InputType
	);
	// デストラクタ
	~FSuctionAbility();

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