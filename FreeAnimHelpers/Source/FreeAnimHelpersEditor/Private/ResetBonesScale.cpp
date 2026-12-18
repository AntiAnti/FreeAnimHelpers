// (c) Yuri N. K. 2022. All rights reserved.
// ykasczc@gmail.com

#include "ResetBonesScale.h"
#include "FreeAnimHelpersLibrary.h"
#include "Runtime/Launch/Resources/Version.h"
#include "Animation/AnimData/AnimDataModel.h"
#include "Animation/AnimData/IAnimationDataController.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimTypes.h"
#include "ReferenceSkeleton.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/SkeletalMeshSocket.h"

UResetBonesScale::UResetBonesScale()
{
}

void UResetBonesScale::OnApply_Implementation(UAnimSequence* AnimationSequence)
{
	USkeletalMesh* PreviewMesh = AnimationSequence->GetPreviewMesh();
	if (!IsValid(PreviewMesh))
	{
		UE_LOG(LogTemp, Warning, TEXT("AnimationSequence has no PreviewMesh assigned"));
		//return;
	}

	USkeleton* Skeleton = AnimationSequence->GetSkeleton();
	const FReferenceSkeleton& RefSkeleton = IsValid(PreviewMesh) ? PreviewMesh->GetRefSkeleton() : Skeleton->GetReferenceSkeleton();
	const TArray<FTransform>& RefPoseSpaceBaseTMs = RefSkeleton.GetRefBonePose();
	const int32 KeysNum = AnimationSequence->GetDataModel()->GetNumberOfKeys();

	TArray<FTransform> Bones;
	TArray<FVector> BoneRefScale;
	TArray<FName> BoneNames;
	TMap<FName, FRawAnimSequenceTrack> OutTracks;
	Bones.Reserve(RefSkeleton.GetNum());
	BoneNames.Reserve(RefSkeleton.GetNum());
	OutTracks.Reserve(RefSkeleton.GetNum());

	for (int32 BoneIndex = 0; BoneIndex < RefSkeleton.GetNum(); BoneIndex++)
	{
		const FName BoneName = RefSkeleton.GetBoneName(BoneIndex);
		BoneNames.Add(BoneName);
		BoneRefScale.Add(IsValid(PreviewMesh) ? RefPoseSpaceBaseTMs[BoneIndex].GetScale3D() : FVector::OneVector);
		Bones.Add(FTransform());

		auto& Track = OutTracks.Add(BoneName, FRawAnimSequenceTrack());
		Track.PosKeys.SetNum(KeysNum);
		Track.RotKeys.SetNum(KeysNum);
		Track.ScaleKeys.SetNum(KeysNum);
	}

	for (int32 FrameIndex = 0; FrameIndex < KeysNum; FrameIndex++)
	{
		float Time;
		UAnimationBlueprintLibrary::GetTimeAtFrame(AnimationSequence, FrameIndex, Time);

		UFreeAnimHelpersLibrary::GetBonePosesForTime(AnimationSequence, BoneNames, Time, false, Bones);

		for (int32 Index = 0; Index < BoneNames.Num(); Index++)
		{
			const FName BoneName = BoneNames[Index];
			OutTracks[BoneName].PosKeys[FrameIndex] = (FVector3f)Bones[Index].GetTranslation();
			OutTracks[BoneName].RotKeys[FrameIndex] = (FQuat4f)Bones[Index].GetRotation();
			OutTracks[BoneName].ScaleKeys[FrameIndex] = (FVector3f)BoneRefScale[Index];
		}
	}

	// Save new keys in DataModel
	IAnimationDataController& Controller = AnimationSequence->GetController();
	for (const auto& BoneName : BoneNames)
	{
		Controller.RemoveBoneTrack(BoneName);
#if ENGINE_MINOR_VERSION < 2
		Controller.AddBoneTrack(BoneName);
#else
		Controller.AddBoneCurve(BoneName);
#endif
		Controller.SetBoneTrackKeys(BoneName, OutTracks[BoneName].PosKeys, OutTracks[BoneName].RotKeys, OutTracks[BoneName].ScaleKeys);
	}
}
