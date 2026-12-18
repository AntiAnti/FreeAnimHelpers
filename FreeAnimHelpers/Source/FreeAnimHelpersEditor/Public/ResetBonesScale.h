// (c) Yuri N. K. 2022. All rights reserved.
// ykasczc@gmail.com

#pragma once

#include "CoreMinimal.h"
#include "AnimationModifier.h"
#include "ResetBonesScale.generated.h"

/**
 * Set scale of all bones to (1,1,1) in their reference pose
 */
UCLASS()
class FREEANIMHELPERSEDITOR_API UResetBonesScale : public UAnimationModifier
{
	GENERATED_BODY()
	
public:
	UResetBonesScale();

	/* UAnimationModifier overrides */
	virtual void OnApply_Implementation(UAnimSequence* AnimationSequence) override;
	/* UAnimationModifier overrides end */

private:
};
