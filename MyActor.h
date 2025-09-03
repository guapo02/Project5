// MyActor.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"

UCLASS()
class MYPROJECT_API AMyActor : public AActor
{
    GENERATED_BODY()

public:
    AMyActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // 이동 관련 함수
    UFUNCTION(BlueprintCallable)
    void MoveCharacter();

    // 랜덤 이동 거리 생성 (0 또는 1 반환)
    UFUNCTION(BlueprintCallable)
    int32 GetRandomStep();

    // 두 좌표 간 거리 계산
    UFUNCTION(BlueprintCallable)
    float CalculateDistance(FVector2D First, FVector2D Second);

    // 이동 유효성 검사
    UFUNCTION(BlueprintCallable)
    bool IsValidMove(FVector2D From, FVector2D To);

private:
    FVector2D CurrentPosition;
    TArray<FVector2D> PathHistory;
    int32 EventCount;
};