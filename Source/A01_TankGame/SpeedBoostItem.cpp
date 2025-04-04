// Fill out your copyright notice in the Description page of Project Settings.


#include "SpeedBoostItem.h"

#include "A01_TankGame.h"
#include "A01_TankGamePlayerPawn.h"

USpeedBoostItem::USpeedBoostItem()
{
	ItemName = "Speed";
    ItemDescription = "A mysterious rune. Said to make you faster";
    SpeedBoostAmount = 100.f;
    SpeedBoostDuration = 1.f;

}

void USpeedBoostItem::UseItem(AA01_TankGamePlayerPawn* Character)
{
	Super::UseItem(Character);
	if (Character && Character->hasSpeedBoostAbility == false)
	{
		Character->hasSpeedBoostAbility = true;
		AffectedCharacter = Character;
		AffectedCharacter->TankSpeed += SpeedBoostAmount;
		Character->GetWorld()->GetTimerManager().SetTimer(BoostTimer, this, &USpeedBoostItem::OnSpeedBoostEnd, SpeedBoostDuration, false);
		UE_LOG(SpeedBoost, Display, TEXT("Item: %s effect has now started"), *GetName());
	}

}

void USpeedBoostItem::OnSpeedBoostEnd()
{
	if(AffectedCharacter) {
		AffectedCharacter->hasSpeedBoostAbility = false;
		AffectedCharacter->TankSpeed -= SpeedBoostAmount;
		AffectedCharacter = nullptr;
	}
}
