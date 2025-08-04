// Fill out your copyright notice in the Description page of Project Settings.


#include "CPP_RPG_GameMode.h"
#include "CPP_RPG_Player.h"
#include "CPP_RPG_Controller.h"

ACPP_RPG_GameMode::ACPP_RPG_GameMode()
{	
	UE_LOG(STUDY, Warning, TEXT("Create GameMode"));
	DefaultPawnClass = ACPP_RPG_Player::StaticClass();
	/*
	static ConstructorHelpers::FClassFinder<APawn> BP_Pawn(TEXT("/Game/RPG/RPGPlayer.RPGPlayer_C"));
	if (BP_Pawn.Succeeded())
	{
		DefaultPawnClass = BP_Pawn.Class;
	}
	*/
	PlayerControllerClass = ACPP_RPG_Controller::StaticClass();
}
