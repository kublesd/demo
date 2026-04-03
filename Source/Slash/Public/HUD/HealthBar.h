#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBar.generated.h"

class UProgressBar;

UCLASS()
class SLASH_API UHealthBar : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateHealthPercent(float Percent);

private:
	UPROPERTY(meta=(BindWidget))
	UProgressBar* HealthBar;
};
