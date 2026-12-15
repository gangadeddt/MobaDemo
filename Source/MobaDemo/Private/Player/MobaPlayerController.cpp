#include "MobaDemo/Public/Player/MobaPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Base/MobaBaseCharacter.h"
#include "Base/MobaHeroBase.h"
#include "Base/MobaOrderComponent.h"
#include "Net/UnrealNetwork.h"

#include "Tags/AbilityTags.h"
#include "GameObjects/MobaCursorClickObject.h"
#include "MobaDemo/LogDeclare.h"
#include "Player/MobaHUD.h"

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
	
	AMobaHeroBase* Hero = Cast<AMobaHeroBase>(GetCharacter());
	if (AActor* Target = CacheHit.GetActor(); IsValid(Target) && Target != GetPawn())
	{
		if (Target->ActorHasTag("Enemy"))
		{
			Hero->SetOrder(EMobaOrderType::AttackTarget, Target, Target->GetActorLocation());
			SetHUDTarget(Target);
			return;
		}
	}

	if (IsValid(CursorClickClass))
	{
		GetWorld()->SpawnActor<AMobaCursorClickObject>(CursorClickClass, CacheHit.Location, FRotator::ZeroRotator);
	}
	
	Hero->SetOrder(EMobaOrderType::MoveToLocation, nullptr, CacheHit.Location);
}

void AMobaPlayerController::Choose(const FInputActionValue&)
{
	
}

void AMobaPlayerController::SetHUDTarget(AActor* Target)
{
	AMobaHUD* MobaHUD = GetHUD<AMobaHUD>();
	if (!IsValid(MobaHUD)) return;
	
	MobaHUD->SetTarget(Target);
}
