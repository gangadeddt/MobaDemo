#include "MobaCombatCommand.h"

#include "MobaCombatTags.h"

FMobaCombatCommand FMobaCombatCommand::MoveTo(const FVector& InLocation, uint32 InClientSequence)
{
	FMobaCombatCommand Command;
	
	Command.Type = CombatTags::Command::Move;
	Command.Location = InLocation;
	Command.ClientSequence = InClientSequence;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Stop()
{
	FMobaCombatCommand Command;
	
	Command.Type = CombatTags::Command::Stop;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Attack(AActor* InTarget, const FGameplayTag& ActionType, uint32 InClientSequence)
{
	FMobaCombatCommand Command;
	
	Command.Type = CombatTags::Command::Attack;
	Command.Target = InTarget;
	Command.ActionType = ActionType;
	Command.ClientSequence = InClientSequence;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Death()
{
	FMobaCombatCommand Command;
	
	Command.Type = CombatTags::Command::Dead;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Revive()
{
	FMobaCombatCommand Command;
	
	Command.Type = CombatTags::Command::Revive;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Cast(const FGameplayTag& InActionType, AActor* InTarget, const FVector& InLocation,
	const FVector& InDirection, uint32 InClientSequence)
{
	FMobaCombatCommand Command;
	
	Command.Type = CombatTags::Command::Cast;
	Command.ActionType = InActionType;
	Command.Target = InTarget;
	Command.Location = InLocation;
	Command.Direction = InDirection;
	Command.ClientSequence = InClientSequence;
	
	return Command;
}
