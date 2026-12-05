// Fill out your copyright notice in the Description page of Project Settings.

#include "MainCharacter.h"
#include "Kismet/KismetSystemLibrary.h" 
#include "Kismet/GameplayStatics.h" 

// プレイヤーコントローラーのクラスを使うため
#include "Player/MainCharacterController.h"		
#include "Gimmick/Stone.h"

// PaperZDアニメションをコントロールするためインクルード
#include "PaperZDCharacter.h"
#include "PaperZDAnimationComponent.h"
#include "PaperZDAnimInstance.h"

// Boxコンポーネント
#include "Components/BoxComponent.h"

// UCharacterMovementComponent を使うためのヘッダー
#include "GameFramework/CharacterMovementComponent.h" 
#include "PaperSpriteComponent.h"
#include "PaperSprite.h"

// イベントを受けるためにインクルード
#include "Change/Event/GameEventSubsystem.h"

#define JUMP_HEIGHT (m_jumpTime * m_jumpTime * ( -980.f) / 2 ) + ( m_jumpTime * 450.f )

// Sets default values
AMainCharacter::AMainCharacter()
	:m_bUesingAbility(false)
	, bIsPushingStone(false)
	, StopMove(false)
	, ForwardVector(0, 0, 0)
	, m_posBeforeJump(0, 0, 0)
	, m_jumpTime(0.f)
	, m_bJumping(false)
	, m_nowJumpHeight(0.f)
	, Start_Jump(0, 0, 0)
	, Controlpoint_Jump(0, 0, 0)
	, End_Jump(0, 0, 0)
	, DashGauge(0.f)
	, bDashing(false)
	, DashTime(0.f)
	, CurrentSpeed(0.f)
	, bChargeing(false)
	, ChargeThreshold(70.f)
	, bintovergrownPath(false)
	, Movementvector(0.f, 0.f)
	, bDive(false)
	, bDiving(false)
	, bDiveset(false)
	, StartDive(0.f,0.f,0.f)
	, EndDive(0.f, 0.f, 0.f)
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// デストラクター
AMainCharacter::~AMainCharacter()
{}

// ゲーム開始時の処理
void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();

	// プレイヤーコントローラーにキャストできないなら処理しない
	auto* playerController = Cast<AMainCharacterController>(Controller);
	if (!playerController)
		return;

	// 入力を有効にする
	EnableInput(playerController);

	// 移動処理を行うためのコンポーネントを取得する
	MovementComponent = GetCharacterMovement();

	// アニメーションコンポネントを取得する
	AnimationComponent = FindComponentByClass<UPaperZDAnimationComponent>();

	SpriteComponent = FindComponentByClass<UPaperSpriteComponent>();

	auto EventManager = GetGameInstance()->GetSubsystem<UGameEventSubsystem>();
	EventManager->Register<AMainCharacter>(
		EGameEvent::RoomReset,
		this,
		&AMainCharacter::OnRoomReset
	);

	// 各状態の初期化
	InitPlayerStatus();

	ApplyCharacterFormData();
}

// Called every frame
void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 状態の更新
	UpdatePlayerState();

	// ジャンプの更新
	UpdateJump(DeltaTime);

	// ダッシュの更新
	UpdateDash(DeltaTime);

	// 突撃中の更新
	UpdateCharge();

	UpdateElephantUbility(DeltaTime);
}

// Called to bind functionality to input
void AMainCharacter::SetupPlayerInputComponent(UInputComponent* _playerInputComponent)
{
	Super::SetupPlayerInputComponent(_playerInputComponent);
}

