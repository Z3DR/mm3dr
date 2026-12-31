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
    bl hook_ExitListTransition

.section .patch_ExitListIndirectEntrance
.global patch_ExitListIndirectEntrance
patch_ExitListIndirectEntrance:
    bl hook_ExitListNextEntrance

.section .patch_DekuPlaygroundExitNextEntrance
.global patch_DekuPlaygroundExitNextEntrance
patch_DekuPlaygroundExitNextEntrance:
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

.section .patch_HoneyAndDarlingExit
.global patch_HoneyAndDarlingExit
patch_HoneyAndDarlingExit:
    bl hook_HoneyAndDarlingExit

.section .patch_PotionShopExit
.global patch_PotionShopExit
patch_PotionShopExit:
    bl hook_PotionShopExit

.section .patch_SmithyExit
.global patch_SmithyExit
patch_SmithyExit:
    bl hook_ActorExitListNextEntrance

.section .patch_ClosingTimeExit
.global patch_ClosingTimeExit
patch_ClosingTimeExit:
    bl hook_ActorExitListNextEntrance

.section .patch_MusicBoxHouseExit
.global patch_MusicBoxHouseExit
patch_MusicBoxHouseExit:
    bl hook_MusicBoxHouseExit

.section .patch_AveilExit
.global patch_AveilExit
patch_AveilExit:
    bl hook_AveilExit

.section .patch_MoonChildExit
.global patch_MoonChildExit
patch_MoonChildExit:
    bl hook_MoonChildExit

.section .patch_TrialChildExit
.global patch_TrialChildExit
patch_TrialChildExit:
    bl hook_TrialChildExit

.section .patch_PirateGuardExit
.global patch_PirateGuardExit
patch_PirateGuardExit:
    bl hook_PirateGuardExit

.section .patch_PirateGuardChaseExit
.global patch_PirateGuardChaseExit
patch_PirateGuardChaseExit:
    bl hook_PirateGuardExit

.section .patch_PirateFighterExit
.global patch_PirateFighterExit
patch_PirateFighterExit:
    bl hook_ExitListNextEntrance

.section .patch_GrottoEntrance
.global patch_GrottoEntrance
patch_GrottoEntrance:
    bl hook_GrottoEntrance

.section .patch_KeepRidingEpona
.global patch_KeepRidingEpona
patch_KeepRidingEpona:
    bl hook_KeepRidingEpona
