#include "Base/MobaBaseMinion.h"

#include "MobaUnitInitComponent.h"
#include "Abilities/Attributes/MobaBaseAttributeSet.h"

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
	UnitInitComponent->InitializeUnit();
	BindEvents();
}

UAbilitySystemComponent* AMobaBaseMinion::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UMobaBaseAttributeSet* AMobaBaseMinion::GetAttributeSet() const
{
	return AttributeSet;
}

void AMobaBaseMinion::HandleOutOfHealth(AActor* Killer, AActor* Target)
{
	Super::HandleOutOfHealth(Killer, Target);
	
	SetLifeSpan(1.f);
}

void AMobaBaseMinion::BindEvents()
{
	AttributeSet->OnOutOfHealth.AddDynamic(this, &ThisClass::HandleOutOfHealth);
}

/** 迁移由 MobaDataSubsystem 负责
void AMobaBaseMinion::InitAttributes()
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
*/
