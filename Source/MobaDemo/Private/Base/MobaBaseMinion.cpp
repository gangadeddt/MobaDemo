#include "Base/MobaBaseMinion.h"

#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "MobaDemo/LogDeclare.h"

AMobaBaseMinion::AMobaBaseMinion()
{
	PrimaryActorTick.bCanEverTick = true;
	
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>("ASC");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	AttributeSet = CreateDefaultSubobject<UMobaBaseAttributeSet>("AttributeSet");
}

void AMobaBaseMinion::BeginPlay()
{
	Super::BeginPlay();
	
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	
	if (!HasAuthority()) return;
	AbilitySystemComponent->AddAttributeSetSubobject<UMobaBaseAttributeSet>(AttributeSet);
	AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(BaseAttack, 1.f, INDEX_NONE, this));
	AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(BaseMove, 1.f, INDEX_NONE, this));
	Startup();
}

UAbilitySystemComponent* AMobaBaseMinion::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UMobaBaseAttributeSet* AMobaBaseMinion::GetAttributeSet() const
{
	return AttributeSet;
}

void AMobaBaseMinion::Startup()
{
	checkf(AttributeCurveTable, TEXT("[AMobaBaseMinion::BeginPlay] 未配置数据表"));
	if (!AttributeCurveTable)
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[AMobaBaseMinion::BeginPlay] 未配置数据表"));
		return;
	}
	if (!AttributeSet) return;
	UE_LOG(LogMobaAbilities, Display, TEXT("[AMobaBaseMinion::BeginPlay] 初始化数据表"));
	AttributeSet->InitAttributeSet(AttributeCurveTable);
	AttributeSet->InitSpeed(StartupSpeed);
	AttributeSet->InitSpeedRate(1.f);
	AttributeSet->InitAttackRange(StartupAttackRange);
}


