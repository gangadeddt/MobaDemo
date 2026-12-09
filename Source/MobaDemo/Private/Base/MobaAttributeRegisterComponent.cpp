#include "Base/MobaAttributeRegisterComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

UMobaAttributeRegisterComponent::UMobaAttributeRegisterComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UMobaAttributeRegisterComponent::EnsureInitialized()
{
	UAbilitySystemComponent* Resolved = ResolveAbilitySystemComponent();
	if (!IsValid(Resolved)) return false;
	
	if (Resolved != ASC.Get())
	{
		UnBindFromASC();
		ASC = Resolved;
		bReady = false;
	}
	
	if (!bReady)
	{
		bReady = true;
		FlushPending();
		OnAttributeSourceReady.Broadcast();
	}
	
	return true;
}

void UMobaAttributeRegisterComponent::Bind(UObject* Listener, const FGameplayAttribute& Attribute,
	TFunction<void(const FOnAttributeChangeData&)> Callback, bool bPushCurrentValueOnBind)
{
	if (!IsValid(Listener) || !Attribute.IsValid() || !Callback) return;
	
	FMobaAttributeSubScript SubScript;
	SubScript.Listener = Listener;
	SubScript.Attribute = Attribute;
	SubScript.Callback = MoveTemp(Callback);
	SubScript.bPushCurrentValueOnBind = bPushCurrentValueOnBind;
	
	if (IsReady())
	{
		//UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaAttributeRegisterComponent::Bind] IsReady => {0} 进行属性 {1} 的绑定", Listener->GetName(), Attribute.AttributeName);
		BindOne(MoveTemp(SubScript));
	}
	else
	{
		//UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaAttributeRegisterComponent::Bind] Pending => {0} 进行属性 {1} 的绑定", Listener->GetName(), Attribute.AttributeName);
		Pending.Add(MoveTemp(SubScript));
	}
}

void UMobaAttributeRegisterComponent::UnBindAll(UObject* Listener)
{
	if (!IsValid(Listener)) return;
	
	for (int32 Index = Active.Num() - 1; Index >= 0; --Index)
	{
		FMobaAttributeSubScript& SubScript = Active[Index];
		if (SubScript.Listener.Get() != Listener) continue;
		
		if (IsValid(ASC.Get()) && SubScript.AscHandle.IsValid())
		{
			ASC.Get()->GetGameplayAttributeValueChangeDelegate(SubScript.Attribute).Remove(SubScript.AscHandle);
		}
		Active.RemoveAtSwap(Index);
	}
	
	Pending.RemoveAll([Listener] (const FMobaAttributeSubScript& SubScript)
	{
		return SubScript.Listener.Get() == Listener;
	});
}

UMobaAttributeRegisterComponent* UMobaAttributeRegisterComponent::FindForActor(AActor* Actor)
{
	if (!IsValid(Actor)) return nullptr;

	if (UMobaAttributeRegisterComponent* Local = Actor->FindComponentByClass<UMobaAttributeRegisterComponent>())
	{
		return Local;
	}
	
	if (const UAbilitySystemComponent* Found = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Actor); IsValid(Found))
	{
		if (const AActor* OwnerActor = Found->GetOwnerActor(); IsValid(OwnerActor))
		{
			return OwnerActor->FindComponentByClass<UMobaAttributeRegisterComponent>();
		}
	}
	
	return nullptr;
}

bool UMobaAttributeRegisterComponent::IsReady() const
{
	return bReady && ASC.IsValid();
}

void UMobaAttributeRegisterComponent::BeginPlay()
{
	Super::BeginPlay();
	
	EnsureInitialized();
}

void UMobaAttributeRegisterComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	RemoveASCHandles();
	Active.Reset();
	Pending.Reset();
	ASC.Reset();
	bReady = false;
	
	Super::EndPlay(EndPlayReason);
}

UAbilitySystemComponent* UMobaAttributeRegisterComponent::ResolveAbilitySystemComponent() const
{
	AActor* Owner = GetOwner();
	if (!IsValid(Owner)) return nullptr;
	
	return UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Owner);
}

void UMobaAttributeRegisterComponent::BindOne(FMobaAttributeSubScript SubScript)
{
	if (!IsValid(ASC.Get()) || !SubScript.Listener.IsValid() || !SubScript.Callback) return;
	
	auto Callback = SubScript.Callback;
	const FGameplayAttribute Attribute = SubScript.Attribute;
	const bool bPushInitial = SubScript.bPushCurrentValueOnBind;
	
	//UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaAttributeRegisterComponent::BindOne] {0} 进行属性 {1} 的绑定", SubScript.Listener->GetName(), Attribute.AttributeName);
	
	SubScript.AscHandle = ASC.Get()->GetGameplayAttributeValueChangeDelegate(Attribute).AddWeakLambda(
		SubScript.Listener.Get(),
		[Callback] (const FOnAttributeChangeData& Data)
		{
			Callback(Data);
		}
	);
	
	//UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaAttributeRegisterComponent::BindOne] {0} 绑定属性 {1} 成功: {2}", SubScript.Listener->GetName(), Attribute.AttributeName, SubScript.AscHandle.IsValid());
	
	Active.Add(MoveTemp(SubScript));
	
	if (bPushInitial)
	{
		FOnAttributeChangeData Initial;
		Initial.Attribute = Attribute;
		Initial.OldValue = Initial.NewValue = ASC.Get()->GetNumericAttribute(Attribute);
		Callback(Initial);
	}
}

void UMobaAttributeRegisterComponent::FlushPending()
{
	while (!Pending.IsEmpty())
	{
		const FMobaAttributeSubScript SubScript = MoveTemp(Pending.Last());
		Pending.Pop();
		BindOne(SubScript);
	}
}

void UMobaAttributeRegisterComponent::RemoveASCHandles()
{
	if (!IsValid(ASC.Get())) return;
	
	for (const FMobaAttributeSubScript& SubScript : Active)
	{
		if (SubScript.AscHandle.IsValid())
		{
			ASC.Get()->GetGameplayAttributeValueChangeDelegate(SubScript.Attribute).Remove(SubScript.AscHandle);
		}
	}
}

void UMobaAttributeRegisterComponent::UnBindFromASC()
{
	RemoveASCHandles();
	
	for (FMobaAttributeSubScript& Subscription : Active)
	{
		Subscription.AscHandle.Reset();
		Pending.Add(MoveTemp(Subscription));
	}
	Active.Reset();
}


