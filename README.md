# FreeAnimHelpers
Unreal Engine 5 plugin with some animation helpers.

Currenty, it contains three useful animation helpers.

## Usage

Copy *FreeAnimHelpers* folder to [your project]/Plugins or Engine/Plugins and enable it in Project Settings -> Plugins window.

### SnapFootToGround (Animation Modifier)

Modifier to snap character feet to ground. I use it for turn-in-place animation like [this](https://www.youtube.com/watch?v=TX2gcdWHLpY).

1. Open Skeletal Mesh used in animation you need to modify.

2. For both legs, add tip sockets:
- attached to foot bone;
- located at ball and at the ground, orientation doesn't matter.

![Tip socket placement](readme_tip.jpg)

3. Open animation sequence asset in Animation Editor, then Animation Data Modifiers window (via Windows menu) and add **SnapFootToGround** modifier.

4. Set *Snap Foot Orientation* checkbox, if you want to make feet horizontal.

5. Fill names of feet bones and tip sockets, then right click and select *Apply Modifier*.

6. Save animation sequence.

### Prepare TurnInPlace Asset (Animation Modifier)

For my personal specific puropses. You don't need it.

### Reset Bones Translation (Animation Modifier)

For all bones with "Translation Retargeting Option" = "Skeleton" in the skeleton hierarchy, this modifier changes local translation in animation sequence to skeleton-default. In other words, after thes modifier you can reset "Translation Retargeting Option" for all bones back to "Animation". Useful if you want to export to FBX animation sequence retargeted from another skeleton.

Usage: add modifier to animation sequence, select desired skeletal mesh (to get local translations of bones) and apply it.

### Animate IK Bones (Animation Modifier)

Copy component-space transforms of skeleton bones (usually wrists and feet) to MetaHuman/Mannequin IK bones (ik_foot_r etc).

### Reset Scale of Root Bone (Animation Modifier)

Small function to reset scale of root bone in skeletal mesh and preserve size of the model. See [this video](https://youtu.be/o04BHS8e_M4).

### Distance Curve Modifier Ex (Animation Modifier)

Despite the name, currently useful only to add root motion to animation. Root movement should be saved in curves "RootMotion_X",  "RootMotion_Y" and, optionally, "RootMotion_Z".

Required settings in the modifier:
- Root Motion to Curves: unchecked/false
- Root Motion to Root Bone: checked/true
- Root Motion from Curves: checked/true

See [video](https://youtu.be/h1-_l7RE4U4).

### Fingers Curl (Animation Modifier)

Add some local rotation to fingers.

### Torso Offset (Animation Modifier)

Leg IK modifier. Add some vertical offset of pelvis bone, but preserve feet locations.

### Copy Bones Local Space

Copy rotation and/or translation of bones chain from one animation sequence to another. The simpliest case: copy hand pose.

See [video](https://www.youtube.com/watch?v=bMiUPFiT0bU).

### Copy Bones Local Space

### Set Root Bone Transform

Modify position/rotation/scale of the root bone and either preserve body itself in component space or move it with the root. Only for animations with non-animated root bone.

See [video](https://www.youtube.com/watch?v=g7qLotlGsfs).

### Filter Bone Tracks

Remove bone animation tracks without useful keyframes. Important for optimization of animation, expecially for heavy skeletons like metahuman.

3## Reset Bones Scale

Set scale of all bones in animation sequence to 1.

## Build

```
rem UE_VERSION: set this to your Unreal Engine version, e.g. 5.9, and it is substituted into the engine path below.
set UE_VERSION=5.9

rem BUILD_ROOT: path to the engine's BatchFiles folder; change it if the engine is installed in a non-standard location.
set BUILD_ROOT=C:/Program Files/Epic Games/UE_%UE_VERSION%/Engine/Build/BatchFiles

rem PLUGIN_ROOT: set this to the path of your plugin folder (defaults to the current directory via %%cd%%).
set PLUGIN_ROOT=%cd%

cd "%BUILD_ROOT%"
RunUAT.bat BuildPlugin -Plugin="%PLUGIN_ROOT%/FreeAnimHelpers/FreeAnimHelpers.uplugin" -Package="%PLUGIN_ROOT%/Build/FreeAnimHelpers" -Rocket
```

## To Do

- remove root motion;
- insert T-pose/reference pose in the first frame of animation sequence;
- animate twist bones;
