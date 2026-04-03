#include "Enemy/Enemy.h"
#include "AIController.h"
#include "Components/AttributeComponent.h"
#include "Components/BoxComponent.h"
#include "Components/ChaosFieldAttackComponent.h"
#include "Components/MeleeHitTraceComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HUD/HealthBarComponent.h"
#include "Items/Soul.h"
#include "Kismet/GameplayStatics.h"
#include "Navigation/PathFollowingComponent.h"
#include "NavigationSystem.h"
#include "Perception/PawnSensingComponent.h"

AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	GetMesh()->SetCollisionObjectType(ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);

	HealthBarWidget = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBar"));
	HealthBarWidget->SetupAttachment(GetRootComponent());

	PawnSensingComponent = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensingComponent"));
	PawnSensingComponent->SightRadius = 4000.f;
	PawnSensingComponent->SetPeripheralVisionAngle(45.f);

	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponBox"));
	WeaponBox->SetupAttachment(GetMesh(), WeaponAttachSocketName);
	WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponBox->SetCollisionResponseToAllChannels(ECR_Overlap);
	WeaponBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	RegisterWeaponBox(WeaponBox);

	ChaosFieldAttackComponent = CreateDefaultSubobject<UChaosFieldAttackComponent>(TEXT("ChaosFieldAttackComponent"));
	MeleeHitTraceComponent = CreateDefaultSubobject<UMeleeHitTraceComponent>(TEXT("MeleeHitTraceComponent"));
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (IsDead())
	{
		return;
	}
	if (EnemyState > EEnemyState::EES_Patrolling)
	{
		CheckCombatTarget();
	}
	else
	{
		CheckPatrolTarget();
	}
}

float AEnemy::TakeDamage(float DamageAmount, const struct FDamageEvent& DamageEvent, class AController* EventInstigator,
                         AActor* DamageCauser)
{
	HandleDamage(DamageAmount);
	if (!IsDead())
	{
		ShowHealthBar();
	}
	CombatTarget = EventInstigator ? EventInstigator->GetPawn() : nullptr;

	if (IsInsideAttackRadius())
	{
		EnemyState = EEnemyState::EES_Attacking;
	}
	else if (IsOutsideAttackRadius())
	{
		ChaseTarget();
	}

	return DamageAmount;
}

void AEnemy::GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter)
{
	Super::GetHit_Implementation(ImpactPoint, Hitter);
	if (!IsDead())
	{
		ShowHealthBar();
	}
	ClearPatrolTimer();
	ClearAttackTimer();
	SetEnemyWeaponCollisionEnabled(ECollisionEnabled::NoCollision);
	StopMontage(0.25, AttackMontage);

	if (IsInsideAttackRadius())
	{
		if (!IsDead())
		{
			StartAttackTimer();
		}
	}
}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	PawnSensingComponent->OnSeePawn.AddDynamic(this, &AEnemy::OnSeePawn);

	InitializeEnemy();
	RegisterWeaponTraceChannels();
	Tags.Add(FName("Enemy"));
}

