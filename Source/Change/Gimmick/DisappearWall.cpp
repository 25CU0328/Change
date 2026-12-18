// Fill out your copyright notice in the Description page of Project Settings.


#include "DisappearWall.h"
#include "Change/CollisionType.h"
#include "PaperSpriteComponent.h"
// 衝突開始時呼び出される
void ADisappearWall::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	if (!OtherActor->ActorHasTag("Player"))
		return;

	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();

	// 探知能力のコリジョンに触れた場合の処理
	if (ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
	{
		SpriteComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		SpriteComponent->SetVisibility(false);
	}
}

// 衝突終了時呼び出される
void ADisappearWall::OnOverlapEnd(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
)
{
	if (!OtherActor->ActorHasTag("Player"))
		return;

	ECollisionChannel ObjectType = OtherComp->GetCollisionObjectType();

	// 探知能力のコリジョンに触れた場合の処理
	if (ObjectType == static_cast<ECollisionChannel>(ECollisionType::Gimmick))
	{
		SpriteComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

		SpriteComponent->SetVisibility(true);
	}
}