// プレイヤーの移動処理
void AMainCharacter::UpdateMovement(const FVector2f& MovementVector)
{
	// MovementComponentが取得できない場合は処理しない
	if (!MovementComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("Cant Find MovementComponent!"));
		return;
	}
	if (bintovergrownPath)
	{
		SetOvergrownPathvector(MovementVector);
		return;
	}


	if (StopMove)
	{
		return;
	}

	if (MovementVector.X != 0.0f)
	{
		if (MovementComponent->Velocity.Y != 0.0f)
		{
			// 移動を停止）
			MovementComponent->StopMovementImmediately();
		}
		// キャラクターの右方向に移動する
		if (m_bUesingAbility)
		{
			if ((MovementVector.X != MovementConstraint.X ||
				MovementVector.Y != MovementConstraint.Y) &&
				MovementConstraint != FVector::ZeroVector
				)
			{

				UE_LOG(
					LogTemp,
					Warning,
					TEXT("MovementVector:(%.1f, %.1f), MovementConstraint:(%.1f, %.1f)"),
					MovementVector.X,
					MovementVector.Y,
					MovementConstraint.X,
					MovementConstraint.Y
				);
				return;
			}

		}


		AddMovementInput(FVector(1, 0, 0), MovementVector.X);
	}
	else if (MovementVector.Y != 0.0f)
	{
		if (MovementComponent->Velocity.X != 0.0f)
		{
			// 移動を停止）
			MovementComponent->StopMovementImmediately();
		}

		// キャラクターの右方向に移動する
		if (m_bUesingAbility)
		{
			if (m_bUesingAbility)
			{
				if ((MovementVector.X != MovementConstraint.X ||
					MovementVector.Y != MovementConstraint.Y) &&
					MovementConstraint != FVector::ZeroVector
					)
				{

					UE_LOG(
						LogTemp,
						Warning,
						TEXT("MovementVector:(%.1f, %.1f), MovementConstraint:(%.1f, %.1f)"),
						MovementVector.X,
						MovementVector.Y,
						MovementConstraint.X,
						MovementConstraint.Y
					);
					return;
				}
			}
		}

		// キャラクターの前方向に移動する
		AddMovementInput(FVector(0, -1, 0), MovementVector.Y);
	}
}


// プレイヤーの向きを更新する
void AMainCharacter::UpdateDirection(const FVector2f& MovementVector)
{
	if (StopMove)
	{
		return;
	}

	// 水平方向の入力を優先する
	if (FMath::Abs(MovementVector.X) != 0.0f)
	{
		if (MovementVector.X >= 0.0f)
		{
			PlayerDirection = EPlayerDirection::Right;
		}
		else if (MovementVector.X < 0.0f)
		{
			PlayerDirection = EPlayerDirection::Left;
		}
	}
	else
	{
		if (MovementVector.Y > 0.0f)
		{
			PlayerDirection = EPlayerDirection::Up;
		}
		else if (MovementVector.Y < 0.0f)
		{
			PlayerDirection = EPlayerDirection::Down;
		}
	}
}

// 各プレイヤーステータスの初期化
void AMainCharacter::InitPlayerStatus()
{
	// プレイヤーの状態をアイドル状態に初期化
	CurrentPlayerState = EPlayerState::Idle;

	// プレイヤーの向きを右に初期化
	PlayerDirection = EPlayerDirection::Right;

	//　変身の状態を人間に初期化
	TransformState = ETransformState::Human;

	// 移動制限を初期化する
	MovementConstraint = FVector::ZeroVector;

	bIsPushingStone = false;

	m_bJumping = false;

	m_bUesingAbility = false;
}

// プレイヤー状態を更新する
void AMainCharacter::UpdatePlayerState()
{
	if (bDiving) {
		CurrentPlayerState = EPlayerState::UseAbility;
	}
	else
	{
		// 移動中かどうかで状態を更新する
		if (!FMath::IsNearlyZero(MovementComponent->Velocity.X) ||
			!FMath::IsNearlyZero(MovementComponent->Velocity.Y)
			)
		{
			CurrentPlayerState = EPlayerState::Move;
		}
		else
		{
			CurrentPlayerState = EPlayerState::Idle;
		}
	}
}

// 変身データを更新する
void AMainCharacter::ApplyCharacterFormData()
{
	// データ名を取得する
	const UEnum* EnumPtr = StaticEnum<ETransformState>();

	FName TargetRowName = FName(
		EnumPtr->GetNameStringByValue(
			static_cast<int64>(TransformState)
		)
	);
	if (TargetRowName.IsNone())
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid TransformState!"));
		return;
	}

	FAnimalFormData* Data = AnimalFormDataTable->FindRow<FAnimalFormData>(
		TargetRowName,
		TEXT("GetAnimalFormData"),
		false
	);
	if (!Data)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to find animal form data for state: %s"), *TargetRowName.ToString());
		return;
	}

	CurrentFormData = *Data;
	
	// アニメーションインスタンスを設定する
	AnimationComponent->SetAnimInstanceClass(
		CurrentFormData.AnimationInstance
	);

	MovementComponent->MaxWalkSpeed = CurrentFormData.WalkMaxSpeed;
	MovementComponent->BrakingDecelerationWalking = CurrentFormData.Deceleration;
	MovementComponent->MaxAcceleration = CurrentFormData.Acceleration;
}

