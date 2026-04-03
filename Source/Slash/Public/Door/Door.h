#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

class UBoxComponent;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class SLASH_API ADoor : public AActor
{
	GENERATED_BODY()

public:
	ADoor();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                           AActor* OtherActor,
	                           UPrimitiveComponent* OtherComp,
	                           int32 OtherBodyIndex,
	                           bool bFromSweep,
	                           const FHitResult& SweepResult);

	UFUNCTION()
	void OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComponent,
	                         AActor* OtherActor,
	                         UPrimitiveComponent* OtherComp,
	                         int32 OtherBodyIndex);

	UFUNCTION(BlueprintNativeEvent, Category="Door|Events")
	void HandleDoorBeginOverlap(AActor* OtherActor);

	UFUNCTION(BlueprintNativeEvent, Category="Door|Events")
	void HandleDoorEndOverlap(AActor* OtherActor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Door", meta=(AllowPrivateAccess="true"))
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Door", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* Doorway;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Door", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* LeftDoor;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Door", meta=(AllowPrivateAccess="true"))
	UStaticMeshComponent* RightDoor;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Door", meta=(AllowPrivateAccess="true"))
	UBoxComponent* TriggerBox;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings", meta=(AllowPrivateAccess="true", ClampMin="0.0", UIMin="0.0"))
	float OpenAngle = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings", meta=(AllowPrivateAccess="true", ClampMin="0.0", UIMin="0.0"))
	float OpenSpeed = 3.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings", meta=(AllowPrivateAccess="true", ClampMin="0.0", UIMin="0.0"))
	float CloseSpeed = 3.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings", meta=(AllowPrivateAccess="true"))
	bool bAutoClose = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Door|Settings", meta=(AllowPrivateAccess="true"))
	bool bOnlyPlayerCanTrigger = true;

private:
	void UpdateDoorRotation(float DeltaTime);
	bool IsValidOpener(AActor* OtherActor) const;
	bool HasRequiredKey(AActor* OtherActor) const;

	FRotator LeftClosedRotation;
	FRotator RightClosedRotation;
	FRotator LeftOpenRotation;
	FRotator RightOpenRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Door|Access", meta=(AllowPrivateAccess="true"))
	bool bRequireKeyToOpen = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Door|Access", meta=(AllowPrivateAccess="true"))
	FName RequiredKeyTag = FName("DoorKey");

	bool bShouldOpen = false;
	int32 ValidOverlappingCount = 0;
};
