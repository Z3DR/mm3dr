.arm

.section .patch_OverrideCutsceneNextEntrance
.global patch_OverrideCutsceneNextEntrance
patch_OverrideCutsceneNextEntrance:
    bl hook_OverrideCutsceneNextEntrance

.section .patch_AdjustMoonEntryRequirements
.global patch_AdjustMoonEntryRequirements
patch_AdjustMoonEntryRequirements:
    b hook_AdjustMoonEntryRequirements

.section .patch_ExitListNextEntrance
.global patch_ExitListNextEntrance
patch_ExitListNextEntrance:
    bl hook_ExitListNextEntrance

.section .patch_ExitListIndirectEntrance
.global patch_ExitListIndirectEntrance
patch_ExitListIndirectEntrance:
    bl hook_ExitListNextEntrance

.section .patch_GreatBayTempleExitNextEntrance
.global patch_GreatBayTempleExitNextEntrance
patch_GreatBayTempleExitNextEntrance:
    bl hook_GreatBayTempleExitNextEntrance

.section .patch_BlueWarpDestination
.global patch_BlueWarpDestination
patch_BlueWarpDestination:
    bl hook_BlueWarpDestination

.section .patch_GiantsChamberExit
.global patch_GiantsChamberExit
patch_GiantsChamberExit:
    bl hook_GiantsChamberExit
