#include "Base/MobaStartupComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "MobaDemo/LogDeclare.h"

UMobaStartupComponent::UMobaStartupComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UMobaStartupComponent::Start()
{
	if (bStart) return;
	
	if (!IsValid(GetOwner()) || !GetOwner()->HasAuthority()) return;
	
	UAbilitySystemComponent* ASC = ResolveASC();
	if (!IsValid(ASC))
	{
		UE_LOG(LogMobaAbilities, Warning, TEXT("[UStartupAbilityAndEffectComponent::ApplyAbilities] ASC 尚未初始化"));
		return;
	}
	
	bStart = true;
	InitAbilities(ASC);
	InitEffects(ASC);
}

UAbilitySystemComponent* UMobaStartupComponent::ResolveASC()
{
	return UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner());
}

void UMobaStartupComponent::InitAbilities(UAbilitySystemComponent* ASC)
{
	for (const auto& [Ability, bTriggerImmediate] : StartupAbilities)
	{
		if (!IsValid(Ability)) continue;
		
		FGameplayAbilitySpec Spec(Ability, Level, INDEX_NONE, GetOwner());
		FGameplayAbilitySpecHandle SpecHandle = ASC->GiveAbility(Spec);
		
		if (!SpecHandle.IsValid())
		{
			UE_LOGFMT(LogMobaAbilities, Warning, "[UStartupAbilityAndEffectComponent::ApplyAbilities] Ability {0} 赋予失败", Ability.GetDefaultObject()->GetName());
			continue;
		}
		
		if (bTriggerImmediate)
		{
			ASC->TryActivateAbility(SpecHandle);
		}
	}
}

void UMobaStartupComponent::InitEffects(UAbilitySystemComponent* ASC)
{
	for (const auto& EffectClass : StartupEffects)
	{
		const FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
		FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(EffectClass, Level, ContextHandle);
		
		if (!SpecHandle.IsValid())
		{
			UE_LOGFMT(LogMobaAbilities, Warning, "[UStartupAbilityAndEffectComponent::ApplyEffects] Effect: {0} 生效失败", EffectClass.GetDefaultObject()->GetName());
			continue;
		}
		
		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}