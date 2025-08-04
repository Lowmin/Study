// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyMovingBox.generated.h"

UCLASS()
class STUDY_API AMyMovingBox : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* mesh{};
	FVector dir{};
	float remainDist{};
public:	
	// Sets default values for this actor's properties
	AMyMovingBox();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;	
public:		
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
