#include "GameObjects/MobaCursorClickObject.h"

#include "NiagaraComponent.h"

AMobaCursorClickObject::AMobaCursorClickObject()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	bNetLoadOnClient = false;
	SetReplicatingMovement(false);
	
	ClickFX = CreateDefaultSubobject<UNiagaraComponent>("Click FX");
	SetRootComponent(ClickFX);
	ClickFX->SetAutoActivate(true);
}

void AMobaCursorClickObject::BeginPlay()
{
	Super::BeginPlay();
	
	if (IsValid(ClickFX))
	{
		ClickFX->OnSystemFinished.AddDynamic(this, &ThisClass::OnClickFXFinished);
	}
}

void AMobaCursorClickObject::OnClickFXFinished(UNiagaraComponent* PSystem)
{
	SetLifeSpan(0.1f);
}

