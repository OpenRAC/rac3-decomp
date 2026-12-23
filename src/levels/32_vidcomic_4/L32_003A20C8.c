#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A20C8 */
s32 func_L01_004561B8(void *);
extern s32 func_L30_0034D8D8(void *, f32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L32_003A2468(void *, s32);
extern u8 *D_L32_001DFE1C;

/* Ring boss death: on entry it triggers the orbiters that are on screen and removes the others,
   restores the camera weights, clears the two linked mobys' trigger flags and removes the boss. */
void func_L32_003A20C8(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 i;
    s32 *links;
    u8 **orbiter;

    if (func_L01_004561B8(moby) != 0) {
        for (i = 0; i < 6; i++) {
            orbiter = &((u8 **)(pvars + 0x200))[i];
            if (*orbiter != 0 && func_L30_0034D8D8(*orbiter + 0x10, 1.5f) != 0) {
                func_L01_00456230(*orbiter, 1);
                func_L01_0043B9E8(*orbiter, pvars[0x44], pvars[0x45], pvars[0x46]);
                (*orbiter)[0xA8] = 0xFF;
            } else {
                func_003C2880(*orbiter);
            }
            *orbiter = 0;
        }
        func_L32_003A2468(moby, 0);
        links = (s32 *)(pvars + 0xE0);
        for (i = 0; i < 2; i++) {
            if (*links != -1) {
                func_L01_00456230(D_L32_001DFE1C + (*links << 8), 0);
            }
            links++;
        }
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L32_003A20C8 */

/* localdecomp:start func_L32_003A21E0 */
extern s32 D_L32_001DE6F8;
extern f32 D_L32_001DE614;
extern u8 *D_L32_001DFF00;
__asm__(".extern D_L32_001DE6F8, 4");
__asm__(".extern D_L32_001DE614, 4");
__asm__(".extern D_L32_001DFF00, 16");
s32 func_L01_004561B8(void *);
f32 func_003C4088(f32, f32, f32);
void func_L32_003A1BF0(void *, void *, f32, f32);
void func_L32_003A1670(void *, s32);

/* Ring boss moby state 1: brakes from full speed to zero over D_L32_001DE6F8 frames while
   heading for its movement point, and changes to moby state 2 once the ring is at rest (pvars
   +0x229). */
void func_L32_003A21E0(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 progress;
    f32 speed;
    s32 frames;
    u8 ring_at_rest;

    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x78) = 0;
    }
    frames = *(s32 *)(pvars + 0x78);
    progress = (f32) (frames + 1) / (f32) D_L32_001DE6F8;
    *(s32 *)(pvars + 0x78) = frames + 1;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
    speed = func_003C4088(D_L32_001DE614, 0.0f, progress);
    if (*(s16 *)(pvars + 0x22A) != -1) {
        func_L32_003A1BF0(moby, D_L32_001DFF00 + ((*(s32 *)(pvars + (*(s16 *)(pvars + 0x22A) << 2) + 0x90)) << 7) + 0x30, speed, 1.0f - progress);
    } else {
        func_L32_003A1BF0(moby, (u8 *)moby + 0x10, speed, 1.0f);
    }
    ring_at_rest = *(u8 *)(pvars + 0x229);
    if (ring_at_rest != 0) {
        func_L32_003A1670(moby, 2);
    }
}
/* localdecomp:end func_L32_003A21E0 */

/* localdecomp:start func_L32_003A22E0 */
extern f32 D_L32_001DE6A4;
__asm__(".extern D_L32_001DFF00, 16");
f32 func_0038CF00(void *, void *);
void func_L32_003A1D30(void *);

/* Returns the position of the cuboid that is the ring boss's current movement point. */
static __inline__ u8 *target_pos_003A22E0(u8 *pvars) {
    u8 *points = pvars + 0x90;

    return D_L32_001DFF00 + (*(s32 *)(points + (*(s16 *)(pvars + 0x22A) << 2)) << 7) + 0x30;
}

/* Ring boss moby state 2: flies to its movement point. On arrival (or with none) it picks the
   next one and requests an attack; when the ring leaves rest it goes back to moby state 1. */
void func_L32_003A22E0(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    if (*(s16 *)(pvars + 0x22A) == -1 ||
        func_0038CF00((u8 *)moby + 0x10, target_pos_003A22E0(pvars)) < D_L32_001DE6A4) {
        func_L32_003A1D30(moby);
        *(u8 *)(pvars + 0x228) = 1;
    }
    func_L32_003A1BF0(moby, target_pos_003A22E0(pvars), D_L32_001DE614, 1.0f);
    if (*(u8 *)(pvars + 0x229) == 0) {
        func_L32_003A1670(moby, 1);
    }
}
/* localdecomp:end func_L32_003A22E0 */

/* localdecomp:start func_L32_003A23C8 */
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern void func_L32_003A1670(void *, s32);
extern void func_L32_003A2468(void *, s32);
extern u8 D_1A4C60[];
extern u8 *D_L32_001DFE1C;

/* Ring boss waiting state: once the hero enters the cuboid at pvars +0xEC it sets the camera
   weights, triggers the two linked mobys and starts flying. */
void func_L32_003A23C8(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 i;
    s32 none;
    s32 *links;
    u8 *base;

    if (func_00382380(D_1A4C60, *(s32 *)(pvars + 0xEC), 0)) {
        func_L32_003A2468(moby, 1);
        links = (s32 *)(pvars + 0xE0);
        none = -1;
        for (i = 1; i >= 0; i--) {
            base = D_L32_001DFE1C;
            if (*links != none) {
                func_L01_00456230(base + (*links << 8), 1);
            }
            links++;
        }
        func_L32_003A1670(moby, 2);
    }
}
/* localdecomp:end func_L32_003A23C8 */

/* localdecomp:start func_L32_003A2468 */
extern s32 D_L32_001DEC54;
__asm__(".extern D_L32_001DEC54, 16");

/* Returns entry n of a table of 0x20-byte records as a float pointer. */
static __inline__ f32 *elem_003A2468(u8 **table, s32 index) {
    return (f32 *)(*table + (index << 5));
}

/* Switches the float weights in the pvars of the moby at pvars +0x218 (probably the camera's):
   with a nonzero flag the entry whose index is at +0xE8 is 1 and the entries named by the four
   indices at +0x80 are 0, and with zero the reverse. */
void func_L32_003A2468(void *moby, s32 fight) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    u8 *camera;
    u8 *camera_pvars;
    u8 *base;
    s32 i;
    f32 *weight;

    if (pvars == 0) {
        return;
    }
    camera = *(u8 **)(pvars + 0x218);
    if (camera == 0) {
        return;
    }
    camera_pvars = *(u8 **)(camera + 0x68);
    if (camera_pvars == 0) {
        return;
    }
    base = camera_pvars + 0x4C;
    for (i = 0; i < 4; i++) {
        if (((s32 *)(pvars + 0x80))[i] != -1) {
            weight = elem_003A2468(&base, ((s32 *)(pvars + 0x80))[i]);
            if (fight != 0) {
                *weight = 0.0f;
            } else {
                *weight = 1.0f;
            }
        }
    }
    weight = elem_003A2468(&base, *(s32 *)(pvars + 0xE8));
    if (fight != 0) {
        *weight = 1.0f;
    } else {
        *weight = 0.0f;
    }
    D_L32_001DEC54 = fight ^ 1;
}
/* localdecomp:end func_L32_003A2468 */
