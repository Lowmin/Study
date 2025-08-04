// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Study.h"
#include "BattleTarget.h"
#include "CPP_RPG_Player.generated.h"

class UCapsuleComponent;

UCLASS()
class STUDY_API ACPP_RPG_Player : public APawn, public IBattleTarget
{
	GENERATED_BODY()
private:
	UPROPERTY()
	UCapsuleComponent* capsuleCom{};
	UPROPERTY()
	USkeletalMeshComponent* skMesh{};
	UPROPERTY(EditAnywhere)
	float moveSpd = 200.0f;
	FVector moveDir{};
	float remainDist{};
	float stopDist = 0.1f;
	float rotDir{};
	float remainAngle{};
	bool isBattle = false;
	AActor* attackTarget{};
	TArray<FVector> pathPoints;
	int pathIndex{};

	void UpDown(float v);
	void LeftRight(float v);
public:
	// Sets default values for this pawn's properties
	ACPP_RPG_Player();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void PossessedBy(AController* NewController) override;

	void OnMoveToPos(FVector pos);

	FVector GetLocation_Implementation();

	void TakeDamage_Implementation(float dmg);

	void OnBattle(AActor* act);
};
