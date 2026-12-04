#include "MobaDemo/Public/Player/MobaPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Player/MobaPlayerState.h"
#include "Tags/AbilityTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"
#include "Base/MobaBaseCharacter.h"

#include "Net/UnrealNetwork.h"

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
	
	if (const AActor* Target = CacheHit.GetActor(); IsValid(Target) && Target != GetPawn()) // TODO 改成判断是否为敌方单位
	{
		if (Target->ActorHasTag("Enemy"))
		{
			return;
		}
	}

	FGameplayEventData Payload;
	Payload.EventMagnitude = 100.f;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(GetPawn(), AbilityTags::Base::Move, Payload);
}
