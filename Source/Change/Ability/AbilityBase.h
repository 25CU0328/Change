#pragma once

#include "CoreMinimal.h"
#include "AbilityType.h"
#include "AbilityInputType.h"
#include "Change/MainCharacter.h"
#include "PaperSpriteComponent.h"
#include "AbilityBase.generated.h"

// 能力を定義するクラスの基底クラス
UCLASS(Abstract)
class CHANGE_API UAbilityBase : public UObject
{
	GENERATED_BODY()

public:
	UAbilityBase();

	// 初期化処理
	virtual void Initialize(AMainCharacter* Owner, EAbilityInputType InputType)
	{
		MainCharacter = Owner;
		ActivateInputType = InputType;
	}

	// 終了時処理
	virtual void Terminate(){}

	// 毎フレーム更新する処理
	virtual void Tick(double DeltaTime);
public:
	// 能力を発動する
	void Activate();
	// 能力を解除する
	void Deactivate();

	// 発動中かどうか
	bool IsActivating() const { return bIsActivating; }

	// クールダウン中かどうか
	bool IsOnCoolDown() const { return CoolDownCounter > 0; }
	
	// 能力が発動可能かどうか
	bool IsActivatable() const
	{
		return MainCharacter != nullptr
			&& !IsActivating()
			&& !IsOnCoolDown();
	}

	// 能力の種類を取得する
	EAbilityType GetAbilityType() const { return AbilityType; }

	// 発動するための入力種類を取得する
	EAbilityInputType GetActivateInputType() const { return ActivateInputType; }

protected:
	virtual void OnActivate() {}
	virtual void OnDeactivate() {}

protected:
	// 能力の種類
	EAbilityType AbilityType = EAbilityType::None;
	EAbilityInputType ActivateInputType;

	// 能力の発動時間
	float ActivateTime = 0;
	// 次の発動まで必須のクールダウン
	float CoolDownTime = 0;
	// 能力が発動中かを表すフラグ
	bool bIsActivating = false;

	// 所有者
	UPROPERTY()
	AMainCharacter* MainCharacter;
private:
	// 能力発動のカウンター
	float ActivateCounter = 0;
	// クールダウンのカウンター
	float CoolDownCounter = 0;
};