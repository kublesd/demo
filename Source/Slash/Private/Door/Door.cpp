#include "Door/Door.h"

#include "Characters/SlashCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

ADoor::ADoor()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	Doorway = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Doorway"));
	Doorway->SetupAttachment(SceneRoot);
	Doorway->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	LeftDoor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door Left"));
	LeftDoor->SetupAttachment(Doorway);
	LeftDoor->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	RightDoor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Door Right"));
	RightDoor->SetupAttachment(Doorway);
	RightDoor->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger Box"));
	TriggerBox->SetupAttachment(SceneRoot);
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void ADoor::BeginPlay()
{
	Super::BeginPlay();

	if (TriggerBox)
	{
		TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnTriggerBeginOverlap);
		TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ADoor::OnTriggerEndOverlap);
	}

	LeftClosedRotation = LeftDoor ? LeftDoor->GetRelativeRotation() : FRotator::ZeroRotator;
	RightClosedRotation = RightDoor ? RightDoor->GetRelativeRotation() : FRotator::ZeroRotator;

	LeftOpenRotation = LeftClosedRotation + FRotator(0.f, OpenAngle, 0.f);
	RightOpenRotation = RightClosedRotation + FRotator(0.f, -OpenAngle, 0.f);
}

void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateDoorRotation(DeltaTime);
}

void ADoor::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent,
                                  AActor* OtherActor,
                                  UPrimitiveComponent* OtherComp,
                                  int32 OtherBodyIndex,
                                  bool bFromSweep,
                                  const FHitResult& SweepResult)
{
	if (!IsValidOpener(OtherActor))
	{
		return;
	}

	++ValidOverlappingCount;
	bShouldOpen = true;

	HandleDoorBeginOverlap(OtherActor);
}

void ADoor::OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComponent,
                                AActor* OtherActor,
                                UPrimitiveComponent* OtherComp,
                                int32 OtherBodyIndex)
{
	if (!IsValidOpener(OtherActor))
	{
		return;
	}

	ValidOverlappingCount = FMath::Max(0, ValidOverlappingCount - 1);

	if (bAutoClose && ValidOverlappingCount == 0)
	{
		bShouldOpen = false;
	}

	HandleDoorEndOverlap(OtherActor);
}

void ADoor::UpdateDoorRotation(float DeltaTime)
{
	if (!LeftDoor || !RightDoor)
	{
		return;
	}

	const FRotator TargetLeft = bShouldOpen ? LeftOpenRotation : LeftClosedRotation;
	const FRotator TargetRight = bShouldOpen ? RightOpenRotation : RightClosedRotation;
	const float Speed = bShouldOpen ? OpenSpeed : CloseSpeed;

	const FRotator NewLeft = FMath::RInterpTo(LeftDoor->GetRelativeRotation(), TargetLeft, DeltaTime, Speed);
	const FRotator NewRight = FMath::RInterpTo(RightDoor->GetRelativeRotation(), TargetRight, DeltaTime, Speed);

	LeftDoor->SetRelativeRotation(NewLeft);
	RightDoor->SetRelativeRotation(NewRight);
}

bool ADoor::IsValidOpener(AActor* OtherActor) const
{
	if (!IsValid(OtherActor))
	{
		return false;
	}

	if (bOnlyPlayerCanTrigger && Cast<ASlashCharacter>(OtherActor) == nullptr)
	{
		return false;
	}

	if (!bRequireKeyToOpen)
	{
		return true;
	}

	return HasRequiredKey(OtherActor);
}

bool ADoor::HasRequiredKey(AActor* OtherActor) const
{
	if (!IsValid(OtherActor))
	{
		return false;
	}

	if (RequiredKeyTag.IsNone())
	{
		return false;
	}

	return OtherActor->ActorHasTag(RequiredKeyTag);
}

void ADoor::HandleDoorBeginOverlap_Implementation(AActor* OtherActor)
{
}

void ADoor::HandleDoorEndOverlap_Implementation(AActor* OtherActor)
{
}
