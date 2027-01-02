#include "MobaDemo/Public/Player/MobaPlayerController.h"

#include "ActionTags.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Base/MobaBaseCharacter.h"
#include "Base/MobaHeroBase.h"
#include "Components/MobaCombatComponent.h"
#include "Net/UnrealNetwork.h"

#include "GameObjects/MobaCursorClickObject.h"
#include "Player/MobaHUD.h"
#include "Tags/MobaTags.h"

void AMobaPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, CacheHit, COND_None, REPNOTIFY_Always);
}

void AMobaPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!IsValid(InputSubsystem)) return;

	for (const auto& Context : InputMappingContexts)
	{
		InputSubsystem->AddMappingContext(Context, 0);
	}
	const auto& EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!IsValid(EnhancedInputComponent)) return;

	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Started, this, &ThisClass::RightClick);
	EnhancedInputComponent->BindAction(ChooseAction, ETriggerEvent::Started, this, &ThisClass::Choose);
	EnhancedInputComponent->BindAction(StopAction, ETriggerEvent::Started, this, &ThisClass::Stop);
	EnhancedInputComponent->BindAction(SkillAction_1, ETriggerEvent::Started, this, &ThisClass::ReleaseSkill_1);
}

void AMobaPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetShowMouseCursor(true);

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

void AMobaPlayerController::RightClick(const FInputActionValue&)
{
	if (!GetHitResultUnderCursor(ECC_Visibility, false, CacheHit))
	{
		return;
	}

	UMobaCombatComponent* CombatComponent = GetCombatComponent();
	if (!IsValid(CombatComponent))
	{
		return;
	}

	if (AActor* Target = CacheHit.GetActor(); IsValid(Target) && Target != GetPawn())
	{
		if (Target->ActorHasTag("Enemy"))
		{
			CombatComponent->RequestAttackTarget(Target, CombatTags::Action::NormalAttack);
			SetHUDTarget(Target);
			return;
		}
	}

	if (IsValid(CursorClickClass))
	{
		GetWorld()->SpawnActor<AMobaCursorClickObject>(CursorClickClass, CacheHit.Location, FRotator::ZeroRotator);
	}

	CombatComponent->RequestMoveTo(CacheHit.Location);
}

void AMobaPlayerController::Choose(const FInputActionValue&)
{

}

void AMobaPlayerController::Stop(const FInputActionValue&)
{
	if (UMobaCombatComponent* CombatComponent = GetCombatComponent())
	{
		CombatComponent->RequestStop();
	}
}

void AMobaPlayerController::ReleaseSkill_1(const FInputActionValue&)
{
	const APawn* ControlledPawn = GetPawn();
	if (!IsValid(ControlledPawn))
	{
		return;
	}

	FHitResult CursorHit;
	if (!GetHitResultUnderCursor(ECC_Visibility, false, CursorHit))
	{
		return;
	}

	FVector Direction = CursorHit.Location - ControlledPawn->GetActorLocation();
	Direction.Z = 0.f;
	if (Direction.SizeSquared2D() < KINDA_SMALL_NUMBER || !Direction.Normalize())
	{
		return;
	}

	if (UMobaCombatComponent* CombatComponent = GetCombatComponent())
	{
		CombatComponent->RequestCast(CombatTags::Skill::Skill_1, nullptr, FVector::ZeroVector, Direction);
	}
}

void AMobaPlayerController::SetHUDTarget(AActor* Target)
{
	AMobaHUD* MobaHUD = GetHUD<AMobaHUD>();
	if (!IsValid(MobaHUD)) return;

	MobaHUD->SetTarget(Target);
}

UMobaCombatComponent* AMobaPlayerController::GetCombatComponent() const
{
	if (const AMobaHeroBase* Hero = Cast<AMobaHeroBase>(GetCharacter()))
	{
		return Hero->GetCombatComponent();
	}

	return nullptr;
}
