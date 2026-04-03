// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/PickUpInterface.h"
#include "Items/Item.h"
#include "Soul.generated.h"

class UNiagaraSystem;
/**
 * 
 */
UCLASS()
class SLASH_API ASoul : public AItem
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                             const FHitResult& SweepResult) override;

	void EnablePickUp();

private:
	UPROPERTY(EditAnywhere, Category="Soul Properties")
	int32 Souls;

	double DesiredZ;

	UPROPERTY(EditAnywhere)
	double DriftRate = -15.f;

	UPROPERTY(EditAnywhere, Category="Soul Properties")
	float PickUpDelay = 0.5f;

	bool bCanBePickedUp = false;

public:
	FORCEINLINE int32 GetSouls() const { return Souls; }
	FORCEINLINE void SetSouls(int32 AmountOfSouls) { Souls = AmountOfSouls; }
};
