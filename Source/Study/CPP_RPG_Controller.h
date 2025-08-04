// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Study.h"
#include "GameFramework/PlayerController.h"
#include "CPP_RPG_Controller.generated.h"

/**
 * 
 */
UCLASS()
class STUDY_API ACPP_RPG_Controller : public APlayerController
{
	GENERATED_BODY()
private:
	void OnClick();

public:
	ACPP_RPG_Controller();

	virtual void OnPossess(APawn* pawn) override;
};
