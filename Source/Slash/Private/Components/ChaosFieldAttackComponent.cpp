#include "Components/ChaosFieldAttackComponent.h"

#include "Field/FieldSystemComponent.h"
#include "Field/FieldSystemObjects.h"
#include "TimerManager.h"

UChaosFieldAttackComponent::UChaosFieldAttackComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	FieldSystemComponent = nullptr;
	RadialFalloff = nullptr;
	RadialVector = nullptr;
	MetaDataFilter = nullptr;
}

void UChaosFieldAttackComponent::BeginPlay()
{
	Super::BeginPlay();
	SetupFieldComp();
}

void UChaosFieldAttackComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(ForceFieldTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void UChaosFieldAttackComponent::TriggerFieldAt(const FVector& FieldLocation)
{
	SetupFieldComp();
	if (!FieldSystemComponent)
	{
		return;
	}

	if (bEnableStrainField)
	{
		ApplyStrain(FieldLocation);
	}

	if (bEnableForceField)
	{
		PendingLocation = FieldLocation;

		if (UWorld* World = GetWorld())
		{
			if (ForceDelay <= 0.f)
			{
				ApplyForce(PendingLocation);
			}
			else
			{
				World->GetTimerManager().SetTimer(ForceFieldTimerHandle, this, &UChaosFieldAttackComponent::ApplyForceDelay, ForceDelay, false);
			}
		}
	}
}

void UChaosFieldAttackComponent::SetupFieldComp()
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	if (!FieldSystemComponent)
	{
		FieldSystemComponent = Owner->FindComponentByClass<UFieldSystemComponent>();
		if (!FieldSystemComponent)
		{
			return;
		}
	}

	if (!RadialFalloff)
	{
		RadialFalloff = NewObject<URadialFalloff>(this);
	}

	if (!RadialVector)
	{
		RadialVector = NewObject<URadialVector>(this);
	}

	if (!MetaDataFilter)
	{
		MetaDataFilter = NewObject<UFieldSystemMetaDataFilter>(this);
		if (MetaDataFilter)
		{
			MetaDataFilter->SetMetaDataFilterType(EFieldFilterType::Field_Filter_Dynamic, EFieldObjectType::Field_Object_Destruction, EFieldPositionType::Field_Position_CenterOfMass);
		}
	}
}

void UChaosFieldAttackComponent::ApplyStrain(const FVector& FieldLocation)
{
	if (!FieldSystemComponent || !RadialFalloff)
	{
		return;
	}

	RadialFalloff->SetRadialFalloff(StrainMagnitude, 0.f, 1.f, 0.f, FieldRadius, FieldLocation, EFieldFalloffType::Field_FallOff_None);
	FieldSystemComponent->ApplyPhysicsField(true, EFieldPhysicsType::Field_ExternalClusterStrain, bUseMetaDataFilter ? MetaDataFilter : nullptr, RadialFalloff);
}

void UChaosFieldAttackComponent::ApplyForce(const FVector& FieldLocation)
{
	if (!FieldSystemComponent || !RadialVector)
	{
		return;
	}

	RadialVector->SetRadialVector(ForceMagnitude, FieldLocation);
	FieldSystemComponent->ApplyPhysicsField(true, EFieldPhysicsType::Field_LinearForce, bUseMetaDataFilter ? MetaDataFilter : nullptr, RadialVector);
}

void UChaosFieldAttackComponent::ApplyForceDelay()
{
	ApplyForce(PendingLocation);
}