void AEnemy::SpawnSoul()
{
	if (GetWorld() && SoulClass && Attributes)
	{
		const FTransform SpawnTransform(GetActorRotation(), GetActorLocation());
		ASoul* SpawnedSoul = GetWorld()->SpawnActorDeferred<ASoul>(SoulClass, SpawnTransform, this, nullptr,
		                                                           ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (SpawnedSoul)
		{
			SpawnedSoul->SetSouls(Attributes->GetSouls());
			UGameplayStatics::FinishSpawningActor(SpawnedSoul, SpawnTransform);
		}
	}
}

void AEnemy::Die_Implementation()
{
	if (bIsDead)
	{
		return;
	}
	bIsDead = true;

	ClearAttackTimer();
	EnemyState = EEnemyState::EES_Dead;
	SetLifeSpan(DeathLifeSpan);
	HideHealthBar();
	DisableCapsule();
	PlayDeathMontages();
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->bOrientRotationToMovement = false;
	SetEnemyWeaponCollisionEnabled(ECollisionEnabled::NoCollision);
	SpawnSoul();
}

void AEnemy::HandleDamage(float DamageAmount)
{
	Super::HandleDamage(DamageAmount);

	if (HealthBarWidget)
	{
		HealthBarWidget->SetHealthPercent(Attributes->GetHealthPercent());
	}
}

void AEnemy::Attack()
{
	if (IsDead())
	{
		return;
	}
	Super::Attack();
	EnemyState = EEnemyState::EES_Engaged;
	PlayAttackMontages();
}

bool AEnemy::CanAttack()
{
	return !IsDead() && IsInsideAttackRadius() && !IsAttacking() && !IsEngaged();
}

void AEnemy::AttackEnd()
{
	Super::AttackEnd();

	EnemyState = EEnemyState::EES_NoState;
	CheckCombatTarget();
}

int32 AEnemy::PlayDeathMontages()
{
	return Super::PlayDeathMontages();
}

void AEnemy::AnimNotify_DeathFreeze()
{
	if (!bIsDead)
	{
		return;
	}

	FreezeAnimation();
}

void AEnemy::InitializeEnemy()
{
	AIController = Cast<AAIController>(GetController());
	HideHealthBar();
	PatrolOrigin = GetActorLocation();
	StartPatrolling();
}

void AEnemy::CheckCombatTarget()
{
	if (!CombatTarget || CombatTarget->ActorHasTag(FName("Dead")))
	{
		ClearAttackTimer();
		LoseInterest();
		if (!IsEngaged())
		{
			StartPatrolling();
		}
	}
	else if (IsOutsideCombatRadius())
	{
		ClearAttackTimer();
		LoseInterest();
		if (!IsEngaged())
		{
			StartPatrolling();
		}
	}
	else if (IsOutsideAttackRadius() && !IsChasing())
	{
		ClearAttackTimer();
		if (!IsEngaged())
		{
			ChaseTarget();
		}
	}
	else if (CanAttack())
	{
		StartAttackTimer();
	}
}

void AEnemy::CheckPatrolTarget()
{
	if (bIsPatrolWaiting)
	{
		return;
	}

	if (PatrolTarget)
	{
		if (InTargetRange(PatrolTarget, AcceptanceRadius))
		{
			if (AIController)
			{
				AIController->StopMovement();
			}
			GetCharacterMovement()->StopMovementImmediately();
			GetCharacterMovement()->MaxWalkSpeed = PatrollingSpeed;
			PatrolTarget = ChoosePatrolTarget();
			StartPatrolWait();
		}
		return;
	}

	if (bHasCurrentPatrolLocation)
	{
		const double DistanceToPatrolLocation = FVector::Dist2D(CurrentPatrolLocation, GetActorLocation());
		if (DistanceToPatrolLocation <= AcceptanceRadius)
		{
			if (AIController)
			{
				AIController->StopMovement();
			}
			GetCharacterMovement()->StopMovementImmediately();
			GetCharacterMovement()->MaxWalkSpeed = PatrollingSpeed;
			bHasCurrentPatrolLocation = false;
			StartPatrolWait();
		}
		else if (AIController && AIController->GetMoveStatus() == EPathFollowingStatus::Idle)
		{
			// 移动结束但未命中距离判定时（常见于Z轴高度差），仍进入正常巡逻等待，避免0.2s循环
			bHasCurrentPatrolLocation = false;
			StartPatrolWait();
		}
	}
}

void AEnemy::PatrolTimerFinished()
{
	bIsPatrolWaiting = false;

	if (PatrolTarget)
	{
		MoveToTarget(PatrolTarget);
		return;
	}

	PatrolTarget = ChoosePatrolTarget();
	if (PatrolTarget)
	{
		MoveToTarget(PatrolTarget);
		return;
	}

	if (bUseRandomPatrolIfNoTargets)
	{
		FVector RandomPatrolLocation;
		if (TryGetRandomPatrolLocation(RandomPatrolLocation))
		{
			CurrentPatrolLocation = RandomPatrolLocation;
			bHasCurrentPatrolLocation = true;
			MoveToLocation(CurrentPatrolLocation);
			return;
		}
	}

	// 本轮没拿到可用目标时，短暂等待后重试，避免首次随机后停住
	StartPatrolWait(0.5f);
}

void AEnemy::StartPatrolWait(float WaitTime)
{
	bIsPatrolWaiting = true;

	const float Delay = WaitTime > 0.f ? WaitTime : FMath::RandRange(PatrolWaitMin, PatrolWaitMax);
	GetWorldTimerManager().SetTimer(PatrolTimer, this, &AEnemy::PatrolTimerFinished, Delay);
}

void AEnemy::HideHealthBar()
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
}

