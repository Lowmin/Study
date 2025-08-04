// Fill out your copyright notice in the Description page of Project Settings.


#include "MyMovingBox.h"

// Sets default values
AMyMovingBox::AMyMovingBox()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MESH"));
	mesh->SetupAttachment(RootComponent);

	//스태틱 메쉬 리소스 로드	
	ConstructorHelpers::FObjectFinder<UStaticMesh> res(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (res.Succeeded())
	{
		mesh->SetStaticMesh(res.Object);
	}

	ConstructorHelpers::FObjectFinder<UMaterial> mat(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (mat.Succeeded())
	{
		mesh->SetMaterial(0, mat.Object);
	}
}

// Called when the game starts or when spawned
void AMyMovingBox::BeginPlay()
{
	Super::BeginPlay();
	dir = mesh->GetUpVector();//GetActorUpVector();
	remainDist = 500.0f;
}

// Called every frame
void AMyMovingBox::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	float delta = 200.0f * DeltaTime;
	if (delta > remainDist)
	{
		delta = remainDist;
	}
	AddActorWorldOffset(dir * delta);
	remainDist -= delta;
	if (FMath::IsNearlyEqual(remainDist, 0.0f))
	{
		dir = -dir;
		remainDist = 500.0f;
	}
}

