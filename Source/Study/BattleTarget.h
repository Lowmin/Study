// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "BattleTarget.generated.h"

/**
 * 
 */
// MinimalAPI, 
UINTERFACE(MinimalAPI, Blueprintable)
class UBattleTarget : public UInterface
{
	GENERATED_BODY()
};

class IBattleTarget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	FVector GetLocation();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TakeDamage(float dmg);
};