void AEnemy::ShowHealthBar()
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(true);
	}
}

void AEnemy::LoseInterest()
{
	CombatTarget = nullptr;
	HideHealthBar();
}

void AEnemy::StartPatrolling()
{
	EnemyState = EEnemyState::EES_Patrolling;
	GetCharacterMovement()->MaxWalkSpeed = PatrollingSpeed;

	if (!PatrolTarget)
	{
		PatrolTarget = ChoosePatrolTarget();
	}

	if (PatrolTarget)
	{
		MoveToTarget(PatrolTarget);
		return;
	}

	if (bUseRandomPatrolIfNoTargets)
	{
		FVector RandomPatrolLocation;
		if (TryGetRandomPatrolLocation(RandomPatrolLocation))
		{
			CurrentPatrolLocation = RandomPatrolLocation;
			bHasCurrentPatrolLocation = true;
			MoveToLocation(CurrentPatrolLocation);
		}
	}
}

void AEnemy::ChaseTarget()
{
	EnemyState = EEnemyState::EES_Chasing;
	GetCharacterMovement()->MaxWalkSpeed = ChasingSpeed;
	MoveToTarget(CombatTarget);
}

void AEnemy::ClearPatrolTimer()
{
	GetWorldTimerManager().ClearTimer(PatrolTimer);
	bIsPatrolWaiting = false;
}

bool AEnemy::IsOutsideCombatRadius()
{
	return !InTargetRange(CombatTarget, CombatRadius);
}

bool AEnemy::IsOutsideAttackRadius()
{
	return !InTargetRange(CombatTarget, AttackRadius);
}

bool AEnemy::IsInsideAttackRadius()
{
	return InTargetRange(CombatTarget, AttackRadius);
}

bool AEnemy::IsChasing()
{
	return EnemyState == EEnemyState::EES_Chasing;
}

bool AEnemy::IsAttacking()
{
	return EnemyState == EEnemyState::EES_Attacking;
}

bool AEnemy::IsDead()
{
	return EnemyState == EEnemyState::EES_Dead;
}

bool AEnemy::IsEngaged()
{
	return EnemyState == EEnemyState::EES_Engaged;
}

void AEnemy::StartAttackTimer()
{
	EnemyState = EEnemyState::EES_Attacking;
	const float AttackTime = FMath::RandRange(AttackMin, AttackMax);
	GetWorldTimerManager().SetTimer(AttackTimer, this, &AEnemy::Attack, AttackTime);
}

void AEnemy::ClearAttackTimer()
{
	GetWorldTimerManager().ClearTimer(AttackTimer);
}

bool AEnemy::InTargetRange(AActor* Target, double Radius)
{
	if (!Target)
	{
		return false;
	}

	const double DistanceToTarget = (Target->GetActorLocation() - GetActorLocation()).Length();
	return DistanceToTarget <= Radius;
}

void AEnemy::MoveToTarget(AActor* Target)
{
	if (!AIController || !Target)
	{
		return;
	}

	FAIMoveRequest Request;
	Request.SetGoalActor(Target);
	Request.SetAcceptanceRadius(AcceptanceRadius);
	AIController->MoveTo(Request);
}

