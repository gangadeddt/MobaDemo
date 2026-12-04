#include "MobaDemo/Public/Player/MobaPlayerState.h"

#include "Abilities/MobaHeroAbilitySystemComponent.h"
#include "Abilities/Attributes/MobaBaseAttributeSet.h"
#include "MobaDemo/LogDeclare.h"
#include "Net/UnrealNetwork.h"

AMobaPlayerState::AMobaPlayerState()
{
	SetNetUpdateFrequency(100.f);
	AbilitySystemComponent = CreateDefaultSubobject<UMobaHeroAbilitySystemComponent>("ASC");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	
	AttributeSet = CreateDefaultSubobject<UMobaBaseAttributeSet>("AttributeSet");
}

void AMobaPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

UAbilitySystemComponent* AMobaPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AMobaPlayerState::Initialize(AActor* AvatarActor, const UCurveTable* AttributeCurveTable)
{
	AbilitySystemComponent->InitAbilityActorInfo(this, AvatarActor);
	AbilitySystemComponent->AddAttributeSetSubobject<UMobaBaseAttributeSet>(AttributeSet);
	InitializeAttributes(AttributeCurveTable);
}

UMobaBaseAttributeSet* AMobaPlayerState::GetAttributeSet() const
{
	return AttributeSet;
}

float AMobaPlayerState::GetSpeed() const
{
	return AttributeSet->GetSpeed() * AttributeSet->GetSpeedRate();
}

void AMobaPlayerState::InitializeAttributes(const UCurveTable* AttributeCurveTable)
{
	checkf(IsValid(AttributeSet), TEXT("[AMobaBaseCharacter::InitializeAttributes] AttributeSet is not valid"));
	checkf(IsValid(AttributeCurveTable), TEXT("[AMobaBaseCharacter::InitializeAttributes] CurveTable is not valid"));
	if (!IsValid(AttributeSet) || !IsValid(AttributeCurveTable))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[AMobaBaseCharacter::InitializeAttributes] 属性相关内容不完善"));
		return;
	}
	
	for (const auto& Pair : AttributeCurveTable->GetRowMap())
	{
		AttributeSet->SetPropertyByCurve(Pair.Key, Pair.Value, 1.f);
	}
}

void AMobaPlayerState::InitializeAbility(const TSubclassOf<UGameplayAbility>& AbilityClass, AActor* AvatarActor, const FGameplayTag& Tag)
{
	AbilitySpecMapping.Emplace(Tag, FGameplayAbilitySpec(AbilityClass, 1.f, INDEX_NONE, AvatarActor));
	AbilitySystemComponent->GiveAbility(*AbilitySpecMapping.Find(Tag));
}

FGameplayAbilitySpec* AMobaPlayerState::GetAbilitySpecByTag(const FGameplayTag& Tag)
{
	return AbilitySpecMapping.Find(Tag);
}
