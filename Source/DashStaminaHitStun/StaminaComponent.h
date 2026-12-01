// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DASHSTAMINAHITSTUN_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()
public:	
	// Sets default values for this component's properties
	UStaminaComponent();

	UFUNCTION(BlueprintCallable, Category = "Status")
	bool UseEnergy(float EnergyCost);

	UFUNCTION(BlueprintPure, Category = "Stats")
	bool HasEnoughEnergy(float EnergyCost) const;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetEnergyPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void RestoreEnergy(float EnergyAmount);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void RegenEnergy(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Status")
	void GrantRegen(float RegenDuration);

	UFUNCTION(BlueprintCallable, Category = "Status")
	void ClearRegen();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	FTimerHandle IsRegeneratingEnergy;
	FTimerHandle RegenDelayTimerHandle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
	bool bIsRegenerating = false;

	void StartRegen();

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float RegenRate = 15.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxEnergy = 100.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float CurrentEnergy = MaxEnergy;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
