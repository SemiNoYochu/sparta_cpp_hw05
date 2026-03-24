// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class SPARTA_CPP_HW05_API AMyActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyActor();

	FTimerHandle MovementTimerHandle;
	int32 CurrentCount = 0;
	const int32 MaxCount = 10;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 위치 이동 함수 (X축 방향으로 distance만큼 이동 예시)
	void Move(float distance);

	// 회전 함수 (Z축(Yaw) 기준으로 r_angle만큼 회전)
	void Turn(float r_angle);

	// 이제 이 함수가 타이머를 시작하는 역할을 합니다.
	void RunRandomMovement(); 

	// 실제 1회분 이동 로직을 담을 함수
	void ExecuteStep();       

	// 출력만 담당하는 전용 함수
	void PrintLog(FString Message);
};
