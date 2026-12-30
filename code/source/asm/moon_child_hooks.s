.arm
.text

.global hook_CheckMasksOnMoon
hook_CheckMasksOnMoon:
    push {r5-r12,lr}
    bl En_Js_CurrentMasksInInventory
    cpy r4,r0
    pop {r5-r12, lr}
    mov r0,#0x0
    bx lr

.global hook_EnJsVictoryCheck
hook_EnJsVictoryCheck:
    push {r0, r2-r12, lr}
    bl En_Js_CheckVictoryRequirements
    mov r1,r0
    pop {r0, r2-r12, lr}
    bx lr

.global hook_EnJsSoftlockOnCustomText
hook_EnJsSoftlockOnCustomText:
    push {r0-r12, lr}
    cpy r0,r6
    bl En_Js_IsCustomTerminalText
    cmp r0,#0x1
    pop {r0-r12,lr}
    beq forceDispatch
    cmp r0,#0x5
    bx lr
forceDispatch:
    cmp r0,r0
    bx lr

.global hook_CountGivenMasks
hook_CountGivenMasks:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    bl En_Js_CountGivenMasks
    add sp,sp,#0x4
    pop {r1-r12, lr}
    bx lr

.global hook_RemoveMoonChild
hook_RemoveMoonChild:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    bl En_Js_ShouldRemoveMoonChild
    add sp,sp,#0x4
    pop {r1-r12, lr}
    bx lr

.global hook_KeepTrialChildMasks
hook_KeepTrialChildMasks:
    push {r1-r12, lr}
    sub sp,sp,#0x4
    bl En_Js_ShouldKeepMasks
    add sp,sp,#0x4
    pop {r1-r12, lr}
    bx lr

@ The callers keep the child's number in r4 or r5, and the other one is a pointer.
.global hook_CountGiveableMasks
hook_CountGiveableMasks:
    sub r0,r4,r0
    push {r1-r12, lr}
    ldr r1,[sp,#0x34]
    cmp r5,#0x9
    movlo r1,r5
    sub sp,sp,#0x4
    bl En_Js_CountGiveableMasks
    add sp,sp,#0x4
    pop {r1-r12, lr}
    bx lr

.global hook_GiveMaskToMoonChild
hook_GiveMaskToMoonChild:
    push {r0-r12, lr}
    ldrb r0,[r4,#0x1C]
    and r0,r0,#0xF
    sub r1,r5,#0x3C
    bl En_Js_GiveMask
    cmp r0,#0x0
    pop {r0-r12, lr}
    ldrneb r0,[r4,#0x1C]
    bxne lr
    cmp r0,r0
    b 0x30F3A0

.global hook_GiveMaskToTrialChild
hook_GiveMaskToTrialChild:
    push {r0-r12, lr}
    ldrb r0,[r4,#0x1C]
    and r0,r0,#0xF
    sub r1,r5,#0x3C
    bl En_Js_GiveMask
    cmp r0,#0x0
    pop {r0-r12, lr}
    ldrneb r0,[r4,#0x1C]
    bxne lr
    cmp r0,r0
    b 0x3EB6DC