// 変身状態を設定する
void AMainCharacter::SetTransformState(ETransformState NewState)
{
	TransformState = NewState;
	
	UE_LOG(LogTemp, Warning, TEXT("TransformState: %s"), *UEnum::GetValueAsString(TransformState));

	// 変身後のデータを適用する
	ApplyCharacterFormData();
}

// 猪に変身したときの処理
void AMainCharacter::UpdateTransformBoar()
{
	if (m_bJumping|| bDiving)
		return;

	TransformState = ETransformState::Boar;

	// 変身後のデータを適用する
	ApplyCharacterFormData();
}

// 兎に変身したときの処理
void AMainCharacter::UpdateTransformRabbit()
{
	if (m_bJumping || bIsPushingStone|| bDiving)
		return;

	TransformState = ETransformState::Rabbit;

	// 変身後のデータを適用する
	ApplyCharacterFormData();
}

// 熊に変身したときの処理
void AMainCharacter::UpdateTransformElephant()
{
	if (m_bJumping || bIsPushingStone|| bDiving)
		return;

	TransformState = ETransformState::Elephant;

	// 変身後のデータを適用する
	ApplyCharacterFormData();
}

// 変身状態を解除するときの処理
void AMainCharacter::UpdateTransformCancel()
{
	if (m_bJumping || bIsPushingStone|| bDiving)
		return;

	TransformState = ETransformState::Human;

	// 変身後のデータを適用する
	ApplyCharacterFormData();
}

// 能力を使う時の処理
void AMainCharacter::UpdateUseAbility()
{
	if (TransformState == ETransformState::Rabbit)
	{
		UpdateRabbitUbility();
	}
	else if (TransformState == ETransformState::Boar)
	{
		UseAbilityCheck();
	}
	else if (TransformState == ETransformState::Elephant)
	{
		if (UseAbilityCheck())
		{
			Diving();
		}
	}

	if (!bIsPushingStone) {
		//デバッグ確認用
		UE_LOG(LogTemp, Warning, TEXT("PLAYER not Ablity"));
		return;
	}

	if (!m_bUesingAbility)
	{
		m_bUesingAbility = true;
	}
	else
	{
		m_bUesingAbility = false;

	}
}

// 能力が使用できるかチェック
bool AMainCharacter::UseAbilityCheck()
{

	bool Check = false;
	USkeletalMeshComponent* pMeshComp = GetMesh();
	if (pMeshComp != NULL)
	{
		ForwardVector = GetForwardVector(PlayerDirection);

		//レイを飛ばす
		//レイの始点はActorの位置
		FVector Start = GetActorLocation();
		//レイの終点はActorから前方向の一定距離
		FVector End = GetActorLocation() + ForwardVector * 50.f;

		//デバッグ確認用のラインを描画
		DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 5.0f);

		End.Y = Start.Y;

		//コリジョン判定で無視する項目を指定（今回はこのActor自分自身。thisポインタで指定）
		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActor(this);

		//ヒットした（＝コリジョン判定を受けた）オブジェクトを格納する変数
		FHitResult OutHit;

		//レイを飛ばし、全てのオブジェクトに対してコリジョン判定を行う
		//isHitは、ヒットした場合にtrueになる
		bool isHit = GetWorld()->LineTraceSingleByChannel(OutHit, Start, End,
			ECC_WorldStatic, CollisionParams);
		//ヒットするオブジェクトがある場合
		if (isHit)
		{
			//今ヒットしたActorが、持ち上げられるオブジェクトActorの場合
			if (OutHit.GetActor()->ActorHasTag("Gimmick"))
			{
				UBoxComponent* HitBoxComp = Cast<UBoxComponent>(OutHit.GetComponent());

				if (HitBoxComp)
				{
					AGimmickBase* pLiftObject = Cast<AGimmickBase>(OutHit.GetActor());
					Check = pLiftObject->IsAnimalcheck(TransformState);
					if (Check)
					{
						OutHit.GetActor()->ActorHasTag("Gimmick");
						pLiftObject->Gimmick();
					}
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Not find"));
				}
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("not gimmick"));
			}

		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Rabbut not Ablity"));
		}


	}
	return Check;
}

