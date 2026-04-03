#include "Components/MeleeHitTraceComponent.h"

#include "Components/ChaosFieldAttackComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Interfaces/HitInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/Pawn.h"

UMeleeHitTraceComponent::UMeleeHitTraceComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UMeleeHitTraceComponent::RegisterTraceChannel(const FMeleeTraceChannelConfig& InConfig)
{
	if (InConfig.ChannelName.IsNone() || InConfig.CollisionComponent == nullptr)
	{
		return false;
	}

	Channels.Add(InConfig.ChannelName, InConfig);

	if (FMeleeTraceChannelConfig* NewConfig = Channels.Find(InConfig.ChannelName))
	{
		BindOverlap(*NewConfig);
		return true;
	}

	return false;
}

bool UMeleeHitTraceComponent::EnableTraceChannel(FName ChannelName, bool bResetIgnoredActors)
{
	FMeleeTraceChannelConfig* Channel = GetChannel(ChannelName);
	if (!Channel)
	{
		return false;
	}

	Channel->bEnabled = true;
	if (bResetIgnoredActors)
	{
		Channel->IgnoredActors.Empty();
	}
	return true;
}

bool UMeleeHitTraceComponent::DisableTraceChannel(FName ChannelName, bool bClearIgnoredActors)
{
	FMeleeTraceChannelConfig* Channel = GetChannel(ChannelName);
	if (!Channel)
	{
		return false;
	}

	Channel->bEnabled = false;
	if (bClearIgnoredActors)
	{
		Channel->IgnoredActors.Empty();
	}
	return true;
}

bool UMeleeHitTraceComponent::ProcessOverlapForChannel(FName ChannelName, UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	FMeleeTraceChannelConfig* Channel = GetChannel(ChannelName);
	if (!Channel)
	{
		return false;
	}
	if (!Channel->bEnabled)
	{
		return false;
	}

	if (OtherActor == nullptr || OtherActor == GetOwner())
	{
		return false;
	}

	FMeleeHitResult HitResult;
	if (!DoTrace(*Channel, HitResult))
	{
		return false;
	}

	return HitTarget(*Channel, HitResult);
}

bool UMeleeHitTraceComponent::ProcessOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OverlappedComponent)
	{
		return false;
	}

	for (TPair<FName, FMeleeTraceChannelConfig>& Pair : Channels)
	{
		if (Pair.Value.CollisionComponent == OverlappedComponent)
		{
			return ProcessOverlapForChannel(Pair.Key, OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
		}
	}

	return false;
}

void UMeleeHitTraceComponent::HandleCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ProcessOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}

FMeleeTraceChannelConfig* UMeleeHitTraceComponent::GetChannel(FName ChannelName)
{
	return Channels.Find(ChannelName);
}

bool UMeleeHitTraceComponent::DoTrace(FMeleeTraceChannelConfig& Channel, FMeleeHitResult& OutHitResult) const
{
	FVector TraceStart = FVector::ZeroVector;
	FVector TraceEnd = FVector::ZeroVector;
	FRotator TraceRotation = FRotator::ZeroRotator;

	if (Channel.TraceStartComponent && Channel.TraceEndComponent)
	{
		TraceStart = Channel.TraceStartComponent->GetComponentLocation();
		TraceEnd = Channel.TraceEndComponent->GetComponentLocation();
		TraceRotation = Channel.TraceStartComponent->GetComponentRotation();
	}
	else if (Channel.TraceSourceMesh && !Channel.StartSocketName.IsNone() && !Channel.EndSocketName.IsNone())
	{
		TraceStart = Channel.TraceSourceMesh->GetSocketLocation(Channel.StartSocketName);
		TraceEnd = Channel.TraceSourceMesh->GetSocketLocation(Channel.EndSocketName);
		TraceRotation = (TraceEnd - TraceStart).IsNearlyZero() ? Channel.TraceSourceMesh->GetComponentRotation() : (TraceEnd - TraceStart).Rotation();
	}
	else
	{
		return false;
	}

	TArray<AActor*> ActorsToIgnore;
	if (AActor* OwnerActor = GetOwner())
	{
		ActorsToIgnore.AddUnique(OwnerActor);
	}

	for (AActor* IgnoredActor : Channel.IgnoredActors)
	{
		if (IgnoredActor)
		{
			ActorsToIgnore.AddUnique(IgnoredActor);
		}
	}

	FHitResult BoxHit;
	UKismetSystemLibrary::BoxTraceSingle(this, TraceStart, TraceEnd, Channel.TraceExtent, TraceRotation, TraceTypeQuery1, false, ActorsToIgnore, Channel.bUseDebugDraw ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None, BoxHit, true);

	OutHitResult.bHit = BoxHit.GetActor() != nullptr;
	OutHitResult.HitActor = BoxHit.GetActor();
	OutHitResult.ImpactPoint = BoxHit.ImpactPoint;

	return OutHitResult.bHit;
}

