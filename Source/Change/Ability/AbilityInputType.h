#pragma once

#include "CoreMinimal.h"
#include "AbilityInputType.generated.h"

// 能力の種類を表す列挙型
UENUM(BlueprintType)
enum class EAbilityInputType : uint8
{
	None,			// ボタンで発動する能力ではない
	MainAbility,	// E
	SubAbility,		// R
};