// Fill out your copyright notice in the Description page of Project Settings.


#include "ShieldPlayer.h"

// Sets default values
AShieldPlayer::AShieldPlayer()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	// Create a root component
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// Create the shield mesh and attach it to the root component
	ShieldMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Shield Mesh"));
	ShieldMesh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AShieldPlayer::BeginPlay()
{
	Super::BeginPlay();
	OrbitTarget = GetWorld()->GetFirstPlayerController()->GetPawn();
	
}

// Called every frame
void AShieldPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (OrbitTarget)
	{
		// Update the angle based on orbit speed and delta time
		StartingAngle += OrbitSpeed * DeltaTime;

		// Wrap the angle to stay within the range [0, 360) degrees
		StartingAngle = FMath::Fmod(StartingAngle, 360.0f);

		// Convert the angle to radians for trigonometric functions
		float Radians = FMath::DegreesToRadians(StartingAngle);

		// Calculate the new offset for the shield based on the orbit radius
		FVector Offset = FVector(FMath::Cos(Radians), FMath::Sin(Radians), 0.0f) * OrbitRadius;

		// Get the current position of the player (orbit target)
		FVector OrbitTargetLocation = OrbitTarget->GetActorLocation();

		// Calculate the shield's new location relative to the orbit target
		FVector NewLocation = OrbitTargetLocation + Offset;

		// Update the shield's position
		SetActorLocation(NewLocation);
	}
}

