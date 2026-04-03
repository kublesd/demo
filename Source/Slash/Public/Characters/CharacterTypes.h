#pragma once

UENUM(BlueprintType)
enum class ECharacterState : UINT8
{
	ECS_UnEquipped UMETA(DisplayName="UnEquipped"),
	ECS_EquippedOneHandedWeapon UMETA(DisplayName="Equipped One-Handed Weapon"),
	ECS_EquippedTwoHandedWeapon UMETA(DisplayName="Equipped Two-Handed Weapon")
};

UENUM(BlueprintType)
enum class EActionState : UINT8
{
	EAS_Unoccuppied UMETA(DisplayName="Unoccuppied"),
	EAS_HitReaction UMETA(DisplayName="HitReaction"),
	EAS_Attacking UMETA(DisplayName="Attacking"),
	EAS_EquippingWeapon UMETA(DisplayName="EquippingWeapon"),
	EAS_Dodge UMETA(DisplayName="Dodge")
};

UENUM(BlueprintType)
enum class EEnemyState : UINT8
{
	EES_NoState UMETA(DisplayName="NoState"),
	EES_Dead UMETA(DisplayName="Dead"),
	EES_Patrolling UMETA(DisplayName="Patrolling"),
	EES_Chasing UMETA(DisplayName="Chasing"),
	EES_Attacking UMETA(DisplayName="Attacking"),
	EES_Engaged UMETA(DisplayName="Engaged")
};
