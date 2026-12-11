
#include "DigAbility.h"
#include "Change/Gimmick/GroundObject.h"

// コンストラクタ
FDigAbility::FDigAbility(
	AMainCharacter* InMainCharacter,
	EAbilityInputType InputType
)
	: FAbilityBase(InMainCharacter, InputType)
{		

}

// デストラクタ
FDigAbility::~FDigAbility()
{

}

// 毎フレームの更新処理
void FDigAbility::Tick(double DeltaTime)
{

}

// 能力発動時の処理
void FDigAbility::OnActivate()
{
	auto Gimmicks = MainCharacter->GetGimmicks();

	for (auto* Gimmick : Gimmicks)
	{
		if (Cast<AGroundObject>(Gimmick) != nullptr)
		{
			Gimmick->Gimmick();
		}
	}

	bIsActivating = false;
}

// 能力解除時の処理
void FDigAbility::OnDeactivate()
{

}