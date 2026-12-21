.arm

@ No hook, completely override call.
.section .patch_LinkEditAndRetrieveCMB
.global patch_LinkEditAndRetrieveCMB
patch_LinkEditAndRetrieveCMB:
    bl Link_EditAndRetrieveCMB

.section .patch_ApplyDamageMultiplier
.global patch_ApplyDamageMultiplier
patch_ApplyDamageMultiplier:
    bl hook_ApplyDamageMultiplier

.section .patch_PlayerCountBonks
.global patch_PlayerCountBonks
patch_PlayerCountBonks:
    bl hook_PlayerCountBonks

.section .patch_AfterPlayerFaceTexAnims
.global patch_AfterPlayerFaceTexAnims
patch_AfterPlayerFaceTexAnims:
    bl hook_AfterPlayerFaceTexAnims

.section .patch_LinkIncreaseHitCounter
.global patch_LinkIncreaseHitCounter
patch_LinkIncreaseHitCounter:
    bl hook_LinkIncreaseHitCounter

.section .patch_CameraSpeedAdjustmentOne
.global patch_CameraSpeedAdjustmentOne
patch_CameraSpeedAdjustmentOne:
    bl hook_AdjustCameraSpeed

.section .patch_CameraSpeedAdjustmentTwo
.global patch_CameraSpeedAdjustmentTwo
patch_CameraSpeedAdjustmentTwo:
    bl hook_AdjustCameraSpeed