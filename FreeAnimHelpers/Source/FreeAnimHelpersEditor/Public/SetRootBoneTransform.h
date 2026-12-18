#pragma once

#include "CoreMinimal.h"
#include "AnimationModifier.h"
#include "SetRootBoneTransform.generated.h"

/** Sets selected components of the skeleton's root transform on every animation key. */
UCLASS()
class FREEANIMHELPERSEDITOR_API USetRootBoneTransform : public UAnimationModifier
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Setup")
	bool bModifyTranslation = false;

	UPROPERTY(EditAnywhere, Category = "Setup", meta = (EditCondition = "bModifyTranslation"))
	FVector Translation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, Category = "Setup")
	bool bModifyOrientation = false;

	UPROPERTY(EditAnywhere, Category = "Setup", meta = (EditCondition = "bModifyOrientation"))
	FRotator Rotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, Category = "Setup")
	bool bModifyScale = true;

	UPROPERTY(EditAnywhere, Category = "Setup", meta = (EditCondition = "bModifyScale"))
	FVector Scale = FVector::OneVector;

	/** Keeps the component-space positions of the root's direct children. */
	UPROPERTY(EditAnywhere, Category = "Setup")
	bool bPreserveTranslations = true;

	/** Keeps the component-space rotations of the root's direct children. */
	UPROPERTY(EditAnywhere, Category = "Setup")
	bool bPreserveRotations = false;

	virtual void OnApply_Implementation(UAnimSequence* AnimationSequence) override;
};
