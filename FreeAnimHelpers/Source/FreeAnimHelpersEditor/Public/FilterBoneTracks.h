// (c) Yuri N. K. 2026. All rights reserved.
// ykasczc@gmail.com

#pragma once

#include "CoreMinimal.h"
#include "AnimationModifier.h"
#include "FilterBoneTracks.generated.h"

/**
 * Remove redundant bone tracks
 */
UCLASS()
class FREEANIMHELPERSEDITOR_API UFilterBoneTracks : public UAnimationModifier
{
	GENERATED_BODY()
	
public:
	UFilterBoneTracks();

	// Default values are for standard metahuman skeleton (also work for mannequin) but don't include twist bones!
	UPROPERTY(EditAnywhere, Category = "Setup")
	TArray<FName> AnimatedBones;

	UPROPERTY(EditAnywhere, Category = "Setup")
	bool bCheckAndPreserveBonesWithAnimation = true;

	/* UAnimationModifier overrides */
	virtual void OnApply_Implementation(UAnimSequence* AnimationSequence) override;
	/* UAnimationModifier overrides end */

private:

	static FRotator AddLocalRotation(const FRotator& AdditionRot, const FRotator& BaseRot);
};
