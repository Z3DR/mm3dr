.arm
.text

.global hook_OverrideCutsceneNextEntrance
hook_OverrideCutsceneNextEntrance:
    push {r0-r12, lr}
    bl SceneEntranceOverride
    cmp r0,#0x1
    pop {r0-r12, lr}
    bne doNotOverrideCutscene
    bx lr
doNotOverrideCutscene:
    bl 0x22A7F8
    b 0x1B1838

.global hook_AdjustMoonEntryRequirements
hook_AdjustMoonEntryRequirements:
    ldr r2,[r3,#0x0]
    push {r0-r12, lr}
    bl EnFall_CheckMoonRequirements
    cmp r0,#0x1
    pop {r0-r12, lr}
    bne 0x576DFC @Did not meet requirements for moon.
    beq 0x576D6C @Met moon requirements.

.global hook_ExitListNextEntrance
hook_ExitListNextEntrance:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    ldrh r0,[r0,#0x0]
    bl Entrance_OverrideNextIndex
    add sp,sp,#0x4
    pop {r1-r12, lr}
    bx lr

.global hook_ExitListTransition
hook_ExitListTransition:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    ldrh r0,[r0,#0x0]
    bl Entrance_OverrideExitList
    add sp,sp,#0x4
    pop {r1-r12, lr}
    bx lr

.global hook_GreatBayTempleExitNextEntrance
hook_GreatBayTempleExitNextEntrance:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    bl Entrance_OverrideNextIndex
    add sp,sp,#0x4
    pop {r1-r12, lr}
    strh r0,[r3,r1]
    bx lr

.global hook_BlueWarpDestination
hook_BlueWarpDestination:
    push {r0-r12, lr}
    bl Entrance_OverrideBlueWarp
    pop {r0-r12, lr}
    strb r5,[r4,#0x529]
    bx lr

.global hook_GiantsChamberExit
hook_GiantsChamberExit:
    push {r4, lr}
    ldrsh r0,[r0,#0xA] @Scene of the lair the player warped from.
    bl Entrance_OverrideGiantsChamberExit
    pop {r4, pc}

@ The actors below throw the player out of a building by writing the entrance themselves.
.global hook_HoneyAndDarlingExit
hook_HoneyAndDarlingExit:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    bl Entrance_OverrideNextIndex
    add sp,sp,#0x4
    pop {r1-r12, lr}
    strh r0,[r1,r4]
    bx lr

.global hook_PotionShopExit
hook_PotionShopExit:
    push {r0,r2-r12, lr}
    sub sp,sp,#0x4
    mov r0,r1
    bl Entrance_OverrideNextIndex
    mov r1,r0
    add sp,sp,#0x4
    pop {r0,r2-r12, lr}
    strh r1,[r0,#0x2E]
    bx lr

.global hook_MusicBoxHouseExit
hook_MusicBoxHouseExit:
    push {r0,r2-r12, lr}
    sub sp,sp,#0x4
    mov r0,r1
    bl Entrance_OverrideNextIndex
    mov r1,r0
    add sp,sp,#0x4
    pop {r0,r2-r12, lr}
    strh r1,[r5,#0x2E]
    bx lr

.global hook_ActorExitListNextEntrance
hook_ActorExitListNextEntrance:
    push {r0,r2-r12, lr}
    sub sp,sp,#0x4
    ldrh r0,[r1,#0x0]
    bl Entrance_OverrideNextIndex
    mov r1,r0
    add sp,sp,#0x4
    pop {r0,r2-r12, lr}
    bx lr

@ Guards skip the exit when it already is the next entrance, so override it before they compare.
.global hook_PirateGuardExit
hook_PirateGuardExit:
    push {r0-r1,r3-r12, lr}
    sub sp,sp,#0x4
    cpy r0,r2
    bl Entrance_OverrideNextIndex
    cpy r2,r0
    add sp,sp,#0x4
    pop {r0-r1,r3-r12, lr}
    cmp r2,r3
    bx lr

.global hook_AveilExit
hook_AveilExit:
    push {r0-r1,r3-r12, lr}
    sub sp,sp,#0x4
    cpy r0,r2
    bl Entrance_OverrideNextIndex
    cpy r2,r0
    add sp,sp,#0x4
    pop {r0-r1,r3-r12, lr}
    cmp r2,r4
    bx lr

.global hook_MoonChildExit
hook_MoonChildExit:
    push {r0,r2-r12, lr}
    sub sp,sp,#0x4
    ldrh r0,[r3,r1]
    bl Entrance_OverrideNextIndex
    mov r1,r0
    add sp,sp,#0x4
    pop {r0,r2-r12, lr}
    bx lr

.global hook_TrialChildExit
hook_TrialChildExit:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    ldrh r0,[r1,r0]
    bl Entrance_OverrideNextIndex
    add sp,sp,#0x4
    pop {r1-r12, lr}
    bx lr

.global hook_GrottoEntrance
hook_GrottoEntrance:
    push {r0-r12, lr}
    mov r0,r4
    mov r1,r5
    bl Entrance_OverrideGrotto
    pop {r0-r12, lr}
    str r0,[r4,#0x250]
    bx lr

.global hook_KeepRidingEpona
hook_KeepRidingEpona:
    push {r0,r2-r12, lr}
    sub sp,sp,#0x4
    mov r0,r1
    bl Entrance_KeepRidingEpona
    mov r1,r0
    add sp,sp,#0x4
    pop {r0,r2-r12, lr}
    cmp r1,#0x0
    bx lr
