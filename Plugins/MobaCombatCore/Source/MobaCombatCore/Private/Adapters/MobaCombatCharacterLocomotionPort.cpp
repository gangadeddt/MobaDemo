#include "Adapters/MobaCombatCharacterLocomotionPort.h"

#include "MobaCombatCore.h"
#include "NavigationPath.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Utils/MobaCombatUtils.h"

UMobaCombatCharacterLocomotionPort::UMobaCombatCharacterLocomotionPort()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UMobaCombatCharacterLocomotionPort::BeginPlay()
{
	Super::BeginPlay();
	
	Character = Cast<ACharacter>(GetOwner());
	if (!Character.IsValid())
	{
		UE_LOG(LogMobaCombatCore, Error, TEXT("[UMobaCombatCharacterLocomotionPort] 该组件应该挂载在 ACharacter 及其子类上"));
	}
}

void UMobaCombatCharacterLocomotionPort::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!bIsMoving)
	{
		return;
	}
	
	ACharacter* OwnerCharacter = Character.Get();
	UCharacterMovementComponent* MovementComponent = OwnerCharacter ? OwnerCharacter->GetCharacterMovement() : nullptr;
	if (!OwnerCharacter || !MovementComponent)
	{
		StopMoveHandle(MovementComponent, EMobaCombatEventType_Locomotion::Failed);
		return;
	}
	
	const FVector CurrentLocation = OwnerCharacter->GetActorLocation();
	// 已经抵达
	if (FVector(CurrentLocation - CurrentRequest.Destination).Size2D() <= CurrentRequest.AcceptanceRadius)
	{
		StopMoveHandle(MovementComponent, EMobaCombatEventType_Locomotion::Arrived);
		return;
	}
	
	const auto& CurrentPoint = QueryCurrentPoint();
	if (!CurrentPoint.IsSet())
	{
		StopMoveHandle(MovementComponent, EMobaCombatEventType_Locomotion::Failed);
		return;
	}
	
	FVector CurrentDestination = CurrentPoint.GetValue();
	const float CheckRadius = PathPointIndex + 1 >= PathPoints.Num() ? CurrentRequest.AcceptanceRadius : CurrentRequest.WaypointRadius;
	if (const FVector CurrentDistance = CurrentLocation - CurrentDestination;
		CurrentDistance.Size2D() <= CheckRadius) // 如果是最后一个路点, 那么使用 AcceptanceRadius 这里应当时不会进入的, 因为上面已经做了与终点的判断
	{
		const auto& NextPoint = QueryNextPoint();
		if (!NextPoint.IsSet())
		{
			StopMoveHandle(MovementComponent, EMobaCombatEventType_Locomotion::Blocked);
			return;
		}
		
		CurrentDestination = NextPoint.GetValue();
		TimeWithoutProgress = 0.f;
		BestDistance = (CurrentDestination - CurrentLocation).Size2D();
	}
	
	FVector Dir = CurrentDestination - CurrentLocation;
	Dir.Z = 0.f;
	if (const float Distance = Dir.Size();
		Distance + ProgressEpsilon < BestDistance)
	{
		BestDistance = Distance;
		TimeWithoutProgress = 0.f;
	}
	else
	{
		TimeWithoutProgress += DeltaTime;
	}
	
	if (TimeWithoutProgress >= NoProgressTimeout)
	{
		StopMoveHandle(MovementComponent, EMobaCombatEventType_Locomotion::Blocked);
		return;
	}
	
	if (OwnerCharacter->IsLocallyControlled())
	{
		OwnerCharacter->AddMovementInput(Dir.GetSafeNormal());
	}
}

