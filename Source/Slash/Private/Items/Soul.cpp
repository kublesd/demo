// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Soul.h"
#include "Interfaces/PickUpInterface.h"
#include "Kismet/KismetSystemLibrary.h"

void ASoul::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const double LocationZ = GetActorLocation().Z;
	if (LocationZ > DesiredZ)
	{
		AddActorWorldOffset(FVector(0.f, 0.f, DriftRate * DeltaSeconds));
	}
}

void ASoul::BeginPlay()
{
	Super::BeginPlay();

	const FVector Start = GetActorLocation();
	const FVector End = Start - FVector(0.f, 0.f, 2000.f);
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(ObjectTypeQuery1);
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(GetOwner());
	FHitResult HitResult;
	UKismetSystemLibrary::LineTraceSingleForObjects(this, Start, End, ObjectTypes, false, ActorsToIgnore,
	                                                EDrawDebugTrace::None, HitResult, true);
	DesiredZ = HitResult.ImpactPoint.Z + 50.f;

	if (PickUpDelay > 0.f)
	{
		FTimerHandle PickUpDelayTimer;
		GetWorldTimerManager().SetTimer(PickUpDelayTimer, this, &ASoul::EnablePickUp, PickUpDelay, false);
	}
	else
	{
		EnablePickUp();
	}
}

void ASoul::EnablePickUp()
{
	bCanBePickedUp = true;
}

void ASoul::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                            UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                            const FHitResult& SweepResult)
{
	if (!bCanBePickedUp)
	{
		return;
	}

	IPickUpInterface* PickUpInterface = Cast<IPickUpInterface>(OtherActor);
	if (PickUpInterface)
	{
		PickUpInterface->AddSouls(this);
		SpawnPickUpSystem();
		SpawnPickUpSound();
		Destroy();
	}
}
