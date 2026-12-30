.arm

.section .patch_CheckMasksOnMoon
.global patch_CheckMasksOnMoon
patch_CheckMasksOnMoon:
    bl hook_CheckMasksOnMoon

.section .patch_EnJsVictoryCheck
.global patch_EnJsVictoryCheck
patch_EnJsVictoryCheck:
    bl hook_EnJsVictoryCheck

.section .patch_EnJsSoftlockOnCustomText
.global patch_EnJsSoftlockOnCustomText
patch_EnJsSoftlockOnCustomText:
    bl hook_EnJsSoftlockOnCustomText

.section .patch_RemoveMoonChild
.global patch_RemoveMoonChild
patch_RemoveMoonChild:
    bl hook_RemoveMoonChild

.section .patch_KeepTrialChildMasks
.global patch_KeepTrialChildMasks
patch_KeepTrialChildMasks:
    bl hook_KeepTrialChildMasks

.section .patch_CountGivenMasks
.global patch_CountGivenMasks
patch_CountGivenMasks:
    b hook_CountGivenMasks

.section .patch_GiveMaskToMoonChild
.global patch_GiveMaskToMoonChild
patch_GiveMaskToMoonChild:
    bl hook_GiveMaskToMoonChild

.section .patch_GiveMaskToTrialChild
.global patch_GiveMaskToTrialChild
patch_GiveMaskToTrialChild:
    bl hook_GiveMaskToTrialChild

.section .patch_CountGiveableMasks
.global patch_CountGiveableMasks
patch_CountGiveableMasks:
    bl hook_CountGiveableMasks
