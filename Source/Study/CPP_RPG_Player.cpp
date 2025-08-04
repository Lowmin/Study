// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_RPG_Player.h"
#include "Components/CapsuleComponent.h"
#include "CPP_AnimInstance.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"

void ACPP_RPG_Player::UpDown(float v)
{
	//AddActorWorldOffset(FVector::ForwardVector * v * 200.0f * GetWorld()->DeltaTimeSeconds);
	//moveDir.X = v;
}

void ACPP_RPG_Player::LeftRight(float v)
{
	//AddActorWorldOffset(FVector::RightVector * v * 200.0f * GetWorld()->DeltaTimeSeconds);
	//moveDir.Y = v;
}

// Sets default values
ACPP_RPG_Player::ACPP_RPG_Player()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	UE_LOG(STUDY, Warning, TEXT("Create Default Pawn"));

	capsuleCom = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CAPSULE"));
	capsuleCom->SetCapsuleSize(40.f, 90.f);
	capsuleCom->SetCollisionProfileName(TEXT("PlayerPreset"));
	capsuleCom->SetupAttachment(RootComponent);

	skMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SKMESH"));
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> res(TEXT("/Game/ParagonGreystone/Characters/Heroes/Greystone/Meshes/Greystone.Greystone"));
	if (res.Succeeded())
	{
		skMesh->SetSkeletalMesh(res.Object);
	}
	static ConstructorHelpers::FClassFinder<UAnimInstance> 
		anim(TEXT("/Game/CPP_RPG/BP_CPP_AnimInst.BP_CPP_AnimInst_C"));
	if (anim.Succeeded())
	{
		skMesh->SetAnimInstanceClass(anim.Class);
	}

	skMesh->SetupAttachment(capsuleCom);
	skMesh->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	skMesh->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
}

// Called when the game starts or when spawned
void ACPP_RPG_Player::BeginPlay()
{
	Super::BeginPlay();	
}

// Called every frame
void ACPP_RPG_Player::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//moveDir.Normalize();
	//AddActorWorldOffset(moveDir.GetSafeNormal() * 200.0f * DeltaTime);

	if (remainDist > stopDist)
	{
		float delta = 200.0f * DeltaTime;
		if (delta > remainDist) delta = remainDist;
		AddActorWorldOffset(moveDir * delta);
		remainDist -= delta;
		if (FMath::IsNearlyZero(remainDist))
		{
			Cast<UCPP_AnimInstance>(skMesh->GetAnimInstance())->IsMove = false;
		}
	}

	if (remainAngle > 0.f)
	{
		float delta = 360.0f * DeltaTime;
		if (delta > remainAngle) delta = remainAngle;
		AddActorWorldRotation(FRotator(0.f, delta * rotDir, 0.f));
		remainAngle -= delta;
	}

	if (isBattle)
	{
		// 블루프린트 클래스가 상속받은 인터페이스는 형변환 불가능
		// IBattleTarget* t = Cast<IBattleTarget>(attackTarget);

		if (attackTarget->GetClass()->ImplementsInterface(UBattleTarget::StaticClass()))
		{
			FVector pos = IBattleTarget::Execute_GetLocation(attackTarget);
			OnMoveToPos(pos);
		}
	}
}

// Called to bind functionality to input
void ACPP_RPG_Player::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("Vertical"), this, &ACPP_RPG_Player::UpDown);
	PlayerInputComponent->BindAxis(TEXT("Horizontal"), this, &ACPP_RPG_Player::LeftRight);
}

void ACPP_RPG_Player::PossessedBy(AController* NewController)
{
	UE_LOG(STUDY, Warning, TEXT("Pawn Possess Start"));
	Super::PossessedBy(NewController);
	UE_LOG(STUDY, Warning, TEXT("Pawn Possess End"));
}

void ACPP_RPG_Player::OnMoveToPos(FVector pos)
{
	pathPoints.Empty();
	pathIndex = 0;

	UNavigationPath* Path = UNavigationSystemV1::FindPathToLocationSynchronously(GetWorld(), GetActorLocation(), pos);

	if (Path != nullptr && Path->IsValid() && Path->PathPoints.Num() > 1)
	{
		for (const FVector& Point : Path->PathPoints)
		{
			UE_LOG(STUDY, Log, TEXT("PathPoint: %s"), *Point.ToString());
		}
	}

	pos.Z = GetActorLocation().Z;
	moveDir = pos - GetActorLocation();
	remainDist = moveDir.Length();

	if (remainDist < stopDist)
	{
		remainDist = 0.f;
		return;
	}

	moveDir.Normalize();

	remainAngle = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(GetActorForwardVector(), moveDir)));
	rotDir = FVector::DotProduct(GetActorRightVector(), moveDir) > 0.f ? 1.f : -1.f;

	Cast<UCPP_AnimInstance>(skMesh->GetAnimInstance())->IsMove = true;
}

FVector ACPP_RPG_Player::GetLocation_Implementation()
{
	return GetActorLocation();
}

void ACPP_RPG_Player::TakeDamage_Implementation(float dmg)
{
}

void ACPP_RPG_Player::OnBattle(AActor* act)
{
	attackTarget = act;
	isBattle = true;
	stopDist = 200.f;
}