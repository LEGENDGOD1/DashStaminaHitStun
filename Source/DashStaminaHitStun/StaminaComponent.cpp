#include "StaminaComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

UStaminaComponent::UStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentEnergy = MaxEnergy;
	bIsRegenerating = true;
}

void UStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (bIsRegenerating && CurrentEnergy < MaxEnergy)
	{
		RegenEnergy(DeltaTime);
	}
	
}

bool UStaminaComponent::UseEnergy(float EnergyCost)
{
	if (EnergyCost < 0.0f || CurrentEnergy < EnergyCost)
	{
		return false;
	}

	CurrentEnergy = FMath::Clamp(CurrentEnergy - EnergyCost, 0.0f, MaxEnergy);
	
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RegenDelayTimerHandle);
		World->GetTimerManager().SetTimer(
			RegenDelayTimerHandle,
			this,
			&UStaminaComponent::StartRegen,
			1.0f,
			false
		);
	}

	return true;
}

void UStaminaComponent::StartRegen()
{
	bIsRegenerating = true;
}

bool UStaminaComponent::HasEnoughEnergy(float EnergyCost) const
{
	return CurrentEnergy >= EnergyCost;
}

float UStaminaComponent::GetEnergyPercent() const
{
	if (MaxEnergy <= 0.0f)
	{
		return 0.0f;
	}

	return CurrentEnergy / MaxEnergy;
}

void UStaminaComponent::RestoreEnergy(float EnergyAmount)
{
	if (EnergyAmount <= 0.0f)
	{
		return;
	}

	CurrentEnergy = FMath::Clamp(CurrentEnergy + EnergyAmount, 0.0f, MaxEnergy);
}

void UStaminaComponent::RegenEnergy(float DeltaTime)
{
	if (DeltaTime <= 0.0f || CurrentEnergy >= MaxEnergy)
	{
		return;
	}

	CurrentEnergy = FMath::Clamp(CurrentEnergy + (RegenRate * DeltaTime), 0.0f, MaxEnergy);
}

void UStaminaComponent::GrantRegen(float RegenDuration)
{
	if (RegenDuration <= 0.0f)
	{
		return;
	}
	if (CurrentEnergy < MaxEnergy)
	{
	bIsRegenerating = true;
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			IsRegeneratingEnergy,
			this,
			&UStaminaComponent::ClearRegen,
			RegenDuration,
			false
		);
	}
}

void UStaminaComponent::ClearRegen()
{
	bIsRegenerating = false;

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(IsRegeneratingEnergy);
	}
}