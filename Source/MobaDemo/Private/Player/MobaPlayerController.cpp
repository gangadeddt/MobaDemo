#include "MobaDemo/Public/Player/MobaPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Abilities/MobaHeroAbilitySystemComponent.h"
#include "Player/MobaPlayerState.h"
#include "Tags/AbilityTags.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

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

void AMobaPlayerController::ActivateAbility(const FGameplayTag& AbilityTag)
{
	UAbilitySystemComponent* AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!IsValid(AbilitySystemComponent)) return;
	AbilitySystemComponent->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());
}

void AMobaPlayerController::RightClick(const FInputActionValue&)
{
	AMobaPlayerState* PS = GetPlayerState<AMobaPlayerState>();
	if (!IsValid(PS)) return;
	
	if (!GetHitResultUnderCursor(ECC_Visibility, false, PS->CacheHit))
	{
		return;
	}

	// TODO 根据点击检测到的内容区分行为 
	// ActivateAbility(AbilityTags::Base::Move);
	UMobaBlueprintFunctionLibrary::ActivateAbilityByTag(GetPawn(), AbilityTags::Base::Move);
}
