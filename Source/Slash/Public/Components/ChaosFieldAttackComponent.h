#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ChaosFieldAttackComponent.generated.h"

class UFieldSystemComponent;
class UFieldSystemMetaDataFilter;
class URadialFalloff;
class URadialVector;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SLASH_API UChaosFieldAttackComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UChaosFieldAttackComponent();

	UFUNCTION(BlueprintCallable, Category="Chaos Field")
	void TriggerFieldAt(const FVector& FieldLocation);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Chaos Field|Settings")
	bool bEnableStrainField = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Chaos Field|Settings")
	bool bEnableForceField = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Chaos Field|Settings", meta=(ClampMin="0.0"))
	float ForceDelay = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Chaos Field|Settings", meta=(ClampMin="0.0"))
	float FieldRadius = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Chaos Field|Settings")
	float StrainMagnitude = 1000000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Chaos Field|Settings")
	float ForceMagnitude = 500000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Chaos Field|Settings")
	bool bUseMetaDataFilter = true;

private:
	void SetupFieldComp();
	void ApplyStrain(const FVector& FieldLocation);
	void ApplyForce(const FVector& FieldLocation);
	void ApplyForceDelay();

	UPROPERTY(Transient)
	UFieldSystemComponent* FieldSystemComponent;

	UPROPERTY(Transient)
	URadialFalloff* RadialFalloff;

	UPROPERTY(Transient)
	URadialVector* RadialVector;

	UPROPERTY(Transient)
	UFieldSystemMetaDataFilter* MetaDataFilter;

	FVector PendingLocation = FVector::ZeroVector;

	FTimerHandle ForceFieldTimerHandle;
};
