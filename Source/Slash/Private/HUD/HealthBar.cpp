#include "HUD/HealthBar.h"

#include "Components/ProgressBar.h"

void UHealthBar::UpdateHealthPercent(float Percent)
{
	if (HealthBar)
	{
		HealthBar->SetPercent(Percent);
	}
}
