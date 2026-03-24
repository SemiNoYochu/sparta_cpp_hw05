// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game stasrts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
    RunRandomMovement();
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    
    FString CurrentPos = GetActorLocation().ToString();
    FString Msg = FString::Printf(TEXT("Real-time location: %s"), *CurrentPos);
    
    PrintLog(Msg);
}

void AMyActor::Move(float distance)
{
    FVector CurrentLocation = GetActorLocation();
    FVector NewLocation = CurrentLocation + (GetActorForwardVector() * distance);
    SetActorLocation(NewLocation);
}

void AMyActor::Turn(float r_angle)
{
    FRotator CurrentRotation = GetActorRotation();
    CurrentRotation.Yaw += r_angle;
    SetActorRotation(CurrentRotation);
}

void AMyActor::RunRandomMovement()
{
    CurrentCount = 0; // 카운트 초기화

    // 1초마다 ExecuteStep 함수를 반복 호출 (총 10회)
    GetWorld()->GetTimerManager().SetTimer(
        MovementTimerHandle,
        this,
        &AMyActor::ExecuteStep,
        1.0f, // 1초 간격 (원하는 속도로 조절 가능)
        true  // 반복 여부
    );
}

void AMyActor::ExecuteStep()
{
    if (CurrentCount < MaxCount)
    {
        float RandDist = FMath::FRandRange(-100.0f, 100.0f);
        float RandAngle = FMath::FRandRange(0.0f, 360.0f);

        Move(RandDist);
        Turn(RandAngle);

        CurrentCount++;
    }
    else
    {
        // 10번 다 채우면 타이머 종료
        GetWorld()->GetTimerManager().ClearTimer(MovementTimerHandle);
    }
}

// 출력만 담당하는 전용 함수
void AMyActor::PrintLog(FString Message)
{
    if (GEngine)
    {
        // Key 1: 기존 메시지를 덮어쓰며 실시간으로 보여줌
        GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Green, Message);
    }
}
