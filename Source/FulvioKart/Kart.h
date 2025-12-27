// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Kart.generated.h"

UCLASS()
class FULVIOKART_API AKart : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AKart();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent *PlayerInputComponent) override;

private:
	UPROPERTY(VisibleAnywhere)
	class UStaticMeshComponent *KartMesh;
	UPROPERTY(EditAnywhere)
	float MoveSpeed = 1;
	UPROPERTY(EditAnywhere)
	float Acceleration = 2;
	UPROPERTY(EditAnywhere)
	float MaxSpeed = 20;
	UPROPERTY(EditAnywhere)
	float ReverseAcceleration = 1;

	UPROPERTY(EditAnywhere)
	float CoastFriction = 1;

	UPROPERTY(EditAnywhere)
	float BrakeStrength = 6;
	UPROPERTY(EditAnywhere)
	float MaxReverseSpeed = -7;

	UPROPERTY(EditAnywhere)
	float TurnSpeed = 100;

	void MoveForward(float AxisValue);
	float ForwardInput;

	void MoveRight(float AxisValue);
	float RightInput;

	void TestJump();


	float ComputeSteering(float DeltaTime);
	void UpdateSpeed(float DeltaTime);
	UPROPERTY()
	FVector CurrentVelocity = FVector::ZeroVector;
};
