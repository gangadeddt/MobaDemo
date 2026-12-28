#include "MobaCombatCommand.h"

#include "MobaCombatTags.h"

FMobaCombatCommand FMobaCombatCommand::MoveTo(const FVector& InLocation, uint32 InClientSequence)
{
	FMobaCombatCommand Command;
	
	Command.Type = MobaCombatTags::Command::Move;
	Command.Location = InLocation;
	Command.ClientSequence = InClientSequence;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Stop()
{
	FMobaCombatCommand Command;
	
	Command.Type = MobaCombatTags::Command::Stop;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Attack(AActor* InTarget, uint32 InClientSequence)
{
	FMobaCombatCommand Command;
	
	Command.Type = MobaCombatTags::Command::Attack;
	Command.Target = InTarget;
	Command.ClientSequence = InClientSequence;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Death()
{
	FMobaCombatCommand Command;
	
	Command.Type = MobaCombatTags::Command::Dead;
	
	return Command;
}

FMobaCombatCommand FMobaCombatCommand::Revive()
{
	FMobaCombatCommand Command;
	
	Command.Type = MobaCombatTags::Command::Revive;
	
	return Command;
}
