#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "CharacterTypes.h"
#include "InputActionValue.h"
#include "Interfaces/PickUpInterface.h"
#include "SlashCharacter.generated.h"

class USlashOverlay;
class AItem;
class UInputAction;
class UInputMappingContext;
class UCameraComponent;
class USpringArmComponent;
class UGroomComponent;

UCLASS()
class SLASH_API ASlashCharacter : public ABaseCharacter, public IPickUpInterface
{
	GENERATED_BODY()

public:
	ASlashCharacter();

	virtual void Tick(float DeltaSeconds) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual float TakeDamage(float DamageAmount, const struct FDamageEvent& DamageEvent,
	                         class AController* EventInstigator, AActor* DamageCauser) override;

	/** <IHitInterface> */
	virtual void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter) override;
	/** </IHitInterface> */

	/** <IPickUpInterface> */
	virtual void SetOverlappingItem(AItem* Item) override;
	virtual void AddSouls(ASoul* Soul) override;
	virtual void AddGold(ATreasure* Treasure) override;
	/** </IPickUpInterface> */

protected:
	virtual void BeginPlay() override;

	/*
	 * Callback for input
	 */
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	virtual void Jump() override;
	void EKeyPressed();

	/*
	 * Combat
	 */
	virtual void Attack() override;
	virtual void AttackEnd() override;
	virtual bool CanAttack() override;
	virtual void Die_Implementation() override;
	bool IsOccuppied();
	bool HasEnoughStamina();
	bool bIsInvincible = false;
	void Dodge();
	virtual int32 PlayDeathMontages() override;
	void StopAttackMontage();
	void PlayEquipMontages(const FName& SectionName);
	void PlayDodgeMontages(const FName& SectionName);
	bool CanDisarm();
	bool CanArm();
	void Disarm();
	void Arm();
	void EquipWeapon(AWeapon* Weapon);

	UFUNCTION(BlueprintCallable)
	void AttachWeaponToBack();

	UFUNCTION(BlueprintCallable)
	void AttachWeaponToHand();

	UFUNCTION(BlueprintCallable)
	void DodgeEnd();

	UFUNCTION(BlueprintCallable)
	void EnableInvincibility();

	UFUNCTION(BlueprintCallable)
	void DisableInvincibility();

	UFUNCTION(BlueprintCallable)
	void EndEquipping();

	UFUNCTION(BlueprintCallable)
	void HitReactEnd();

private:
	void InitializeSlashOverlay();
	void FreezeAnimation();

	UPROPERTY()
	USlashOverlay* SlashOverlay;

	/*
     * Input actions
	 */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputMappingContext* EchoInputMappingContext;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* EquipAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* AttackAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* DodgeAction;

	/*
	 * Components
	 */
	UPROPERTY(visibleAnywhere, Category="Camera")
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, Category="Camera")
	UCameraComponent* ViewCamera;

	UPROPERTY(VisibleAnywhere, Category="Hair")
	UGroomComponent* Hair;

	UPROPERTY(VisibleAnywhere, Category="Hair")
	UGroomComponent* Eyebrows;

	/*
	 * Class member varieble
	 */
	UPROPERTY(VisibleInstanceOnly)
	AItem* OverlappingItem;

	ECharacterState CharacterState = ECharacterState::ECS_UnEquipped;
	EActionState ActionState = EActionState::EAS_Unoccuppied;

	UPROPERTY(EditDefaultsOnly, Category="Montages")
	UAnimMontage* EquipMontage;

	UPROPERTY(EditDefaultsOnly, Category="Montages")
	UAnimMontage* DodgeMontage;

	FTimerHandle DeathTimer;

public:
	FORCEINLINE ECharacterState GetCharacterState() const { return CharacterState; }
};
