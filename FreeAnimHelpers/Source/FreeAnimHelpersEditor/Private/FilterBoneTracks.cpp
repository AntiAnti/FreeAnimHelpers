// (c) Yuri N. K. 2026. All rights reserved.
// ykasczc@gmail.com

#include "FilterBoneTracks.h"
#include "Animation/AnimData/AnimDataModel.h"
#include "Runtime/Launch/Resources/Version.h"
#include "Animation/AnimData/IAnimationDataController.h"
#include "FreeAnimHelpersLibrary.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimTypes.h"
#include "ReferenceSkeleton.h"
#include "Engine/SkeletalMesh.h"
#include "Kismet/KismetMathLibrary.h"

UFilterBoneTracks::UFilterBoneTracks()
{
	if (AnimatedBones.IsEmpty())
	{
		AnimatedBones.Add("root");
		AnimatedBones.Add("pelvis");
		AnimatedBones.Add("spine_01");
		AnimatedBones.Add("spine_02");
		AnimatedBones.Add("spine_03");
		AnimatedBones.Add("spine_04");
		AnimatedBones.Add("spine_05");
		AnimatedBones.Add("clavicle_l");
		AnimatedBones.Add("upperarm_l");
		AnimatedBones.Add("lowerarm_l");
		AnimatedBones.Add("hand_l");
		AnimatedBones.Add("index_metacarpal_l");
		AnimatedBones.Add("index_01_l");
		AnimatedBones.Add("index_02_l");
		AnimatedBones.Add("index_03_l");
		AnimatedBones.Add("middle_metacarpal_l");
		AnimatedBones.Add("middle_01_l");
		AnimatedBones.Add("middle_02_l");
		AnimatedBones.Add("middle_03_l");
		AnimatedBones.Add("pinky_metacarpal_l");
		AnimatedBones.Add("pinky_01_l");
		AnimatedBones.Add("pinky_02_l");
		AnimatedBones.Add("pinky_03_l");
		AnimatedBones.Add("ring_metacarpal_l");
		AnimatedBones.Add("ring_01_l");
		AnimatedBones.Add("ring_02_l");
		AnimatedBones.Add("ring_03_l");
		AnimatedBones.Add("thumb_01_l");
		AnimatedBones.Add("thumb_02_l");
		AnimatedBones.Add("thumb_03_l");
		AnimatedBones.Add("weapon_joint_l");
		AnimatedBones.Add("clavicle_r");
		AnimatedBones.Add("upperarm_r");
		AnimatedBones.Add("lowerarm_r");
		AnimatedBones.Add("hand_r");
		AnimatedBones.Add("index_metacarpal_r");
		AnimatedBones.Add("index_01_r");
		AnimatedBones.Add("index_02_r");
		AnimatedBones.Add("index_03_r");
		AnimatedBones.Add("middle_metacarpal_r");
		AnimatedBones.Add("middle_01_r");
		AnimatedBones.Add("middle_02_r");
		AnimatedBones.Add("middle_03_r");
		AnimatedBones.Add("pinky_metacarpal_r");
		AnimatedBones.Add("pinky_01_r");
		AnimatedBones.Add("pinky_02_r");
		AnimatedBones.Add("pinky_03_r");
		AnimatedBones.Add("ring_metacarpal_r");
		AnimatedBones.Add("ring_01_r");
		AnimatedBones.Add("ring_02_r");
		AnimatedBones.Add("ring_03_r");
		AnimatedBones.Add("thumb_01_r");
		AnimatedBones.Add("thumb_02_r");
		AnimatedBones.Add("thumb_03_r");
		AnimatedBones.Add("weapon_joint_r");
		AnimatedBones.Add("neck_01");
		AnimatedBones.Add("neck_02");
		AnimatedBones.Add("head");
		AnimatedBones.Add("thigh_l");
		AnimatedBones.Add("calf_l");
		AnimatedBones.Add("foot_l");
		AnimatedBones.Add("ball_l");
		AnimatedBones.Add("thigh_r");
		AnimatedBones.Add("calf_r");
		AnimatedBones.Add("foot_r");
		AnimatedBones.Add("ball_r");
	}
}

void UFilterBoneTracks::OnApply_Implementation(UAnimSequence* AnimationSequence)
{
	USkeleton* Skeleton = AnimationSequence->GetSkeleton();
	const FReferenceSkeleton& RefSkeleton = Skeleton->GetReferenceSkeleton();
	const int32 KeysNum = AnimationSequence->GetDataModel()->GetNumberOfKeys();

	TArray<FName> BoneNames, BoneNamesToDelete;

	int BonesNum = RefSkeleton.GetRefBonePose().Num();
	AnimationSequence->GetDataModel()->GetBoneTrackNames(BoneNames);

	UE_LOG(LogTemp, Log, TEXT("%s: has %d bone tracks"), *AnimationSequence->GetName(), BoneNames.Num());

	if (bCheckAndPreserveBonesWithAnimation)
	{
		for (const auto& TrackName : BoneNames)
		{
			if (AnimatedBones.Contains(TrackName)) continue;

			if (bCheckAndPreserveBonesWithAnimation)
			{
				const FTransform t0 = AnimationSequence->GetDataModel()->GetBoneTrackTransform(TrackName, FFrameNumber(0));
				int32 KeyIndex = 1;
				for (; KeyIndex < KeysNum; KeyIndex++)
				{
					FTransform t = AnimationSequence->GetDataModel()->GetBoneTrackTransform(TrackName, FFrameNumber(KeyIndex));
					if (!t0.Equals(t))
					{
						break;
					}
				}
				if (KeyIndex != KeysNum)
				{
					continue;
				}
			}

			BoneNamesToDelete.Add(TrackName);
		}
	}

	IAnimationDataController& Controller = AnimationSequence->GetController();
	Controller.OpenBracket(FText::FromString("FilterBoneTracks"), true);
	for (const auto& TrackName : BoneNamesToDelete)
	{
		Controller.RemoveBoneTrack(TrackName, false);
		UE_LOG(LogTemp, Log, TEXT("%s: bone track %s was deleted"), *AnimationSequence->GetName(), *TrackName.ToString());
	}
	Controller.CloseBracket();

	UE_LOG(LogTemp, Log, TEXT("%s: has %d bone tracks after optimization"), *AnimationSequence->GetName(), AnimationSequence->GetDataModel()->GetNumBoneTracks());

}

FRotator UFilterBoneTracks::AddLocalRotation(const FRotator& AdditionRot, const FRotator& BaseRot)
{
	return UKismetMathLibrary::ComposeRotators(BaseRot.GetInverse(), AdditionRot.GetInverse()).GetInverse();
}