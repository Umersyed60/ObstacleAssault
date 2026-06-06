// Fill out your copyright notice in the Description page of Project Settings.


#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void MySimpleFunction();

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	MySimpleFunction();

	StartLocation = GetActorLocation();
}

void MySimpleFunction() {
	UE_LOG(LogTemp, Display, TEXT("My Simple Function Call"));
}

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MovePlatform(DeltaTime);

	RotatePlatform(DeltaTime);
}

void AMovingPlatform::MovePlatform(float DeltaTime) {
	//Move platform with inc of 1 centimeter each frame
	//MemberVector.X = MemberVector.X + 1;
	//SetActorLocation(MemberVector);

	//Move platform with inc of 1 cent from current position
	//FVector CrntPlatPos = GetActorLocation();
	//CrntPlatPos.X = CrntPlatPos.X + (100 * DeltaTime);
	//SetActorLocation(CrntPlatPos);

	DistanceTravelled = GetDistanceMoved();

	if (DistanceTravelled >= MoveDistance) {
		//float OverShoot = DistanceTravelled - MoveDistance;
		//FString PlatformName = GetName();
		//UE_LOG(LogTemp, Display, TEXT("%s overshot by %f"), *PlatformName, OverShoot);

		FVector MoveDirection = PlatformVelocity.GetSafeNormal();
		FVector NewStartLocation = StartLocation + MoveDirection * MoveDistance;
		SetActorLocation(NewStartLocation);
		StartLocation = NewStartLocation;

		PlatformVelocity = -PlatformVelocity;
	}
	else {
		//Move platform with Velocity from current position
		FVector CrntPlatPos = GetActorLocation();
		CrntPlatPos = CrntPlatPos + (PlatformVelocity * DeltaTime);
		SetActorLocation(CrntPlatPos);
	}

	//UE_LOG(LogTemp, Display, TEXT("Number Of Apples: %d"), MemberFloat);
}

float AMovingPlatform::GetDistanceMoved() {
	double DistTravelled = FVector::Dist(StartLocation, GetActorLocation());
	return DistTravelled;
}

void AMovingPlatform::RotatePlatform(float DeltaTime)
{
	FRotator RotationToAdd = RotationVelocity * DeltaTime;

	AddActorLocalRotation(RotationToAdd);
}