bool UMeleeHitTraceComponent::HitTarget(FMeleeTraceChannelConfig& Channel, const FMeleeHitResult& HitResult)
{
	AActor* HitActor = HitResult.HitActor;
	if (!CanHit(Channel, HitActor))
	{
		return false;
	}

	AController* InstigatorController = nullptr;
	if (AActor* OwnerActor = GetOwner())
	{
		if (APawn* InstigatorPawn = OwnerActor->GetInstigator())
		{
			InstigatorController = InstigatorPawn->GetController();
		}
	}

	if (Channel.DamageConfig.bApplyDamage)
	{
		UGameplayStatics::ApplyDamage(HitActor, Channel.DamageConfig.BaseDamage, InstigatorController, GetOwner(), nullptr);
	}

	if (Channel.DamageConfig.bCallHitInterface && HitActor->GetClass()->ImplementsInterface(UHitInterface::StaticClass()))
	{
		IHitInterface::Execute_GetHit(HitActor, HitResult.ImpactPoint, GetOwner());
	}

	if (Channel.DamageConfig.bTriggerChaosField)
	{
		if (UChaosFieldAttackComponent* ChaosFieldComponent = GetChaosComp())
		{
			ChaosFieldComponent->TriggerFieldAt(HitResult.ImpactPoint);
		}
	}

	Channel.IgnoredActors.AddUnique(HitActor);
	return true;
}

bool UMeleeHitTraceComponent::CanHit(const FMeleeTraceChannelConfig& Channel, AActor* HitActor) const
{
	if (HitActor == nullptr || HitActor == GetOwner())
	{
		return false;
	}

	if (Channel.IgnoredActors.Contains(HitActor))
	{
		return false;
	}

	if (Channel.DamageConfig.bRequireTargetTag && !Channel.DamageConfig.RequiredTargetTag.IsNone() && !HitActor->ActorHasTag(Channel.DamageConfig.RequiredTargetTag))
	{
		return false;
	}

	return true;
}

void UMeleeHitTraceComponent::BindOverlap(FMeleeTraceChannelConfig& Channel)
{
	if (Channel.CollisionComponent)
	{
		Channel.CollisionComponent->OnComponentBeginOverlap.RemoveDynamic(this, &UMeleeHitTraceComponent::HandleCollisionBeginOverlap);
		Channel.CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &UMeleeHitTraceComponent::HandleCollisionBeginOverlap);
	}
}

void UMeleeHitTraceComponent::UnbindOverlap(FMeleeTraceChannelConfig& Channel)
{
	if (Channel.CollisionComponent)
	{
		Channel.CollisionComponent->OnComponentBeginOverlap.RemoveDynamic(this, &UMeleeHitTraceComponent::HandleCollisionBeginOverlap);
	}
}

UChaosFieldAttackComponent* UMeleeHitTraceComponent::GetChaosComp() const
{
	if (AActor* OwnerActor = GetOwner())
	{
		return OwnerActor->FindComponentByClass<UChaosFieldAttackComponent>();
	}

	return nullptr;
}
