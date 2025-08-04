// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_RPG_Controller.h"
#include "CPP_RPG_Player.h"
#include "NavigationSystem.h"

void ACPP_RPG_Controller::OnClick()
{
	FHitResult res;
	TArray<TEnumAsByte<EObjectTypeQuery>> objectTypes{};
	objectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_GameTraceChannel6));
	if (GetHitResultUnderCursorForObjects(objectTypes, false, res))
	{
		ACPP_RPG_Player* player = Cast<ACPP_RPG_Player>(GetPawn());
		player->OnBattle(res.GetActor());
	}
	else if (GetHitResultUnderCursorByChannel(ETraceTypeQuery::TraceTypeQuery1, false, res))
	{
		//GetPawn()->SetActorLocation(res.ImpactPoint);
		ACPP_RPG_Player* player = Cast<ACPP_RPG_Player>(GetPawn());
		player->OnMoveToPos(res.ImpactPoint);
		 
	}
}

ACPP_RPG_Controller::ACPP_RPG_Controller()
{
	UE_LOG(STUDY, Warning, TEXT("Create Controller"));
	bShowMouseCursor = true;	
}

void ACPP_RPG_Controller::OnPossess(APawn* pawn)
{
	UE_LOG(STUDY, Warning, TEXT("Controller Possess Start"));
	Super::OnPossess(pawn);	
	UE_LOG(STUDY, Warning, TEXT("Controller Possess End"));
	InputComponent->BindAction(TEXT("LeftMouseClick"), IE_Pressed, this, &ACPP_RPG_Controller::OnClick);
}
