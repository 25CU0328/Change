// Fill out your copyright notice in the Description page of Project Settings.


#include "GroundObject.h"
#include "Change/CollisionType.h"
#include "Change/MainCharacter.h"


// 毎フレームの更新処理
void AGroundObject::Tick(float DeltaTime)
{
	UE_LOG(
		LogTemp,
		Warning,
		TEXT(" AGroundObject::Tick")
	);
	if (BackToNormalCounter <= 0)
		return;



	BackToNormalCounter -= DeltaTime;

	if (BackToNormalCounter <= 0)
	{
		UpdateState(ObjectState::Normal);
	}
}

// ゲーム開始時の処理
void AGroundObject::BeginPlay()
{
	Super::BeginPlay();

	UpdateState(ObjectState::Normal);
}

// スプライトを更新する
void AGroundObject::UpdateState(ObjectState NewState)
{
	// すでに同じ状態の場合は処理しない
	if(CurrentState == NewState)
		return;

	switch (NewState)
	{
	case ObjectState::Normal:
		SpriteComponent->SetVisibility(false);
		break;
	case ObjectState::Found:
		SpriteComponent->SetVisibility(true);
		SpriteComponent->SetSprite(FoundSprite);
		break;
	case ObjectState::Dig:
		SpriteComponent->SetVisibility(true);
		SpriteComponent->SetSprite(DivedSprite);
		break;
	}

	CurrentState = NewState;
	UE_LOG(
		LogTemp,
		Warning,
		TEXT("CurrentState %d"),
		CurrentState
		);
}

// ギミックの起動
void AGroundObject::Gimmick()
{
	UpdateState(ObjectState::Dig);
}

// 衝突開始時呼び出される
void AGroundObject::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	// プレイヤーじゃない場合は処理しない
	if (!OtherActor->ActorHasTag("Player"))
		return;

	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();

	UE_LOG(
		LogTemp,
		Warning,
		TEXT("Player Collider With ObjectType = %d,  static_cast<ECollisionChannel>(ECollisionType::Gimmick) = %d"),
		ObjectType,
		static_cast<ECollisionChannel>(ECollisionType::Gimmick)
	);

	// 探知能力のコリジョンに触れた場合の処理
	if(ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
	{
		UpdateState(ObjectState::Found);
	}
}

// 衝突終了時呼び出される
void AGroundObject::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();

	// 探知能力のコリジョンに触れた場合の処理
	if (ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
	{
		BackToNormalCounter = FoundTime;
		UE_LOG(
			LogTemp,
			Warning,
			TEXT("OverLap End Deed Endededed")
		);
	}
}