bool AEnemy::TryGetRandomPatrolLocation(FVector& OutLocation) const
{
	if (!GetWorld())
	{
		return false;
	}

	UNavigationSystemV1* NavigationSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavigationSystem)
	{
		return false;
	}

	FNavLocation NavLocation;
	if (NavigationSystem->GetRandomReachablePointInRadius(PatrolOrigin, RandomPatrolRadius, NavLocation))
	{
		OutLocation = NavLocation.Location;
		return true;
	}

	if (NavigationSystem->GetRandomReachablePointInRadius(GetActorLocation(), RandomPatrolRadius, NavLocation))
	{
		OutLocation = NavLocation.Location;
		return true;
	}

	return false;
}

void AEnemy::MoveToLocation(const FVector& TargetLocation)
{
	if (!AIController)
	{
		return;
	}

	FAIMoveRequest Request;
	Request.SetGoalLocation(TargetLocation);
	Request.SetAcceptanceRadius(AcceptanceRadius);
	AIController->MoveTo(Request);
}

AActor* AEnemy::ChoosePatrolTarget()
{
	if (PatrolTargets.IsEmpty())
	{
		return nullptr;
	}

	const int32 Index = FMath::RandRange(0, PatrolTargets.Num() - 1);
	AActor* ChosenTarget = PatrolTargets[Index];
	return ChosenTarget;
}

void AEnemy::FreezeAnimation()
{
	USkeletalMeshComponent* MeshComp = GetMesh();
	if (!MeshComp)
	{
		return;
	}

	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();
	StopMontage(0.05f, DeathMontage);

	MeshComp->bPauseAnims = false;
	MeshComp->bNoSkeletonUpdate = false;
	MeshComp->SetCollisionProfileName(FName("Ragdoll"));
	MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MeshComp->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	MeshComp->SetAllBodiesSimulatePhysics(true);
	MeshComp->SetSimulatePhysics(true);
	MeshComp->SetAllPhysicsLinearVelocity(FVector::ZeroVector);
	MeshComp->SetAllPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	MeshComp->WakeAllRigidBodies();
}

void AEnemy::OnSeePawn(APawn* SeenPawn)
{
	if (!SeenPawn->ActorHasTag(FName("Engageable Target")))
	{
		return;
	}

	if (EnemyState == EEnemyState::EES_Patrolling)
	{
		CombatTarget = SeenPawn;
		ClearPatrolTimer();
		ChaseTarget();
	}
}

