#include "Enemy/DualWeaponEnemy.h"

#include "Components/BoxComponent.h"
#include "Components/MeleeHitTraceComponent.h"

ADualWeaponEnemy::ADualWeaponEnemy()
{
	SecondWeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SecondWeaponBox"));
	SecondWeaponBox->SetupAttachment(GetMesh(), SecondWeaponAttachSocketName);
	SecondWeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SecondWeaponBox->SetCollisionResponseToAllChannels(ECR_Overlap);
	SecondWeaponBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	RegisterWeaponBox(SecondWeaponBox);
}

void ADualWeaponEnemy::BeginPlay()
{
	Super::BeginPlay();

	if (SecondWeaponBox && GetMesh())
	{
		const bool bAttached = SecondWeaponBox->AttachToComponent(
			GetMesh(),
			FAttachmentTransformRules::SnapToTargetNotIncludingScale,
			SecondWeaponAttachSocketName);

		RegisterWeaponBox(SecondWeaponBox);
		RegisterWeaponTraceChannelForBox(SecondWeaponBox);

		UE_LOG(LogTemp, Warning,
			TEXT("[DualEnemy][Attach] Enemy=%s Box=%s Socket=%s Attached=%d RelativeLoc=%s"),
			*GetNameSafe(this),
			*GetNameSafe(SecondWeaponBox),
			*SecondWeaponAttachSocketName.ToString(),
			bAttached ? 1 : 0,
			*SecondWeaponBox->GetRelativeLocation().ToString());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[DualEnemy][Attach] Enemy=%s Missing SecondWeaponBox or Mesh"), *GetNameSafe(this));
	}
}

void ADualWeaponEnemy::EnablePrimaryWeaponCollision()
{
	SetSpecificWeaponCollisionEnabled(GetPrimaryWeaponBox(), ECollisionEnabled::QueryOnly);
}

void ADualWeaponEnemy::DisablePrimaryWeaponCollision()
{
	SetSpecificWeaponCollisionEnabled(GetPrimaryWeaponBox(), ECollisionEnabled::NoCollision);
}

void ADualWeaponEnemy::EnableSecondWeaponCollision()
{
	SetSpecificWeaponCollisionEnabled(SecondWeaponBox, ECollisionEnabled::QueryOnly);
}

void ADualWeaponEnemy::DisableSecondWeaponCollision()
{
	SetSpecificWeaponCollisionEnabled(SecondWeaponBox, ECollisionEnabled::NoCollision);
}

bool ADualWeaponEnemy::GetTraceSocketNamesForBox(const UPrimitiveComponent* OverlappedComponent, FName& StartSocket,
                                                 FName& EndSocket) const
{
	if (OverlappedComponent == SecondWeaponBox)
	{
		StartSocket = SecondWeaponTraceStartSocketName;
		EndSocket = SecondWeaponTraceEndSocketName;
		return true;
	}

	return Super::GetTraceSocketNamesForBox(OverlappedComponent, StartSocket, EndSocket);
}

void ADualWeaponEnemy::SetSpecificWeaponCollisionEnabled(UBoxComponent* BoxComponent,
                                                         ECollisionEnabled::Type CollisionEnabled)
{
	if (BoxComponent)
	{
		BoxComponent->SetCollisionEnabled(CollisionEnabled);
	}

	if (UMeleeHitTraceComponent* HitTraceComp = GetMeleeHitTraceComponent())
	{
		const FName ChannelName = GetTraceChannelNameForBox(BoxComponent);
		UE_LOG(LogTemp, Warning,
			TEXT("[DualEnemy][Collision] Enemy=%s Box=%s Channel=%s CollisionEnabled=%d"),
			*GetNameSafe(this),
			*GetNameSafe(BoxComponent),
			*ChannelName.ToString(),
			static_cast<int32>(CollisionEnabled));

		if (!ChannelName.IsNone())
		{
			if (CollisionEnabled == ECollisionEnabled::NoCollision)
			{
				HitTraceComp->DisableTraceChannel(ChannelName, true);
			}
			else
			{
				HitTraceComp->EnableTraceChannel(ChannelName, true);
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[DualEnemy][Collision] Enemy=%s MeleeHitTraceComponent is null"), *GetNameSafe(this));
	}
}
