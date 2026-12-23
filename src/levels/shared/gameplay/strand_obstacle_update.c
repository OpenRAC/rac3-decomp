#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_00335470 */
#include "vu0.h"
extern u8 D_1A30B0[];
extern void func_L19_00355F40(s32, void *, s32);
extern void func_L19_003361E0(void *);
extern void func_L19_00336100(void *);
extern void func_L19_00335F58(void);
extern void func_L19_00336330(void *);
extern void func_L19_003357A0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00404A10_003355E8(void *, void *);
extern s32 func_L01_00456250(void *);
extern void *func_L04_00325460(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, f32, f32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_00335470;

/* Update of an obstacle made of four waving strands that blocks a route node. It cycles through
   three timed phases, keeps a looping sound going, and when triggered bursts, reopens the node
   and removes itself. */
void func_L19_00335470(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 flags;
    s32 sound_slot;
    u8 *sound;
    u8 *pos;

    switch (moby[0x20]) {
    case 0:
        pos = moby + 0x10;
        *(Vec_00335470 *)pvars = *(Vec_00335470 *)pos;
        if (*(s32 *)(pvars + 0x10) != -1 && *(s32 *)(pvars + 0x14) != 0) {
            func_L19_00355F40(*(s32 *)(pvars + 0x10), pos, 0);
        }
        func_L19_003361E0(moby);
        flags = *(s32 *)(pvars + 0x3C);
        if (flags & 1) {
            if (flags & 0x10) {
                func_L19_00336100(moby);
            }
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            *(Vec_00335470 *)(moby + 0x10) = *(Vec_00335470 *)pvars;
        }
        if (func_0038CAD0(pvars + 0x24) != 0) {
            *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x18);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_0038CAD0(pvars + 0x24) != 0) {
            *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x1C);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_0038CAD0(pvars + 0x24) != 0) {
            *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x20);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    /* Flag 0x20 stops the animation and drawing; 0x40 skips the noise update. */
    flags = *(s32 *)(pvars + 0x3C);
    if ((flags & 0x20) == 0) {
        if ((flags & 0x40) == 0) {
            func_L19_00335F58();
        }
        func_L19_00336330(moby);
        func_L01_00404A10_003355E8(func_L19_003357A0, moby);
    }
    if (func_L01_00456250(moby) != 0) {
        Vec_00335470 burst_pos = { 0.0f, 0.0f, 1.0f, 0.0f };
        vec_add_ba(&burst_pos, &burst_pos, moby + 0x10);
        func_L04_00325460(&burst_pos, 0, 0, 0, 0, 20, 45, 1, 1, 0, 0, 0, 1.0f, 20.0f);
        if (*(s32 *)(pvars + 0x10) != -1 && *(s32 *)(pvars + 0x14) != 0) {
            func_L19_00355F40(*(s32 *)(pvars + 0x10), moby + 0x10, 1);
        }
        sound_slot = *(s32 *)(pvars + 0xD8);
        if (sound_slot != -1) {
            sound = D_1A30B0 + (sound_slot << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        *(s32 *)(pvars + 0xD8) = -1;
        func_003A52A0(1, 0, moby);
        func_003C2880(moby);
    } else {
        if (*(s32 *)(pvars + 0xD8) != -1) {
            sound = D_1A30B0 + (*(s32 *)(pvars + 0xD8) << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                return;
            }
        }
        *(s32 *)(pvars + 0xD8) = func_003A52A0(0, 4, moby);
    }
}
/* localdecomp:end func_L19_00335470 */

/* localdecomp:start func_L19_00335748 */
__asm__(".extern D_L19_001DCD24, 4");
extern f32 D_L19_001DCD24;
extern void func_0038CE20(void *, void *, f32);

/* Writes the point at a fixed distance (D_L19_001DCD24) along the moby's forward row from its
   position. */
void func_L19_00335748(u8 *moby, u8 *out) {
    func_0038CE20(out, moby + 0xC0, D_L19_001DCD24);
    vec_add_ba(out, out, moby + 0x10);
}
/* localdecomp:end func_L19_00335748 */