void AEnemy::EnableWeaponCollision()
{
	SetEnemyWeaponCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AEnemy::DisableWeaponCollision()
{
	SetEnemyWeaponCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemy::SetEnemyWeaponCollisionEnabled(ECollisionEnabled::Type CollisionEnabled)
{
	for (UBoxComponent* BoxComponent : WeaponBoxes)
	{
		if (BoxComponent)
		{
			BoxComponent->SetCollisionEnabled(CollisionEnabled);
		}
	}
	if (MeleeHitTraceComponent)
	{
		for (UBoxComponent* BoxComponent : WeaponBoxes)
		{
			const FName ChannelName = GetTraceChannelNameForBox(BoxComponent);
			if (ChannelName.IsNone())
			{
				continue;
			}

			if (CollisionEnabled == ECollisionEnabled::NoCollision)
			{
				MeleeHitTraceComponent->DisableTraceChannel(ChannelName, true);
			}
			else
			{
				MeleeHitTraceComponent->EnableTraceChannel(ChannelName, true);
			}
		}
	}
}

bool AEnemy::GetTraceSocketNamesForBox(const UPrimitiveComponent* OverlappedComponent, FName& StartSocket,
                                       FName& EndSocket) const
{
	if (OverlappedComponent == WeaponBox)
	{
		StartSocket = WeaponTraceStartSocketName;
		EndSocket = WeaponTraceEndSocketName;
		return true;
	}

	return false;
}

void AEnemy::RegisterWeaponBox(UBoxComponent* BoxComponent)
{
	if (BoxComponent)
	{
		WeaponBoxes.AddUnique(BoxComponent);
		if (!WeaponBoxChannelNames.Contains(BoxComponent))
		{
			const FName ChannelName = FName(*FString::Printf(TEXT("WeaponTrace_%d"), NextWeaponTraceChannelIndex++));
			WeaponBoxChannelNames.Add(BoxComponent, ChannelName);
		}
	}
}

FName AEnemy::GetTraceChannelNameForBox(const UPrimitiveComponent* OverlappedComponent) const
{
	const UBoxComponent* BoxComponent = Cast<UBoxComponent>(OverlappedComponent);
	if (BoxComponent == nullptr)
	{
		return NAME_None;
	}

	if (const FName* ChannelName = WeaponBoxChannelNames.Find(BoxComponent))
	{
		return *ChannelName;
	}

	return NAME_None;
}

void AEnemy::RegisterWeaponTraceChannels()
{
	if (MeleeHitTraceComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("[MeleeTrace][Register] Enemy=%s MeleeHitTraceComponent is null"), *GetNameSafe(this));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("[MeleeTrace][Register] Enemy=%s WeaponBoxes=%d"), *GetNameSafe(this), WeaponBoxes.Num());

	for (UBoxComponent* BoxComponent : WeaponBoxes)
	{
		RegisterWeaponTraceChannelForBox(BoxComponent);
	}
}

void AEnemy::RegisterWeaponTraceChannelForBox(UBoxComponent* BoxComponent)
{
	if (MeleeHitTraceComponent == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("[MeleeTrace][Register] Enemy=%s MeleeHitTraceComponent is null"), *GetNameSafe(this));
		return;
	}

	if (BoxComponent == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("[MeleeTrace][Register] Enemy=%s Box=null -> skip"), *GetNameSafe(this));
		return;
	}

	FName StartSocketName;
	FName EndSocketName;
	if (!GetTraceSocketNamesForBox(BoxComponent, StartSocketName, EndSocketName))
	{
		UE_LOG(LogTemp, Warning, TEXT("[MeleeTrace][Register] Enemy=%s Box=%s GetTraceSocketNamesForBox failed -> skip"),
			*GetNameSafe(this), *GetNameSafe(BoxComponent));
		return;
	}

	FMeleeTraceChannelConfig ChannelConfig;
	ChannelConfig.ChannelName = GetTraceChannelNameForBox(BoxComponent);
	ChannelConfig.CollisionComponent = BoxComponent;
	ChannelConfig.TraceSourceMesh = GetMesh();
	ChannelConfig.StartSocketName = StartSocketName;
	ChannelConfig.EndSocketName = EndSocketName;
	ChannelConfig.TraceExtent = BoxTraceExtent;
	ChannelConfig.bUseDebugDraw = bShowBoxDebug;
	ChannelConfig.bEnabled = false;
	ChannelConfig.DamageConfig.BaseDamage = Damage;
	ChannelConfig.DamageConfig.bApplyDamage = true;
	ChannelConfig.DamageConfig.bCallHitInterface = true;
	ChannelConfig.DamageConfig.bTriggerChaosField = true;
	ChannelConfig.DamageConfig.bRequireTargetTag = true;
	ChannelConfig.DamageConfig.RequiredTargetTag = FName("Engageable Target");
	MeleeHitTraceComponent->RegisterTraceChannel(ChannelConfig);
	MeleeHitTraceComponent->DisableTraceChannel(ChannelConfig.ChannelName, true);
	UE_LOG(LogTemp, Warning,
		TEXT("[MeleeTrace][Register] Enemy=%s Box=%s Channel=%s StartSocket=%s EndSocket=%s"),
		*GetNameSafe(this),
		*GetNameSafe(BoxComponent),
		*ChannelConfig.ChannelName.ToString(),
		*StartSocketName.ToString(),
		*EndSocketName.ToString());
}
