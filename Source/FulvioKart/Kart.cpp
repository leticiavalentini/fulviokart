// Fill out your copyright notice in the Description page of Project Settings.


#include "Kart.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AKart::AKart()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AKart::BeginPlay()
{
    Super::BeginPlay();
    AActor* Pawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
    UE_LOG(LogTemp, Warning, TEXT("Possessed Pawn in BeginPlay: %s"),
        Pawn ? *Pawn->GetName() : TEXT("NONE"));

        APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (PC)
    {
        UE_LOG(LogTemp, Warning, TEXT("ViewTarget: %s"), 
            *PC->GetViewTarget()->GetName());
    }
}

// Called every frame
void AKart::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    UpdateSpeed(DeltaTime);
   
    float YawDelta = ComputeSteering(DeltaTime);
    
    FVector Forward = GetActorForwardVector();
    FVector Velocity = Forward * MoveSpeed;
    
    CurrentVelocity = FMath::VInterpTo(
        CurrentVelocity,
        Velocity,
        DeltaTime,
        5.f
    );
    
    AddActorWorldOffset(CurrentVelocity * DeltaTime, true);
    if (FMath::Abs(YawDelta) > 0.0001f)
    {
        AddActorWorldRotation(FRotator(0.f, YawDelta, 0.f));
    }
}

// Called to bind functionality to input
void AKart::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AKart::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AKart::MoveRight);
    PlayerInputComponent->BindAction(TEXT("TestJump"), IE_Pressed, this, &AKart::TestJump);
}


void AKart::MoveRight(float AxisValue)
{
    RightInput = AxisValue;
}

void AKart::MoveForward(float AxisValue)
{
    ForwardInput = AxisValue;
}

float AKart::ComputeSteering(float DeltaTime)
{
    if (FMath:: Abs(RightInput) < 0.1f)
        return 0.f;
    
    float SpeedRatio = FMath::Clamp(FMath::Abs(MoveSpeed) / MaxSpeed, 0.f, 1.f);
    float EffectiveTurnRate = TurnSpeed; 

    return RightInput * EffectiveTurnRate * DeltaTime;
}


void AKart::UpdateSpeed(float DeltaTime)
{
    float Input = ForwardInput;   // your axis value -1 to +1

    // ---------- ACCELERATION ----------
    if (Input > 0.1f)
    {
        MoveSpeed += Acceleration * Input * DeltaTime;
    }

    // ---------- BRAKING ----------
    else if (Input < -0.1f && MoveSpeed > 0.f)
    {
        MoveSpeed += BrakeStrength * Input * DeltaTime;  // Input is negative
    }

    // ---------- REVERSE ----------
    else if (Input < -0.1f && MoveSpeed <= 0.f)
    {
        MoveSpeed += ReverseAcceleration * Input * DeltaTime;
    }

    // ---------- NATURAL COASTING ----------
    else
    {
        MoveSpeed = FMath::FInterpTo(
            MoveSpeed,
            0.f,
            DeltaTime,
            CoastFriction
        );
    }

    // ---------- SPEED LIMITS ----------
    MoveSpeed = FMath::Clamp(
        MoveSpeed,
        -MaxReverseSpeed,
        MaxSpeed
    );
}


void AKart::TestJump()
{
    UE_LOG(LogTemp, Warning, TEXT("DebugJump triggered!"));
}
