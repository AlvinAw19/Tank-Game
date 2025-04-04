// Fill out your copyright notice in the Description page of Project Settings.


#include "ShrinkItem.h"
#include "A01_TankGamePlayerPawn.h"


UShrinkItem::UShrinkItem()
{
	ItemName = "Shrink";
	ItemDescription = "A mystical rune. Temporarily shrinks you to half your size";
	ShrinkAmount = 100.f;
	ShrinkDuration = 1.f;
}

void UShrinkItem::UseItem(AA01_TankGamePlayerPawn* Character)
{
	Super::UseItem(Character);
	if (Character && Character->hasShrinkAbility == false)
	{
		Character->hasShrinkAbility = true;
		AffectedCharacter = Character;
		AffectedCharacter->SetActorScale3D(FVector(0.5f, 0.5f, 0.5f));
		
		FVector AffectedCharacterLocation= AffectedCharacter->GetActorLocation();
		// AffectedCharacterLocation.Z -= 45;
		AffectedCharacter -> SetActorLocation(AffectedCharacterLocation);
		
		Character->GetWorld()->GetTimerManager().SetTimer(BoostTimer, this, &UShrinkItem::OnShrinkEnd, ShrinkDuration, false);
	}
}

void UShrinkItem::OnShrinkEnd()
{
	if(AffectedCharacter) {
		AffectedCharacter->hasShrinkAbility = false;
		AffectedCharacter->SetActorScale3D(FVector(1.f, 1.f, 1.f));
		FVector AffectedCharacterLocation= AffectedCharacter->GetActorLocation();
		// AffectedCharacterLocation.Z += 45;
		AffectedCharacter -> SetActorLocation(AffectedCharacterLocation);
		AffectedCharacter = nullptr;
	}
}
