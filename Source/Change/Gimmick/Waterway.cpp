// Fill out your copyright notice in the Description page of Project Settings.


#include "Waterway.h"
#include "Change/ETransformState.h"
#include "Change/MainCharacter.h"

#include "Kismet/GameplayStatics.h" 
#include "Change/Event/GameEventSubsystem.h"

#include "Change/CollisionType.h"
// 毎フレームの更新処理
void AWaterway::Tick(float DeltaTime)
{
	if (IsUesAbility)
	{
		Gimmick();
	}

	if(pChara)
	{
		if(pChara->GetTransformState() != ETransformState::Elephant 
			&& !pChara->IsUsingAbilityWithType(EAbilityType::Jump)
		)
		{
			auto EventSystem = UGameplayStatics::GetGameInstance(GetWorld())->GetSubsystem<UGameEventSubsystem>();
			EventSystem->SendEvent(EGameEvent::PlayerRespawn, "");
		}
	}
}

// 衝突開始時呼び出される
void AWaterway::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor)return;

	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();
	if (ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
		return;

	if (OtherActor->ActorHasTag("Player"))
	{
		pChara = Cast<AMainCharacter>(OtherActor);
		if (pChara->GetTransformState() == ETransformState::Elephant)
		{
			pChara->SetDive(true);
		}

	}
}

// 衝突終了時呼び出される
void AWaterway::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!OtherActor)return;

	if (OtherActor->ActorHasTag("Player"))
	{
		if(!pChara) return;

		if(pChara->GetTransformState() == ETransformState::Elephant)
		{
			pChara->SetDive(false);
			pChara->SetDiving(false);
			pChara->SetPlayerState(EPlayerState::Idle);
			UE_LOG(LogTemp, Warning, TEXT("Elephant Stop Dive"));
		}

		pChara = nullptr;
	}
}

// ギミックの能力
void AWaterway::Gimmick()
{
}