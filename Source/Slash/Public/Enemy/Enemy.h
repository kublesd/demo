#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "Characters/CharacterTypes.h"
#include "Enemy.generated.h"

class ASoul;
class UBoxComponent;
class UPrimitiveComponent;
class UPawnSensingComponent;
class AAIController;
class UHealthBarComponent;
class UChaosFieldAttackComponent;
class UMeleeHitTraceComponent;

UCLASS()
class SLASH_API AEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AEnemy();

	/** <AActor> */
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, const struct FDamageEvent& DamageEvent,
	                         class AController* EventInstigator, AActor* DamageCauser) override;
	/** </AActor> */

	/** <IHitInterface> */
	virtual void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter) override;
	/** </IHitInterface> */

protected:
	virtual void BeginPlay() override;

	/** <ABaseCharacter> */
	virtual void Die_Implementation() override;
	virtual void HandleDamage(float DamageAmount) override;
	virtual void Attack() override;
	virtual bool CanAttack() override;
	virtual void AttackEnd() override;
	virtual int32 PlayDeathMontages() override;
	/** </ABaseCharacter> */

	void SpawnSoul();
	void SetEnemyWeaponCollisionEnabled(ECollisionEnabled::Type CollisionEnabled);
	virtual bool GetTraceSocketNamesForBox(const UPrimitiveComponent* OverlappedComponent, FName& StartSocket,
	                                      FName& EndSocket) const;
	virtual void RegisterWeaponBox(UBoxComponent* BoxComponent);
	void RegisterWeaponTraceChannelForBox(UBoxComponent* BoxComponent);
	FName GetTraceChannelNameForBox(const UPrimitiveComponent* OverlappedComponent) const;
	FORCEINLINE UBoxComponent* GetPrimaryWeaponBox() const { return WeaponBox; }


	UPROPERTY(BlueprintReadOnly)
	EEnemyState EnemyState = EEnemyState::EES_Patrolling;

private:
	/** AI Behavior */
	void InitializeEnemy();
	void CheckCombatTarget();
	void CheckPatrolTarget();
	void PatrolTimerFinished();
	void StartPatrolWait(float WaitTime = -1.f);
	bool TryGetRandomPatrolLocation(FVector& OutLocation) const;
	void MoveToLocation(const FVector& TargetLocation);
	void HideHealthBar();
	void ShowHealthBar();
	void LoseInterest();
	void StartPatrolling();
	void ChaseTarget();
	void ClearPatrolTimer();
	bool IsOutsideCombatRadius();
	bool IsOutsideAttackRadius();
	bool IsInsideAttackRadius();
	bool IsChasing();
	bool IsAttacking();
	bool IsDead();
	bool IsEngaged();
	void StartAttackTimer();
	void ClearAttackTimer();
	bool InTargetRange(AActor* Target, double Radius);
	void MoveToTarget(AActor* Target);
	AActor* ChoosePatrolTarget();
	void FreezeAnimation();

	UFUNCTION(BlueprintCallable)
	void AnimNotify_DeathFreeze();

	UFUNCTION()
	void OnSeePawn(APawn* Pawn); //Callback for OnPawnSeen in UPawnSensingComponent

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void EnableWeaponCollision();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void DisableWeaponCollision();

	UPROPERTY(VisibleAnywhere)
	UHealthBarComponent* HealthBarWidget;

	UPROPERTY(VisibleAnywhere)
	UPawnSensingComponent* PawnSensing;

	UPROPERTY(EditAnywhere, Category = "Combat")
	double CombatRadius = 500.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	double AttackRadius = 200.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	double AcceptanceRadius = 50.f;

	UPROPERTY(VisibleAnywhere, Category="Combat")
	UBoxComponent* WeaponBox;

	UPROPERTY(VisibleAnywhere, Category="Combat")
	TArray<UBoxComponent*> WeaponBoxes;


	UPROPERTY(EditAnywhere, Category = "Combat")
	FVector BoxTraceExtent = FVector(5.f, 5.f, 5.f);

	UPROPERTY(EditAnywhere, Category = "Combat")
	FName WeaponAttachSocketName = FName("WeaponSocket");

	UPROPERTY(EditAnywhere, Category = "Combat")
	FName WeaponTraceStartSocketName = FName("SwordStartSocket");

	UPROPERTY(EditAnywhere, Category = "Combat")
	FName WeaponTraceEndSocketName = FName("SwordEndSocket");

	UPROPERTY(EditAnywhere, Category = "Combat")
	float Damage = 10.f;

	UPROPERTY(EditAnywhere, Category ="Combat")
	bool bShowBoxDebug = false;

	/*
	* Navigation
	*/
	UPROPERTY()
	AAIController* AIController;

	UPROPERTY(EditInstanceOnly, Category="AI Navigation")
	AActor* PatrolTarget;

	UPROPERTY(EditInstanceOnly, Category="AI Navigation")
	TArray<AActor*> PatrolTargets;

	UPROPERTY(EditAnywhere, Category="AI Navigation")
	bool bUseRandomPatrolIfNoTargets = true;

	UPROPERTY(EditAnywhere, Category="AI Navigation")
	double PatrolRadius = 200.f;

	UPROPERTY(EditAnywhere, Category="AI Navigation")
	double RandomPatrolRadius = 600.f;

	UPROPERTY(VisibleAnywhere, Category="AI Navigation")
	FVector PatrolOrigin;

	UPROPERTY(VisibleAnywhere, Category="AI Navigation")
	FVector CurrentPatrolLocation;

	UPROPERTY(VisibleAnywhere, Category="AI Navigation")
	bool bHasCurrentPatrolLocation = false;

	FTimerHandle PatrolTimer;

	UPROPERTY(VisibleAnywhere, Category="AI Navigation")
	bool bIsPatrolWaiting = false;

	UPROPERTY(EditAnywhere, Category="AI Navigation")
	float PatrolWaitMin = 3.f;

	UPROPERTY(EditAnywhere, Category="AI Navigation")
	float PatrolWaitMax = 5.f;

	FTimerHandle AttackTimer;

	UPROPERTY(EditAnywhere, Category="Combat")
	float AttackMin = 0.5f;

	UPROPERTY(EditAnywhere, Category="Combat")
	float AttackMax = 1.f;

	UPROPERTY(EditAnywhere, Category="Combat")
	float PatrollingSpeed = 125.f;

	UPROPERTY(EditAnywhere, Category="Combat")
	float ChasingSpeed = 300.f;

	UPROPERTY(EditAnywhere, Category="Combat")
	TSubclassOf<ASoul> SoulClass;

	UPROPERTY(EditAnywhere, Category=Combat)
	float DeathLifeSpan = 8.f;

	UPROPERTY(VisibleAnywhere)
	UPawnSensingComponent* PawnSensingComponent;

protected:
	FORCEINLINE UChaosFieldAttackComponent* GetChaosFieldAttackComponent() const { return ChaosFieldAttackComponent; }
	FORCEINLINE UMeleeHitTraceComponent* GetMeleeHitTraceComponent() const { return MeleeHitTraceComponent; }

private:
	void RegisterWeaponTraceChannels();

	UPROPERTY(VisibleAnywhere, Category="Combat")
	UChaosFieldAttackComponent* ChaosFieldAttackComponent;

	UPROPERTY(VisibleAnywhere, Category="Combat")
	UMeleeHitTraceComponent* MeleeHitTraceComponent;

	TMap<UBoxComponent*, FName> WeaponBoxChannelNames;
	int32 NextWeaponTraceChannelIndex = 0;
};
