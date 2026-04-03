#include "HUD/HealthBarComponent.h"

#include "Components/ProgressBar.h"
#include "HUD/HealthBar.h"

void UHealthBarComponent::BeginPlay()
{
	Super::BeginPlay();

	HealthBarWidget = Cast<UHealthBar>(GetUserWidgetObject());
}

void UHealthBarComponent::SetHealthPercent(float Percent)
{
	if (HealthBarWidget == nullptr)
	{
		HealthBarWidget = Cast<UHealthBar>(GetUserWidgetObject());
	}
	if (HealthBarWidget)
	{
		HealthBarWidget->UpdateHealthPercent(Percent);
	}
}
