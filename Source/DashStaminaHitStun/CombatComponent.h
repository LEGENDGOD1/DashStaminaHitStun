// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

UENUM(BlueprintType)
enum class ECombatState : uint8
{
	Idle,
	Recovering,
	Dashing,
	Attacking,
	Staggered
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DASHSTAMINAHITSTUN_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Status", meta = (AllowPrivateAccess = "true"))
	bool bIsInvulnerable = false;

public:	
	// Sets default values for this component's properties
	UCombatComponent();

	UFUNCTION(BlueprintPure, Category = "Status")
	bool IsInvulnerable() const;


	UFUNCTION(BlueprintPure, Category = "Status")
	bool CanAct() const;

	UFUNCTION(BlueprintPure, Category = "Status")
	bool IsStaggered() const;

	UFUNCTION(BlueprintPure, Category = "Status")
	bool IsIdle() const;

	UFUNCTION(BlueprintPure, Category = "Status")
	bool IsDashing() const;


	UFUNCTION(BlueprintCallable, Category = "Status")
	bool TrySetState(ECombatState NewState);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	FTimerHandle InvulnerabilityTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Status")
	ECombatState CurrentState = ECombatState::Idle;

	UFUNCTION(BlueprintCallable, Category = "Status")
	void GrantInvulnerability(float Duration);

	UFUNCTION(BlueprintCallable, Category = "Status")
	void ClearInvulnerability();

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
