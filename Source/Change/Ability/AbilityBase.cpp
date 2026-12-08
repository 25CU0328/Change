
#include "AbilityBase.h"

// 毎フレーム更新する処理
void FAbilityBase::Tick(double DeltaTime)
{
    if (bIsActivating && ActivateTime > 0.0f)
    {
        ActivateCounter = FMath::Max(
            ActivateCounter - DeltaTime,
            0.0f
        );

        // 限時能力自動結束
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
void FAbilityBase::Activate()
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
void FAbilityBase::Deactivate()
{
    if (!IsActivating())
    {
        return;
    }

    OnDeactivate();

    bIsActivating = false;
    CoolDownCounter = CoolDownTime;
}
