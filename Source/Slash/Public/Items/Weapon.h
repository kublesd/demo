// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "Weapon.generated.h"

class UBoxComponent;
class UChaosFieldAttackComponent;
class UMeleeHitTraceComponent;

/**
 *
 */
UCLASS()
class SLASH_API AWeapon : public AItem
{
	GENERATED_BODY()

public:
	AWeapon();

	void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName) const;
	void PlayEquipSound();
	void DisableSpherecollision();
	void DeactivateEmbers();
	void SetWeaponCollisionAndTraceEnabled(ECollisionEnabled::Type CollisionEnabled);

	void Equip(USceneComponent* InParent, const FName& InSocketName, AActor* NewOwner,
	           APawn* NewInstigator);

protected:
	virtual void BeginPlay() override;

private:
	void RegisterWeaponTraceChannel();

	UPROPERTY(EditAnywhere, Category = "Weapon Properties")
	FVector BoxTraceExtent = FVector(5.f);

	UPROPERTY(EditAnywhere, Category ="Weapon Properties")
	bool bShowBoxDebug = false;

	UPROPERTY(EditAnywhere, Category="Weapon Properties")
	USoundBase* EquipSound;

	UPROPERTY(VisibleAnywhere, Category="Weapon Properties")
	UBoxComponent* WeaponBox;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* BoxTraceStart;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* BoxTraceEnd;

	UPROPERTY(EditAnywhere, Category="Weapon Properties")
	float Damage = 20;

	UPROPERTY(VisibleAnywhere, Category="Weapon Properties")
	UChaosFieldAttackComponent* ChaosFieldAttackComponent;

	UPROPERTY(VisibleAnywhere, Category="Weapon Properties")
	UMeleeHitTraceComponent* MeleeHitTraceComponent;

	UPROPERTY(VisibleAnywhere, Category="Weapon Properties")
	FName WeaponTraceChannelName = FName("Weapon");

public:
	FORCEINLINE UBoxComponent* GetWeaponBox() const { return WeaponBox; }
};
