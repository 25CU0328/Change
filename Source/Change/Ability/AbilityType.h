#pragma once

#include "CoreMinimal.h"
#include "AbilityType.generated.h"

// 能力の種類を表す列挙型
UENUM(BlueprintType)
enum class EAbilityType : uint8
{
	None,
	Dash,
	Jump,
	Dig,
	SearchObject,
	Pounce,
	Suction,
	Shot,
};