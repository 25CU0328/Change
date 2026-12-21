
#include "AbilityBase.h"

UAbilityBase::UAbilityBase()
	: MainCharacter(nullptr)
	, ActivateInputType(EAbilityInputType::None)
{
}

// 毎フレーム更新する処理
void UAbilityBase::Tick(double DeltaTime)
{
    if (bIsActivating && ActivateTime > 0.0f)
    {
        ActivateCounter = FMath::Max(
            ActivateCounter - DeltaTime,
            0.0f
        );

        // 時間切れ
        if (ActivateCounter <= 0.0f)
        {
            Deactivate();
        }
    }

    if (!bIsActivating && CoolDownTime > 0.0f && IsOnCoolDown())
    {
        CoolDownCounter = FMath::Max(
            CoolDownCounter - DeltaTime,
            0.0f
        );
    }
}

// 能力を発動する
void UAbilityBase::Activate()
{
    if (!IsActivatable())
    {
        return;
    }

    bIsActivating = true;
    ActivateCounter = ActivateTime;

    OnActivate();
}

// 能力を解除する
void UAbilityBase::Deactivate()
{
    if (!IsActivating())
    {
        return;
    }

    OnDeactivate();

    bIsActivating = false;
    CoolDownCounter = CoolDownTime;
}
