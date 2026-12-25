#include "Base/MobaBaseCharacter.h"

#include "MobaUnitInitComponent.h"
#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Adapters/MobaCombatCharacterLocomotionPort.h"
#include "Base/MobaOrderComponent.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/MobaBaseTargetingPort.h"
#include "Components/MobaCombatComponent.h"
#include "MobaDemo/LogDeclare.h"
#include "Ports/MobaCombatActionPort.h"
#include "Tags/AbilityTags.h"
#include "UI/MobaBaseWidgetComponent.h"

AMobaBaseCharacter::AMobaBaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	SetReplicatingMovement(true);
	
	OrderComponent = CreateDefaultSubobject<UMobaOrderComponent>("Order Component");
	
	AttributeRegisterComponent = CreateDefaultSubobject<UMobaAttributeRegisterComponent>("Register Component");
	
	WidgetComponent = CreateDefaultSubobject<UMobaBaseWidgetComponent>("Widget Component");
	WidgetComponent->SetupAttachment(GetCapsuleComponent());
	WidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	
	// StartupComponent = CreateDefaultSubobject<UMobaStartupComponent>("Startup Component");
	
	UnitInitComponent = CreateDefaultSubobject<UMobaUnitInitComponent>("Unit Init Component");
	CombatComponent = CreateDefaultSubobject<UMobaCombatComponent>("Combat Component");
	CombatLocomotionPort = CreateDefaultSubobject<UMobaCombatCharacterLocomotionPort>("Combat Locomotion Port");
	TargetingPort = CreateDefaultSubobject<UMobaBaseTargetingPort>("Combat Targeting Port");
}

void AMobaBaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (CombatComponent)
	{
		CombatComponent->SetTargetingPort(TargetingPort);
	}
}

UAbilitySystemComponent* AMobaBaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}

float AMobaBaseCharacter::GetRadius() const
{
	return GetCapsuleComponent()->GetScaledCapsuleRadius();
}

UMobaBaseAttributeSet* AMobaBaseCharacter::GetAttributeSet() const
{
	return nullptr;
}

bool AMobaBaseCharacter::IsAlive() const
{
	const UMobaBaseAttributeSet* AttributeSet = GetAttributeSet();
	if (!AttributeSet) return false;
	return AttributeSet->GetHealth() > 0.f;
}

float AMobaBaseCharacter::GetAttackRange() const
{
	const UMobaBaseAttributeSet* AttributeSet = GetAttributeSet();
	if (!AttributeSet) return 0.f;
	return AttributeSet->GetAttackRange();
}

UMobaAttributeRegisterComponent* AMobaBaseCharacter::GetRegisterComponent()
{
	return AttributeRegisterComponent;
}

void AMobaBaseCharacter::HandleOutOfHealth(AActor* Killer, AActor* Target)
{
	UE_LOGFMT(LogMobaAbilities, Warning, "{0} 被 {1} 击杀", Target->GetName(), Killer->GetName());
	
	UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponent();
	if (!IsValid(AbilitySystemComponent)) return;
	
	AbilitySystemComponent->TryActivateAbilitiesByTag(FGameplayTag(AbilityTags::Base::Death).GetSingleTagContainer());
}

float AMobaBaseCharacter::GetAttackSpeed() const
{
	return GetAttributeSet() ? GetAttributeSet()->GetAttackSpeed() : IMobaBaseInterface::GetAttackSpeed();
}

UMobaOrderComponent* AMobaBaseCharacter::GetOrderComponent() const
{
	return OrderComponent;
}

void AMobaBaseCharacter::SetOrder(const EMobaOrderType& Type, AActor* Target, const FVector& Location)
{
	OrderComponent->SetOrder(Type, Target, Location);
}

void AMobaBaseCharacter::InitActions()
{
	const UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || !HasAuthority())
	{
		return;
	}
		
	TArray<FGameplayAbilitySpecHandle> Handles;
	ASC->GetAllAbilities(Handles);
	UE_LOG(LogTemp, Warning, TEXT("[AMobaBaseCharacter::BeginPlay] Handles: %d"), Handles.Num());
	for (const FGameplayAbilitySpecHandle& Handle : Handles)
	{
		const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromHandle(Handle);
		if (!Spec)
		{
			continue;
		}
			
		UGameplayAbility* Ability = Spec->GetPrimaryInstance();
		if (!Ability)
		{
			continue;
		}
			
		if (Cast<IMobaCombatPort_Action>(Ability))
		{
			CombatComponent->AddActionPort(Ability);
		}
	}
	
	CombatComponent->SetNormalAttackType(MobaCombatTags::Action::NormalAttack);
}

/** 仅测试用, 已迁移
bool AMobaBaseCharacter::InitUnitData()
{
	UMobaDataSubsystem* MobaDataSubsystem = GetGameInstance()->GetSubsystem<UMobaDataSubsystem>();
	
	if (!IsValid(MobaDataSubsystem))
	{
		UE_LOG(LogMoba, Error, TEXT("[AMobaBaseCharacter::InitUnitData] 获取 MobaDataSubsystem 失败"));
		return false;
	}
	
	const auto& RowHandle = MobaDataSubsystem->FindUnitRow(ID);
	if (!RowHandle.IsSet())
	{
		UE_LOGFMT(LogMoba, Error, "[AMobaBaseCharacter::InitUnitData] 获取 ID = {0} 数据失败", ID);
		return false;
	}
	
	UnitRow = RowHandle.GetValue();
	const bool Res = MobaDataSubsystem->InitUnit(this, UnitRow, InitLevel);
	
	if (!Res)
	{
		UE_LOG(LogMoba, Error, TEXT("[AMobaBaseCharacter::InitUnitData] 初始化单位失败"));
	}
	
	GetAttributeSet()->SetHealth(GetAttributeSet()->GetMaxHealth());
	GetAttributeSet()->SetMana(GetAttributeSet()->GetMaxMana());
	
	return Res;
}
*/
