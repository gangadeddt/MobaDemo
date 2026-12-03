#include "Base/MobaHeroBase.h"

#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "MobaDemo/LogDeclare.h"
#include "Player/MobaPlayerState.h"
#include "Abilities/Attributes/MobaBaseAttributeSet.h"

AMobaHeroBase::AMobaHeroBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator {0.f, 540.f, 0.f};
	GetCharacterMovement()->JumpZVelocity = 0.f; // 禁止跳跃
	GetCharacterMovement()->AirControl = 0.f; // 禁止空中操作
	GetCharacterMovement()->MaxWalkSpeed = 500.f; // 类默认值中配置比较好
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f; // 实际上我们不适用手柄操作
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 10000.f; // 再跳一下试试
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = SpringArmLength;
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->SetUsingAbsoluteRotation(true); // 固定角度
	CameraBoom->bDoCollisionTest = false; // 不做碰撞检测
	CameraBoom->SetRelativeRotation(DefaultArmRotation);
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

UAbilitySystemComponent* AMobaHeroBase::GetAbilitySystemComponent() const
{
	const AMobaPlayerState* MobaPlayerState = GetPlayerState<AMobaPlayerState>();
	if (!MobaPlayerState) return nullptr;
	
	return MobaPlayerState->GetAbilitySystemComponent();
}

void AMobaHeroBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (AMobaPlayerState* MobaPlayerState = GetPlayerState<AMobaPlayerState>())
	{
		UAbilitySystemComponent* AbilitySystemComponent = MobaPlayerState->GetAbilitySystemComponent();
		
		if (!AbilitySystemComponent)
		{
			UE_LOG(LogMoba, Warning, TEXT("[AMobaHeroBase::PossessedBy] 没有拿到 AbilitySystemComponent"));
			return;
		}
		
		MobaPlayerState->Initialize(this, AttributeCurveTable);
		// AbilitySystemComponent->InitAbilityActorInfo(MobaPlayerState, this);
		// AbilitySystemComponent->AddAttributeSetSubobject<UMobaBaseAttributeSet>(MobaPlayerState->GetAttributeSet());
		// MobaPlayerState->InitializeAttributes(AttributeCurveTable);
		
		// 赋予能力
		// 基础能力
		AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(BaseAttack, 1, INDEX_NONE, this));
		AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(BaseMove, 1, INDEX_NONE, this));
		// 英雄单位能力
		AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(PassiveAbility, 1, INDEX_NONE, this));
		AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(ActiveAbility_1, 1, INDEX_NONE, this));
		AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(ActiveAbility_2, 1, INDEX_NONE, this));
		AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(ActiveAbility_3, 1, INDEX_NONE, this));
		AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(UniqueAbility, 1, INDEX_NONE, this));
	}
}

void AMobaHeroBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	if (AMobaPlayerState* MobaPlayerState = GetPlayerState<AMobaPlayerState>())
	{
		UAbilitySystemComponent* AbilitySystemComponent = MobaPlayerState->GetAbilitySystemComponent();
		
		if (!AbilitySystemComponent)
		{
			UE_LOG(LogMoba, Warning, TEXT("[AMobaHeroBase::OnRep_PlayerState] 没有拿到 AbilitySystemComponent"));
			return;
		}
		
		MobaPlayerState->Initialize(this, AttributeCurveTable);
		// AbilitySystemComponent->InitAbilityActorInfo(MobaPlayerState, this);
		// AbilitySystemComponent->AddAttributeSetSubobject<UMobaBaseAttributeSet>(MobaPlayerState->GetAttributeSet());
		// MobaPlayerState->InitializeAttributes(AttributeCurveTable);
	}
}

void AMobaHeroBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if (CameraBoom)
	{
		CameraBoom->TargetArmLength = SpringArmLength;
		CameraBoom->SetRelativeRotation(DefaultArmRotation);
	}
}

