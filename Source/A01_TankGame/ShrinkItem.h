// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemObject.h"
#include "ShrinkItem.generated.h"

/**
 * 
 */
UCLASS()
class A01_TANKGAME_API UShrinkItem : public UItemObject
{
	GENERATED_BODY()
	
	protected:
    	UPROPERTY(EditAnywhere, BlueprintReadWrite)
    	float ShrinkAmount;
    	UPROPERTY(EditAnywhere, BlueprintReadWrite)
    	float ShrinkDuration;
    
    	FTimerHandle BoostTimer;
    	
    	UPROPERTY(EditAnywhere)
    	AA01_TankGamePlayerPawn* AffectedCharacter;
    
    	public:
    	UShrinkItem();
    	virtual void UseItem(AA01_TankGamePlayerPawn* Character) override;
    	UFUNCTION()
    		void OnShrinkEnd();
};
