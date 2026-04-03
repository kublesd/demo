// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapon.h"

#include "NiagaraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Components/ChaosFieldAttackComponent.h"
#include "Components/MeleeHitTraceComponent.h"
#include "Kismet/GameplayStatics.h"

AWeapon::AWeapon()
{
	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Weapon Box"));
	WeaponBox->SetupAttachment(GetRootComponent());
	WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponBox->SetCollisionResponseToAllChannels(ECR_Overlap);
	WeaponBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace Start"));
	BoxTraceStart->SetupAttachment(GetRootComponent());

	BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace End"));
	BoxTraceEnd->SetupAttachment(GetRootComponent());

	ChaosFieldAttackComponent = CreateDefaultSubobject<UChaosFieldAttackComponent>(TEXT("ChaosFieldAttackComponent"));
	MeleeHitTraceComponent = CreateDefaultSubobject<UMeleeHitTraceComponent>(TEXT("MeleeHitTraceComponent"));
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();

	RegisterWeaponTraceChannel();
}

void AWeapon::AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName) const
{
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(InParent, TransformRules, InSocketName);
}

void AWeapon::PlayEquipSound()
{
	if (EquipSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation());
	}
}

void AWeapon::DisableSpherecollision()
{
	if (Sphere)
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AWeapon::DeactivateEmbers()
{
	if (ItemEffect)
	{
		ItemEffect->Deactivate();
	}
}

void AWeapon::Equip(USceneComponent* InParent, const FName& InSocketName, AActor* NewOwner,
                    APawn* NewInstigator)
{
	ItemState = EItemState::EIS_Equip;
	SetOwner(NewOwner);
	SetInstigator(NewInstigator);
	AttachMeshToSocket(InParent, InSocketName);
	DisableSpherecollision();
	PlayEquipSound();
	DeactivateEmbers();
	SetWeaponCollisionAndTraceEnabled(ECollisionEnabled::NoCollision);
}

void AWeapon::SetWeaponCollisionAndTraceEnabled(ECollisionEnabled::Type CollisionEnabled)
{
	if (WeaponBox)
	{
		WeaponBox->SetCollisionEnabled(CollisionEnabled);
	}

	if (MeleeHitTraceComponent)
	{
		if (CollisionEnabled == ECollisionEnabled::NoCollision)
		{
			MeleeHitTraceComponent->DisableTraceChannel(WeaponTraceChannelName, true);
		}
		else
		{
			MeleeHitTraceComponent->EnableTraceChannel(WeaponTraceChannelName, true);
		}
	}
}

void AWeapon::RegisterWeaponTraceChannel()
{
	if (MeleeHitTraceComponent == nullptr)
	{
		return;
	}

	FMeleeTraceChannelConfig ChannelConfig;
	ChannelConfig.ChannelName = WeaponTraceChannelName;
	ChannelConfig.CollisionComponent = WeaponBox;
	ChannelConfig.TraceStartComponent = BoxTraceStart;
	ChannelConfig.TraceEndComponent = BoxTraceEnd;
	ChannelConfig.TraceExtent = BoxTraceExtent;
	ChannelConfig.bUseDebugDraw = bShowBoxDebug;
	ChannelConfig.bEnabled = false;
	ChannelConfig.DamageConfig.BaseDamage = Damage;
	ChannelConfig.DamageConfig.bApplyDamage = true;
	ChannelConfig.DamageConfig.bCallHitInterface = true;
	ChannelConfig.DamageConfig.bTriggerChaosField = true;

	MeleeHitTraceComponent->RegisterTraceChannel(ChannelConfig);
	MeleeHitTraceComponent->DisableTraceChannel(WeaponTraceChannelName, true);
}
