#pragma once

#include "AbilityBase.h"
#include "SuctionAbility.generated.h"

UCLASS()
class CHANGE_API USuctionAbility : public UAbilityBase
{
	GENERATED_BODY()

public:
	USuctionAbility();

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