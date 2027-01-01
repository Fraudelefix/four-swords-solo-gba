#include "region.h"
.syntax unified
.thumb
.macro HOOK name, target
 .section .hook_\name,"ax"
 .thumb
 ldr r3,1f
 bx r3
 .align 2
1: .word \target
.endm
HOOK link, linkUpdate
HOOK unpack, unpackKeys
HOOK clash, clashHook
HOOK icongfx, iconGfx
HOOK iconobj, iconObj
HOOK anim, animHook
HOOK floor, floorHook
HOOK encounter, encounterHook
HOOK after, afterHook
.text
.thumb_func
.global clashHook
clashHook:            @ swords of Links walking together do not bounce off each other
 push {r0-r2,lr}
 bl soloTogether
 cmp r0,#0
 bne 2f
 pop {r0-r2}
 pop {r3}
 mov lr,r3
 push {r7,lr}         @ the instructions the hook overwrote
 sub sp,#12
 mov r7,sp
 str r0,[r7]
 str r1,[r7,#4]
 adds r0,r2,#0
 ldr r3,=F_CLASH+12+1
 bx r3
2: pop {r0-r2}
 pop {r3}
 movs r0,#0
 bx r3

.thumb_func
.global animHook
animHook:             @ in the animation step of each Link: r0 = object, r1 = Link
 strb r2,[r1,r3]      @ the instructions the hook overwrote
 ldr r3,=F_MOTION+1
 bl 3f
 push {r0,r1}
 bl idlePose
 pop {r0,r1}
 movs r3,#0x2a
 ldrb r2,[r0,r3]
 lsrs r2,r2,#1
 ldr r3,=F_ANIM+12+1
3: bx r3
.thumb_func
.global floorHook
floorHook:            @ floor set-up: r9 = kind of a coloured cell, r5 = the cell, r1 = its owner
 push {r1,r2}
 mov r0,r9
 adds r1,r5,#0
 bl recordFloor
 pop {r1,r2}
 ldr r0,=A_LOCAL
 ldrb r0,[r0]
 cmp r1,r0
 beq 4f
 adds r0,r5,#0
 subs r0,#0x40
 ldr r3,=F_FLOOR+12+1
 bx r3
4: ldr r3,=F_FLOORSKIP+1
 bx r3
.thumb_func
.global encounterHook
encounterHook:        @ before the objects move
 push {lr}
 bl beforeObjects
 ldr r0,=0x03000E20
 ldrb r0,[r0,#0x12]
 cmp r0,#0
 bne 5f
 ldr r1,=F_ENCOUNTER+0x24
 ldr r1,[r1]
 ldr r3,=F_ENCOUNTER+12+1
 bx r3
5: ldr r3,=F_ENCOUNTER+0x1a+1
 bx r3
.thumb_func
.global afterHook
afterHook:            @ right after the objects have moved
 push {r4,r5,r6,lr}
 bl afterObjects
 ldr r4,=F_AFTER+0x1c
 ldr r4,[r4]
 movs r5,#0
 ldr r0,=F_AFTER+0x20
 ldr r0,[r0]
 adds r6,r0,#0
 ldrb r0,[r6]
 ldr r3,=F_AFTER+12+1
 bx r3
.pool
