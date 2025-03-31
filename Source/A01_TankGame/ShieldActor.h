// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShieldActor.generated.h"

UCLASS()
class A01_TANKGAME_API AShieldActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AShieldActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* ShieldMesh;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	// Target actor that the shield orbits around
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield")
	AActor* OrbitTarget;
	
	// Orbit radius
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield")
	float OrbitRadius = 200.0f;

	// Orbit speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield")
	float OrbitSpeed = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Shield")
	float StartingAngle;
};