EMobaCombatStartState_Locomotion UMobaCombatCharacterLocomotionPort::StartMove(const FMobaCombatRequest_Locomotion& Request)
{
	if (Request.Destination.ContainsNaN() || !IsValid(GetOwner()))
	{
		return EMobaCombatStartState_Locomotion::Rejected;
	}
	
	const UNavigationPath* Path = MobaCombatUtils::FindPath(GetOwner(), GetOwner()->GetActorLocation(), Request.Destination);
	
// #ifdef WITH_EDITOR
// 	UE_LOGFMT(LogMobaCombatCore, Display, "[UMobaCombatCharacterLocomotionPort::StartMove] Name: {0}, HasAuthority: {1}", GetOwner()->GetName(), GetOwner()->HasAuthority());
// 	if (Path)
// 	{
// 		UE_LOGFMT(LogMobaCombatCore, Display, "[UMobaCombatCharacterLocomotionPort::StartMove] 路径查询结果 {0}, PathPoints: {1}", Path->IsPartial(), Path->PathPoints.Num());
// 		for (const auto& PathPoint : Path->PathPoints)
// 		{
// 			UE_LOGFMT(LogMobaCombatCore, Warning, "PathPoint: {0}", PathPoint.ToString());
// 		}
// 	}
// 	else
// 	{
// 		UE_LOG(LogMobaCombatCore, Warning, TEXT("[UMobaCombatCharacterLocomotionPort::StartMove] Path is null"));
// 	}
// #endif
	
	if (!Path || (Path->IsPartial() && !Request.bAllowPartialPath))
	{
		return EMobaCombatStartState_Locomotion::Rejected;
	}
	
	ACharacter* OwnerCharacter = Character.Get();
	if (!OwnerCharacter)
	{
		OwnerCharacter = Cast<ACharacter>(GetOwner());
		Character = OwnerCharacter;
	}
	
	if (!OwnerCharacter || !OwnerCharacter->GetCharacterMovement())
	{
		return EMobaCombatStartState_Locomotion::Rejected;
	}
	
	if (!OwnerCharacter->HasAuthority() && !OwnerCharacter->IsLocallyControlled())
	{
		return EMobaCombatStartState_Locomotion::Rejected;
	}
	
	FVector Dir = Request.Destination - OwnerCharacter->GetActorLocation();
	Dir.Z = 0.f;
	
	if (Dir.Size() <= Request.AcceptanceRadius)
	{
		StopMove();
		return EMobaCombatStartState_Locomotion::AlreadyAtDestination;
	}
	
	CurrentRequest = Request;
	bIsMoving = true;
	TimeWithoutProgress = 0.f;
	SetPath(Path);
	
	return EMobaCombatStartState_Locomotion::Started;
}

void UMobaCombatCharacterLocomotionPort::StopMove()
{
	bIsMoving = false;
	ClearPath();
	
	if (const ACharacter* OwnerCharacter = Character.Get())
	{
		if (UCharacterMovementComponent* MovementComponent = OwnerCharacter->GetCharacterMovement())
		{
			MovementComponent->StopMovementImmediately();
		}
	}
}

void UMobaCombatCharacterLocomotionPort::SetEventCallBack(FMobaCombatEventCallback_Locomotion Callback_Locomotion)
{
	EventCallback = Callback_Locomotion;
}

void UMobaCombatCharacterLocomotionPort::StopMoveHandle(UCharacterMovementComponent* MovementComponent,
	const EMobaCombatEventType_Locomotion& EventType, const FGameplayTag& Reason)
{
	bIsMoving = false;
	
	if (MovementComponent)
	{
		MovementComponent->StopMovementImmediately();
	}
	
	ClearPath();
	if (EventCallback)
	{
		EventCallback(FMobaCombatEvent_Locomotion::MakeEvent(EventType, Reason));
	}
}

void UMobaCombatCharacterLocomotionPort::SetPath(const UNavigationPath* Path)
{
	PathPoints = Path->PathPoints;
	PathPointIndex = 1; // 跳过自身这个点
	
	if (PathPoints.Num() > 1 && GetOwner())
	{
		BestDistance = (PathPoints[1] - GetOwner()->GetActorLocation()).Size2D();
	}
	else
	{
		BestDistance = 0.f;
	}
}

void UMobaCombatCharacterLocomotionPort::ClearPath()
{
	PathPoints.Empty();
	PathPointIndex = 0;
}

TOptional<FVector> UMobaCombatCharacterLocomotionPort::QueryNextPoint()
{
	if (PathPoints.IsEmpty() || PathPointIndex + 1 >= PathPoints.Num())
	{
		return {};
	}
	
	++PathPointIndex;
	FVector NextPoint = PathPoints[PathPointIndex];
	return NextPoint;
}

TOptional<FVector> UMobaCombatCharacterLocomotionPort::QueryCurrentPoint()
{
	if (PathPoints.IsEmpty() || PathPointIndex >= PathPoints.Num())
	{
		return {};
	}
	
	return PathPoints[PathPointIndex];
}
