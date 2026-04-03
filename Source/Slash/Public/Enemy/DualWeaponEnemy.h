#pragma once

#include "CoreMinimal.h"
#include "Enemy/Enemy.h"
#include "DualWeaponEnemy.generated.h"

class UBoxComponent;

UCLASS()
class SLASH_API ADualWeaponEnemy : public AEnemy
{
	GENERATED_BODY()

public:
	ADualWeaponEnemy();

	UFUNCTION(BlueprintCallable, Category="Combat")
	void EnablePrimaryWeaponCollision();

	UFUNCTION(BlueprintCallable, Category="Combat")
	void DisablePrimaryWeaponCollision();

	UFUNCTION(BlueprintCallable, Category="Combat")
	void EnableSecondWeaponCollision();

	UFUNCTION(BlueprintCallable, Category="Combat")
	void DisableSecondWeaponCollision();

protected:
	virtual void BeginPlay() override;
	virtual bool GetTraceSocketNamesForBox(const UPrimitiveComponent* OverlappedComponent, FName& StartSocket,
	                                      FName& EndSocket) const override;

	void SetSpecificWeaponCollisionEnabled(UBoxComponent* BoxComponent, ECollisionEnabled::Type CollisionEnabled);

	UPROPERTY(VisibleAnywhere, Category="Combat")
	UBoxComponent* SecondWeaponBox;

	UPROPERTY(EditAnywhere, Category="Combat")
	FName SecondWeaponAttachSocketName = FName("LeftWeaponSocket");

	UPROPERTY(EditAnywhere, Category="Combat")
	FName SecondWeaponTraceStartSocketName = FName("LeftSwordStartSocket");

	UPROPERTY(EditAnywhere, Category="Combat")
	FName SecondWeaponTraceEndSocketName = FName("LeftSwordEndSocket");

};
