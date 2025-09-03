// MyActor.cpp
#include "MyActor.h"
#include "Math/UnrealMathUtility.h"

AMyActor::AMyActor()
{
    PrimaryActorTick.bCanEverTick = true;
    CurrentPosition = FVector2D(0, 0);
    EventCount = 0;
}

void AMyActor::BeginPlay()
{
    Super::BeginPlay();

    // 액터 스폰 시 로그 출력
    UE_LOG(LogTemp, Warning, TEXT("MyActor가 스폰되었습니다! 시작 위치: (%.0f, %.0f)"),
        CurrentPosition.X, CurrentPosition.Y);

    // 랜덤 시드 설정 (매번 다른 결과를 위해)
    FMath::RandInit(FDateTime::Now().GetMillisecond());

    // 이동 시작
    MoveCharacter();
}

void AMyActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AMyActor::MoveCharacter()
{
    PathHistory.Empty();
    PathHistory.Add(CurrentPosition);

    UE_LOG(LogTemp, Warning, TEXT("=== 10회 이동 시작 ==="));
    UE_LOG(LogTemp, Warning, TEXT("Step 0: 현재 위치 (%.0f, %.0f)"),
        CurrentPosition.X, CurrentPosition.Y);

    for (int32 i = 1; i <= 10; i++)
    {
        // 랜덤 이동 거리 계산
        int32 stepX = GetRandomStep();
        int32 stepY = GetRandomStep();

        FVector2D NewPosition = CurrentPosition;
        NewPosition.X += stepX;
        NewPosition.Y += stepY;

        // 이동 유효성 검사 (요구사항에 따라)
        if (IsValidMove(CurrentPosition, NewPosition))
        {
            FVector2D PreviousPosition = CurrentPosition;
            CurrentPosition = NewPosition;

            PathHistory.Add(CurrentPosition);

            // 이동 거리 계산
            float distanceMoved = CalculateDistance(PreviousPosition, CurrentPosition);

            // 50% 확률로 이벤트 발생
            bool bEventTriggered = FMath::RandRange(1, 100) <= 50;
            if (bEventTriggered)
            {
                EventCount++;
                UE_LOG(LogTemp, Warning, TEXT("이벤트 발생!"));
            }

            // 로그 출력
            UE_LOG(LogTemp, Warning,
                TEXT("Step %d: (%d,%d) 이동 -> 현재 위치 (%.0f, %.0f), 이동 거리: %.2f, 이벤트: %s"),
                i, stepX, stepY, CurrentPosition.X, CurrentPosition.Y, distanceMoved,
                bEventTriggered ? TEXT("O") : TEXT("X"));
        }
        else
        {
            // 유효하지 않은 이동은 스킵
            UE_LOG(LogTemp, Warning, TEXT("Step %d: 유효하지 않은 이동 시도 (%d,%d) -> 스킵"),
                i, stepX, stepY);
            i--; // 유효하지 않은 이동은 카운트하지 않음
        }
    }

    // 최종 결과 출력
    UE_LOG(LogTemp, Warning, TEXT("=== 이동 완료 ==="));
    UE_LOG(LogTemp, Warning, TEXT("최종 위치: (%.0f, %.0f)"), CurrentPosition.X, CurrentPosition.Y);
    UE_LOG(LogTemp, Warning, TEXT("총 이벤트 발생 횟수: %d"), EventCount);

    // 총 이동 거리 계산
    float totalDistance = 0.0f;
    for (int32 i = 1; i < PathHistory.Num(); i++)
    {
        totalDistance += CalculateDistance(PathHistory[i - 1], PathHistory[i]);
    }
    UE_LOG(LogTemp, Warning, TEXT("총 이동 거리: %.2f"), totalDistance);

    // 이동 경로 출력
    UE_LOG(LogTemp, Warning, TEXT("이동 경로:"));
    for (int32 i = 0; i < PathHistory.Num(); i++)
    {
        UE_LOG(LogTemp, Warning, TEXT("  Step %d: (%.0f, %.0f)"), i, PathHistory[i].X, PathHistory[i].Y);
    }
}

int32 AMyActor::GetRandomStep()
{
    // 0 또는 1 반환 (50% 확률 각각)
    return FMath::RandRange(0, 1);
}

float AMyActor::CalculateDistance(FVector2D First, FVector2D Second)
{
    float dx = First.X - Second.X;
    float dy = First.Y - Second.Y;
    return FMath::Sqrt(dx * dx + dy * dy);
}

bool AMyActor::IsValidMove(FVector2D From, FVector2D To)
{
    float deltaX = FMath::Abs(To.X - From.X);
    float deltaY = FMath::Abs(To.Y - From.Y);

    // x좌표와 y좌표 모두 2미만 이동해야 함 (요구사항)
    return deltaX < 2 && deltaY < 2;
}