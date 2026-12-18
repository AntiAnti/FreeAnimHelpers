#include "SetRootBoneTransform.h"

#include "Animation/AnimData/IAnimationDataController.h"
#include "Animation/AnimData/IAnimationDataModel.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimTypes.h"
#include "Animation/Skeleton.h"
#include "ReferenceSkeleton.h"
#include "Runtime/Launch/Resources/Version.h"

void USetRootBoneTransform::OnApply_Implementation(UAnimSequence* AnimationSequence)
{
	if (!bModifyTranslation && !bModifyOrientation && !bModifyScale)
	{
		return;
	}

	const USkeleton* Skeleton = AnimationSequence ? AnimationSequence->GetSkeleton() : nullptr;
	const IAnimationDataModel* Model = AnimationSequence ? AnimationSequence->GetDataModel() : nullptr;
	if (!Skeleton || !Model)
	{
		return;
	}

	const FReferenceSkeleton& RefSkeleton = Skeleton->GetReferenceSkeleton();
	constexpr int32 RootIndex = 0;
	const int32 NumKeys = Model->GetNumberOfKeys();
	if (!RefSkeleton.IsValidIndex(RootIndex) || NumKeys <= 0)
	{
		return;
	}

	const float MaxKeyValue = TNumericLimits<float>::Max();
	if ((bModifyTranslation && (Translation.ContainsNaN() || Translation.GetAbsMax() > MaxKeyValue))
		|| (bModifyOrientation && Rotation.ContainsNaN())
		|| (bModifyScale && (Scale.ContainsNaN() || Scale.GetAbsMax() > MaxKeyValue)))
	{
		UE_LOG(LogAnimation, Warning, TEXT("Set Root Bone Transform requires finite values representable by animation keys."));
		return;
	}

	const FQuat NewOrientation = bModifyOrientation ? Rotation.Quaternion() : FQuat::Identity;
	TArray<int32> BoneIndices = { RootIndex };
	const bool bCompensateChildRotation = bPreserveRotations && (bModifyOrientation || bModifyScale);
	if (bPreserveTranslations || bCompensateChildRotation)
	{
		// Virtual bones are derived by the skeleton and have no authored tracks.
		for (int32 BoneIndex = 1; BoneIndex < RefSkeleton.GetRawBoneNum(); ++BoneIndex)
		{
			if (RefSkeleton.GetParentIndex(BoneIndex) == RootIndex)
			{
				BoneIndices.Add(BoneIndex);
			}
		}
	}

	TArray<FName> BoneNames;
	TArray<bool> ExistingTracks;
	TArray<FRawAnimSequenceTrack> Tracks;
	Tracks.SetNum(BoneIndices.Num());
	for (const int32 BoneIndex : BoneIndices)
	{
		const FName BoneName = RefSkeleton.GetBoneName(BoneIndex);
		BoneNames.Add(BoneName);
		ExistingTracks.Add(Model->IsValidBoneTrackName(BoneName));
	}

	const TArray<FTransform>& RefPose = RefSkeleton.GetRefBonePose();
	for (int32 KeyIndex = 0; KeyIndex < NumKeys; ++KeyIndex)
	{
		const FFrameNumber Frame(KeyIndex);
		const FTransform RootPose = ExistingTracks[0] ? Model->GetBoneTrackTransform(BoneNames[0], Frame) : RefPose[RootIndex];
		const FVector3f NewRootTranslation(bModifyTranslation ? Translation : RootPose.GetTranslation());
		const FQuat4f NewRootRotation(bModifyOrientation ? NewOrientation : RootPose.GetRotation());
		const FVector3f NewRootScale(bModifyScale ? Scale : RootPose.GetScale3D());
		Tracks[0].PosKeys.Add(NewRootTranslation);
		Tracks[0].RotKeys.Add(NewRootRotation);
		Tracks[0].ScaleKeys.Add(NewRootScale);

		if (Tracks.Num() == 1)
		{
			continue;
		}

		// Move the old root-relative offset into the new root's axes before dividing by its scale.
		const FTransform NewRootPose(FQuat(NewRootRotation).GetNormalized(), FVector(NewRootTranslation), FVector(NewRootScale));
		const bool bUpdateChildRotation = bCompensateChildRotation
			&& ((bModifyOrientation && !RootPose.GetRotation().Equals(NewOrientation, UE_DOUBLE_SMALL_NUMBER))
				|| (bModifyScale && RootPose.GetScale3D() != NewRootPose.GetScale3D()));
		const FQuat InverseRootRotation = NewRootPose.GetRotation().Inverse();
		const FQuat RelativeRotation = bModifyOrientation ? InverseRootRotation * RootPose.GetRotation() : FQuat::Identity;
		const FVector RelativeOrigin = InverseRootRotation.RotateVector(RootPose.GetTranslation() - FVector(NewRootTranslation));

		for (int32 TrackIndex = 1; TrackIndex < Tracks.Num(); ++TrackIndex)
		{
			const FTransform ChildPose = ExistingTracks[TrackIndex]
				? Model->GetBoneTrackTransform(BoneNames[TrackIndex], Frame)
				: RefPose[BoneIndices[TrackIndex]];
			FVector ChildTranslation = ChildPose.GetTranslation();
			if (bPreserveTranslations)
			{
				const FVector ScaledOffset = RelativeRotation.RotateVector(ChildTranslation * RootPose.GetScale3D()) + RelativeOrigin;
				for (int32 Axis = 0; Axis < 3; ++Axis)
				{
					if (NewRootScale[Axis] != 0.0f)
					{
						ChildTranslation[Axis] = ScaledOffset[Axis] / NewRootScale[Axis];
					}
					else if (!FMath::IsNearlyZero(ScaledOffset[Axis], UE_DOUBLE_KINDA_SMALL_NUMBER))
					{
						UE_LOG(LogAnimation, Warning, TEXT("Set Root Bone Transform cannot preserve the position of %s at frame %d with the requested zero scale."),
							*BoneNames[TrackIndex].ToString(), KeyIndex);
						return;
					}
				}

				if (ChildTranslation.ContainsNaN() || ChildTranslation.GetAbsMax() > MaxKeyValue)
				{
					UE_LOG(LogAnimation, Warning, TEXT("Set Root Bone Transform cannot store the compensated translation of %s at frame %d."),
						*BoneNames[TrackIndex].ToString(), KeyIndex);
					return;
				}
			}

			FQuat ChildRotation = ChildPose.GetRotation();
			if (bUpdateChildRotation)
			{
				FTransform ChildComponentPose = ChildPose * RootPose;
				// Relative transforms use scale signs when converting mirrored rotations.
				ChildComponentPose.SetScale3D(ChildPose.GetScale3D() * NewRootPose.GetScale3D());
				ChildRotation = ChildComponentPose.GetRelativeTransform(NewRootPose).GetRotation();
			}

			FRawAnimSequenceTrack& Track = Tracks[TrackIndex];
			Track.PosKeys.Add(FVector3f(ChildTranslation));
			Track.RotKeys.Add(FQuat4f(ChildRotation));
			Track.ScaleKeys.Add(FVector3f(ChildPose.GetScale3D()));
		}
	}

	IAnimationDataController& Controller = AnimationSequence->GetController();
	const IAnimationDataController::FScopedBracket Bracket(Controller, NSLOCTEXT("FreeAnimHelpers", "SetRootBoneTransform", "Set Root Bone Transform"));

	TArray<FName> AddedTracks;
	for (int32 TrackIndex = 0; TrackIndex < Tracks.Num(); ++TrackIndex)
	{
		if (ExistingTracks[TrackIndex])
		{
			continue;
		}

		const FName BoneName = BoneNames[TrackIndex];
#if ENGINE_MINOR_VERSION < 2
		const bool bAdded = Controller.AddBoneTrack(BoneName) != INDEX_NONE;
#else
		const bool bAdded = Controller.AddBoneCurve(BoneName);
#endif
		if (!bAdded)
		{
			for (const FName AddedTrack : AddedTracks)
			{
				Controller.RemoveBoneTrack(AddedTrack);
			}
			return;
		}
		AddedTracks.Add(BoneName);
	}

	for (int32 TrackIndex = 0; TrackIndex < Tracks.Num(); ++TrackIndex)
	{
		const FRawAnimSequenceTrack& Track = Tracks[TrackIndex];
		if (!Controller.SetBoneTrackKeys(BoneNames[TrackIndex], Track.PosKeys, Track.RotKeys, Track.ScaleKeys))
		{
			UE_LOG(LogAnimation, Error, TEXT("Set Root Bone Transform could not write the track for %s."), *BoneNames[TrackIndex].ToString());
			return;
		}
	}
}
