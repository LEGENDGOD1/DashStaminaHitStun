// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"

// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UCombatComponent::CanAct() const
{
	if (CurrentState == ECombatState::Staggered || CurrentState == ECombatState::Dashing)
	{
		return false;
	}
	return true;
}

bool UCombatComponent::IsDashing() const
{
	if (CurrentState == ECombatState::Dashing)
	{
		return true;
	}
	return false;
}

bool UCombatComponent::IsStaggered() const
{
	if (CurrentState == ECombatState::Staggered)
	{
		return true;
	}
	return false;
}

bool UCombatComponent::IsIdle() const
{
	if (CurrentState == ECombatState::Idle)
	{
		return true;
	}
	return false;
}

bool UCombatComponent::IsInvulnerable() const
{
	return bIsInvulnerable;
}

void UCombatComponent::GrantInvulnerability(float Duration)
{
	if (Duration <= 0.0f)
	{
		return;
	}

	bIsInvulnerable = true;

	UWorld* World = GetWorld();

	if (World)
	{
	World->GetTimerManager().SetTimer(
		InvulnerabilityTimerHandle,
		this,
		&UCombatComponent::ClearInvulnerability,
		Duration,
		false);
	}
}

void UCombatComponent::ClearInvulnerability()
{
	bIsInvulnerable = false;
	UWorld* World = GetWorld();

	if (World)
	{
		World->GetTimerManager().ClearTimer(InvulnerabilityTimerHandle);
	}
}

bool UCombatComponent::TrySetState(ECombatState NewState)
{	
	if (CurrentState == NewState || (NewState == ECombatState::Staggered && bIsInvulnerable))
	{
		return false;
	}

	//makes sure current state can change to new state when in one of the given current states.
	if (CurrentState == ECombatState::Recovering || CurrentState == ECombatState::Idle || CurrentState == ECombatState::Attacking)
	{
		CurrentState = NewState;
		return true;
	}
	//makes sure that the dash can be changed to any kind of new state as long as it isnt invulnerable or can only be changed to given states when invulnerable
	if (CurrentState == ECombatState::Dashing && (NewState == ECombatState::Recovering || NewState == ECombatState::Idle || NewState == ECombatState::Attacking || (NewState == ECombatState::Staggered && !bIsInvulnerable)))
	{
		ClearInvulnerability();
		CurrentState = NewState;
		return true;
	}

	//makes sure that the character returns to idle once stagger is over but also allows any new states that may override idle.
	if (CurrentState == ECombatState::Staggered && NewState == ECombatState::Idle)
	{
		ClearInvulnerability();
		CurrentState = NewState;
		return true;
	}
	return false;
}
