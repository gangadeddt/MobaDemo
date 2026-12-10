#include "UI/MobaBaseWidgetComponent.h"

#include "Base/MobaAttributeBindable.h"
#include "Base/MobaAttributeRegisterComponent.h"
#include "Blueprint/WidgetTree.h"
#include "MobaDemo/LogDeclare.h"
#include "Utils/MobaBlueprintFunctionLibrary.h"

UMobaBaseWidgetComponent::UMobaBaseWidgetComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UMobaBaseWidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	
	BindAll();
	// UMobaBlueprintFunctionLibrary::BindAttributeToWidgetTree(GetUserWidgetObject(), UMobaAttributeRegisterComponent::FindForActor(GetOwner()));
}

void UMobaBaseWidgetComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnbindAll();
	// UMobaBlueprintFunctionLibrary::UnbindAttributeToWidgetTree(GetUserWidgetObject());
	
	Super::EndPlay(EndPlayReason);
}

void UMobaBaseWidgetComponent::BindAll()
{
	UUserWidget* WidgetRoot = GetUserWidgetObject();
	if (!IsValid(WidgetRoot)) return;
	
	Bind(WidgetRoot);
	WidgetRoot->WidgetTree->ForEachWidget([this] (UWidget* Child)
	{
		Bind(Child);
	});
}

void UMobaBaseWidgetComponent::UnbindAll()
{
	UUserWidget* WidgetRoot = GetUserWidgetObject();
	if (!IsValid(WidgetRoot)) return;
	
	WidgetRoot->WidgetTree->ForEachWidget([this] (UWidget* Child)
	{
		Unbind(Child);
	});
	Unbind(WidgetRoot);
}

void UMobaBaseWidgetComponent::Bind(UWidget* BindableWidget)
{
	if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(BindableWidget))
	{
		Bindable->BindAttributeSource(UMobaAttributeRegisterComponent::FindForActor(GetOwner()));
		//UE_LOGFMT(LogMobaAbilities, Warning, "[UMobaBaseWidgetComponent::Bind] {1} => 绑定: {0}", BindableWidget->GetName(), GetNetMode() == NM_DedicatedServer ? "Server" : "Client");
	}
}

void UMobaBaseWidgetComponent::Unbind(UWidget* BindableWidget)
{
	if (IMobaAttributeBindable* Bindable = Cast<IMobaAttributeBindable>(BindableWidget))
	{
		Bindable->UnbindAttributeSource();
	}
}

