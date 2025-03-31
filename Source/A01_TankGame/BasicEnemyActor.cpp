// Fill out your copyright notice in the Description page of Project Settings.


#include "BasicEnemyActor.h"
#include "Projectile.h"
#include "A01_TankGamePlayerPawn.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ABasicEnemyActor::ABasicEnemyActor()
{
	//Create a Root Component to attach everything to
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root Component"));

	// Setup Tank Mesh Components
	TankBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Body"));
	TankBody->SetupAttachment(RootComponent);
	TankTurret = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Turret"));
	TankTurret->SetupAttachment(TankBody);
	TankBarrel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tank Barrel"));
	TankBarrel->SetupAttachment(TankTurret);
	
	// Setup each of the wheels. These are attached to the tank body
	WheelLeftOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left One"));
	WheelLeftTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Two"));
	WheelLeftThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Three"));
	WheelLeftFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Left Four"));
	WheelRightOne = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right One"));
	WheelRightTwo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Two"));
	WheelRightThree = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Three"));
	WheelRightFour = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wheel Right Four"));

	BulletOffset = CreateDefaultSubobject<USceneComponent>(TEXT("Bullet Offset"));
	BulletOffset->SetupAttachment(TankBarrel);
	
	WheelLeftOne->SetupAttachment(TankBody);
	WheelLeftTwo->SetupAttachment(TankBody);
	WheelLeftThree->SetupAttachment(TankBody);
	WheelLeftFour->SetupAttachment(TankBody);
	WheelRightOne->SetupAttachment(TankBody);
	WheelRightTwo->SetupAttachment(TankBody);
	WheelRightThree->SetupAttachment(TankBody);
	WheelRightFour->SetupAttachment(TankBody);
	
	Target = nullptr;
	DamageAmount = 50;
	EnemySpeed = 200;
	AmmunitionCount = 2;

	ShootingDelay = 2;
	bCanShoot = true;
	FieldOfView = 45;
	TurretRange = 400;
	
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ABasicEnemyActor::OnEnemyCollision(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		if (AA01_TankGamePlayerPawn* Character = Cast<AA01_TankGamePlayerPawn>(OtherActor))
		{
			Character->DamageTank(DamageAmount);
		}
		Destroy();
	}
}

// Called when the game starts or when spawned
void ABasicEnemyActor::BeginPlay()
{
	Super::BeginPlay();
	TurretTarget = GetWorld()->GetFirstPlayerController()->GetPawn();
	TankBody->OnComponentBeginOverlap.AddDynamic(this, &ABasicEnemyActor::OnEnemyCollision);

}

// Called every frame
void ABasicEnemyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!TurretTarget)
		return;	
	
	if (!ProjectileClass)
		return;
	
	if (AmmunitionCount > 0 && FVector::Distance(GetActorLocation(), TurretTarget->GetActorLocation()) <= TurretRange)
	{
		if(!bCanShoot) {
			ReloadTimer += DeltaTime;
			if(ReloadTimer >= ShootingDelay) {
				bCanShoot = true;
				ReloadTimer = 0;
			}
		}

		if(FVector::Distance(GetActorLocation(), TurretTarget->GetActorLocation()) <= TurretRange)
		{
			FVector Location = GetActorLocation();
			FVector Direction = TurretTarget->GetActorLocation() - Location;
			Direction.Normalize();
			FVector Forward = GetActorForwardVector();
			float RotationAngleRad = FMath::Acos(Forward.Dot(Direction));
			float RotationAngleDeg = FMath::RadiansToDegrees(RotationAngleRad);
			if(RotationAngleDeg <= FieldOfView)
			{
				FRotator XRotation = UKismetMathLibrary::MakeRotFromX(Direction);
				TankTurret->SetRelativeRotation(XRotation - GetActorRotation());
				if (bCanShoot)
				{
					FActorSpawnParameters SpawnParameters = FActorSpawnParameters();
					SpawnParameters.bNoFail = false;
					SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
					FVector SpawnLocation = BulletOffset->GetComponentLocation();
					FRotator ProjectileRot = Direction.Rotation();
					AProjectile* Projectile = Cast<AProjectile>(GetWorld()->SpawnActor(ProjectileClass, &SpawnLocation, &ProjectileRot, SpawnParameters));
					if (Projectile){
						Projectile->Parent = this;
						bCanShoot = false;
						AmmunitionCount--;
					}
				}
			}
		}
	}
	
	// If the player is out of range or there is no ammunition, move towards the player
	else if (AmmunitionCount == 0 || FVector::Distance(GetActorLocation(), TurretTarget->GetActorLocation()) > TurretRange)
	{
		FVector DirectionToPlayer = TurretTarget->GetActorLocation() - GetActorLocation();
		DirectionToPlayer.Normalize();
		DirectionToPlayer.Z = 0;  // Ensure movement stays on the X-Y plane
		FVector NewLocation = GetActorLocation() + (DirectionToPlayer * EnemySpeed * DeltaTime);
		FRotator EnemyRotation = UKismetMathLibrary::MakeRotFromX(DirectionToPlayer);
		SetActorLocationAndRotation(NewLocation, EnemyRotation);
	}
	else
	{
		// If no conditions are met, simply ensure the enemy is still targeting the player and moving toward them
		FVector DirectionToPlayer = TurretTarget->GetActorLocation() - GetActorLocation();
		DirectionToPlayer.Normalize();
		DirectionToPlayer.Z = 0;  // Ensure movement stays on the X-Y plane
		FVector NewLocation = GetActorLocation() + (DirectionToPlayer * EnemySpeed * DeltaTime);
		FRotator EnemyRotation = UKismetMathLibrary::MakeRotFromX(DirectionToPlayer);
		SetActorLocationAndRotation(NewLocation, EnemyRotation);
	}
	}
