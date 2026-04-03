#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MeleeHitTraceComponent.generated.h"

class UChaosFieldAttackComponent;
class UPrimitiveComponent;
class USceneComponent;
class USkeletalMeshComponent;

USTRUCT(BlueprintType)
struct FMeleeDamageConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Damage")
	float BaseDamage = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Damage")
	bool bApplyDamage = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Damage")
	bool bCallHitInterface = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Damage")
	bool bTriggerChaosField = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Target Filter")
	bool bRequireTargetTag = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Target Filter")
	FName RequiredTargetTag = NAME_None;

};

USTRUCT(BlueprintType)
struct FMeleeTraceChannelConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Channel")
	FName ChannelName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Channel")
	UPrimitiveComponent* CollisionComponent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Trace")
	USceneComponent* TraceStartComponent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Trace")
	USceneComponent* TraceEndComponent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Trace")
	USkeletalMeshComponent* TraceSourceMesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Trace")
	FName StartSocketName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Trace")
	FName EndSocketName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Trace")
	FVector TraceExtent = FVector(5.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Trace")
	bool bUseDebugDraw = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Channel")
	bool bEnabled = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Melee Hit|Damage")
	FMeleeDamageConfig DamageConfig;

	UPROPERTY(Transient)
	TArray<AActor*> IgnoredActors;
};

USTRUCT(BlueprintType)
struct FMeleeHitResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Melee Hit")
	bool bHit = false;

	UPROPERTY(BlueprintReadOnly, Category="Melee Hit")
	AActor* HitActor = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Melee Hit")
	FVector ImpactPoint = FVector::ZeroVector;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SLASH_API UMeleeHitTraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMeleeHitTraceComponent();

	UFUNCTION(BlueprintCallable, Category="Melee Hit")
	bool RegisterTraceChannel(const FMeleeTraceChannelConfig& InConfig);

	UFUNCTION(BlueprintCallable, Category="Melee Hit")
	bool EnableTraceChannel(FName ChannelName, bool bResetIgnoredActors = true);

	UFUNCTION(BlueprintCallable, Category="Melee Hit")
	bool DisableTraceChannel(FName ChannelName, bool bClearIgnoredActors = true);

	UFUNCTION(BlueprintCallable, Category="Melee Hit")
	bool ProcessOverlapForChannel(FName ChannelName, UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable, Category="Melee Hit")
	bool ProcessOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	UFUNCTION()
	void HandleCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	FMeleeTraceChannelConfig* GetChannel(FName ChannelName);
	bool DoTrace(FMeleeTraceChannelConfig& Channel, FMeleeHitResult& OutHitResult) const;
	bool HitTarget(FMeleeTraceChannelConfig& Channel, const FMeleeHitResult& HitResult);
	bool CanHit(const FMeleeTraceChannelConfig& Channel, AActor* HitActor) const;
	void BindOverlap(FMeleeTraceChannelConfig& Channel);
	void UnbindOverlap(FMeleeTraceChannelConfig& Channel);
	UChaosFieldAttackComponent* GetChaosComp() const;

	TMap<FName, FMeleeTraceChannelConfig> Channels;
};