// 兎のアビリティ使用時の処理
void AMainCharacter::UpdateRabbitUbility()
{
	// ジャンプ中の場合は処理しない
	if (m_bJumping)
	{
		return;
	}

	// キャラクターの向きに対応する方向ベクトルを取得
	ForwardVector = GetForwardVector(PlayerDirection);

	// 現在位置を指定
	Start_Jump = GetActorLocation();
	// 現在位置とスプライトサイズと方向ベクトルを計算し着地点を計算
	End_Jump = GetActorLocation() + JumpDistance * ForwardVector;

	// ジャンプ先までの経路に障害物があるかどうかの確認
	// 障害物がある場合、は着地点を障害物の手前に設定する
	{
		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		const float CheckRadius = 5.0f;
		bool bHit = GetWorld()->SweepSingleByChannel(
			Hit,
			Start_Jump,
			End_Jump,
			FQuat::Identity,
			ECC_Visibility,
			FCollisionShape::MakeSphere(CheckRadius),
			Params
		);
		if (bHit)
		{
			UE_LOG(LogTemp, Warning, TEXT("Hit Actor: %s"), *Hit.GetActor()->GetName());
			// 着地点を障害物の手前に設定
			End_Jump = Hit.Location - ForwardVector * CheckRadius;
		}
	}

	// スタートとエンドからコントロールポイントを計算
	Controlpoint_Jump = FVector(
		(Start_Jump.X + FMath::Abs(End_Jump.Y - Start_Jump.Y) * 0.67f),
		(Start_Jump.Y - FMath::Abs(End_Jump.X - Start_Jump.X) * 0.67f),
		Start_Jump.Z + 2.0f
	) + 10.0f;

	// ジャンプフラグをtrueにする
	m_bJumping = true;
	Alpha = 0.f;
}

// 象のアビリティ使用時の処理
void AMainCharacter::UpdateElephantUbility(float Deltatime)
{
	if (!bDive)return;

	if(!bDiveset)Diving();
	
	Alpha += Deltatime;

	float T = FMath::Clamp(Alpha, 0.0f, 1.0f);

	FVector NewLoaction = FMath::Lerp(StartDive, EndDive, T);

	if (T == 1.f)
	{
		Alpha = 0.f;
		bDive = false;
		bDiveset = false;
		if (!bDiving)bDiving = true;
		else bDiving = false;
	}
	SetActorLocation(NewLoaction);
}

// 潜水時の処理
void AMainCharacter::Diving()
{
	ForwardVector = GetForwardVector(PlayerDirection);
	// 現在位置を指定
	StartDive = GetActorLocation();
	// 現在位置とスプライトサイズと方向ベクトルを計算し着地点を計算
	EndDive = StartDive + 50.f * ForwardVector;
	bDiveset = true;
}

// プレイヤーの向きに対応する方向ベクトルを取得する
FVector AMainCharacter::GetForwardVector(EPlayerDirection _playerdirection)
{
	FVector vector(0, 0, 0);
	switch (_playerdirection)
	{
	case EPlayerDirection::Up:
		vector = FVector(0, -1, 0);
		break;
	case EPlayerDirection::Down:
		vector = FVector(0, 1, 0);
		break;
	case EPlayerDirection::Right:
		vector = FVector(1, 0, 0);
		break;
	case EPlayerDirection::Left:
		vector = FVector(-1, 0, 0);
		break;
	}

	return vector;
}

// ルームリセット時呼び出されるメソッド
void AMainCharacter::OnRoomReset(const FString& Message)
{
	// 各ステータスの初期化
	InitPlayerStatus();

	// 変身データを更新する
	ApplyCharacterFormData();
}

//ジャンプ処理
void AMainCharacter::UpdateJump(float Deltatime)
{
	if (m_bJumping)
	{
		//ジャンプ量を計算
		m_nowJumpHeight = JUMP_HEIGHT;

		Alpha += Deltatime;
		float T = FMath::Clamp(Alpha, 0.0f, 1.0f);
		FVector NewLocation = Jump(Start_Jump, Controlpoint_Jump, End_Jump, T);
		SetActorLocation(NewLocation);

		if (T == 1.f)
		{
			m_bJumping = false;
			Alpha = 0.f;
		}
	}
}

// ダッシュ使用時の処理
void AMainCharacter::UpdateUseDash()
{
	if (!bDashing)
	{
		// データを取得する
		UE_LOG(LogTemp, Warning, TEXT("DashMaxSpeed"));
		MovementComponent->MaxWalkSpeed = CurrentFormData.DashMaxSpeed;
		MaxSpeed = CurrentFormData.DashMaxSpeed;
	}

	// イノシシなのか判定
	if (TransformState == ETransformState::Boar) 
	{ 
		bDashing = true; 
	}
}

// ダッシュ中の処理
void AMainCharacter::UpdateDash(float Deltatime)
{
	if (bDashing)
	{
		// 動いていなかったらダッシュを解除する
		if (CurrentPlayerState != EPlayerState::Move) { bDashing = false; }
		CurrentSpeed = GetVelocity().Size2D();

		if (bintovergrownPath)
		{
			UpdatePath(Movementvector);
		}

		// ダッシュゲージが100%になるまで計算
		if (DashGauge <= 100.f)
		{
			DashGauge = (CurrentSpeed / MaxSpeed) * 100.f;
			UE_LOG(LogTemp, Warning, TEXT("Floatの値: %f"), DashGauge);

		}
		// 50%を超えたら突撃中にする
		if (DashGauge > ChargeThreshold)
		{
			bChargeing = true;
			UpdateCharge();
			UE_LOG(LogTemp, Warning, TEXT("ChargeThreshold"));
		}
	}
	else
	{
		// ダッシュ状態ではないとき初期化
		CurrentSpeed = 0.f;
		MaxSpeed = 0.f;
		DashGauge = 0.f;
		bChargeing = false;
		
		MovementComponent->MaxWalkSpeed = CurrentFormData.WalkMaxSpeed;
	}
}

// 突撃中の処理
void AMainCharacter::UpdateCharge()
{
	if (bChargeing)
	{
		UseAbilityCheck();
	}
}


FVector AMainCharacter::Jump(FVector p1, FVector p2, FVector p3, float t)
{
	t = FMath::Clamp(t, 0.0f, 1.0f);

	FVector A = FMath::Lerp(p1, p2, t);
	FVector B = FMath::Lerp(p2, p3, t);
	return FMath::Lerp(A, B, t);
}

// ダッシュ中の処理
void AMainCharacter::UpdatePath(const FVector2f& MovementVector)
{
	FVector2f Speed = MovementVector;

	if (MovementVector.X != 0.0f)
	{
		if (MovementComponent->Velocity.Y != 0.0f)
		{
			AddMovementInput(FVector(1, 0, 0), Speed.X);
		}
		AddMovementInput(FVector(1, 0, 0), MovementVector.X);
	}
	else if (MovementVector.Y != 0.0f)
	{
		if (MovementComponent->Velocity.X != 0.0f)
		{
			AddMovementInput(FVector(1, 0, 0), Speed.Y);
		}

		// キャラクターの前方向に移動する
		AddMovementInput(FVector(0, -1, 0), MovementVector.Y);
	}

}

// 移動制限を設定する
void AMainCharacter::SetMovementConstraint(const FVector2f& NewConstraint)
{
	MovementConstraint = FVector(NewConstraint.X, NewConstraint.Y, 0.0f);
}

void AMainCharacter::SetOvergrownPathvector(FVector2f movementvector)
{
	if (Movementvector.X < movementvector.X)
	{
		Movementvector.X = movementvector.X;
	}
	if (Movementvector.Y < movementvector.Y)
	{
		Movementvector.Y = movementvector.Y;
	}
}