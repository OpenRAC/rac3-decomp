#include "common.h"

/* declared by functions of L24_0035AB58.c, which this file was cut from */
s32 func_L24_0035ACB0(void *, s32, s32);
void func_L24_0035ABD0_0035ABD0(void *arg0, s32 arg1) __asm__("func_L24_0035ABD0");

/* localdecomp:start func_L24_0035ACB0 */
#include "vu0.h"
extern u8 D_001A30B0[];
extern f32 D_L24_001DD5D8, D_L24_001DD5DC, D_L24_001DD5E0, D_L24_001DD5E4, D_L24_001DD5E8;
extern f32 D_L24_001DD5F0[] __attribute__((section(".sdata")));
extern f32 D_L24_001DD5F4, D_L24_001DD5F8, D_L24_001DD5FC, D_L24_001DD600, D_L24_001DD604;
extern f32 D_L24_001DD610, D_L24_001DD614, D_L24_001DD618, D_L24_001DD61C, D_L24_001DD620, D_L24_001DD624;
extern f32 D_L24_001DD628, D_L24_001DD62C;
__asm__(".extern D_L24_001DD5D8, 4");
__asm__(".extern D_L24_001DD5DC, 4");
__asm__(".extern D_L24_001DD5E0, 4");
__asm__(".extern D_L24_001DD5E4, 4");
__asm__(".extern D_L24_001DD5E8, 4");
__asm__(".extern D_L24_001DD5F0, 4");
__asm__(".extern D_L24_001DD5F4, 4");
__asm__(".extern D_L24_001DD5F8, 4");
__asm__(".extern D_L24_001DD5FC, 4");
__asm__(".extern D_L24_001DD600, 4");
__asm__(".extern D_L24_001DD604, 4");
__asm__(".extern D_L24_001DD610, 4");
__asm__(".extern D_L24_001DD614, 4");
__asm__(".extern D_L24_001DD618, 4");
__asm__(".extern D_L24_001DD61C, 4");
__asm__(".extern D_L24_001DD620, 4");
__asm__(".extern D_L24_001DD624, 4");
__asm__(".extern D_L24_001DD628, 4");
__asm__(".extern D_L24_001DD62C, 4");
extern void func_L24_003A53E8(void *, f32, f32, f32, f32, f32, f32);
extern void func_003C4C18(void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L24_0035A550(void *, f32);
extern void func_003C3A10(void *, s32, s32, s32);

typedef struct {
    u8 pad0[0x150];
    vu0_v4 v150;
    vu0_v4 target_point;
    vu0_v4 v170;
    u8 pad180[0x198 - 0x180];
    u8 b198;
    u8 pad199[0x1BC - 0x199];
    f32 f1BC;
    u8 spring[0x228 - 0x1C0];
    s32 sound_slot;
} S_0035ACB0;

/* Puts the moby in a behavior state (its state byte) and, unless the sub-state is -1 or it is
   already in sub-state 5, sets the sub-state too. Each state picks its animation and the
   movement limits of the mover in its pvars; some also start or stop a looping sound or pick a
   new facing target. */
s32 func_L24_0035ACB0(void *moby_ptr, s32 state, s32 sub_state) {
    u8 *moby = moby_ptr;
    S_0035ACB0 *pvars = *(S_0035ACB0 **)(moby + 0x68);
    s32 anim = -1;
    s32 mode = 0;
    s32 slot;
    u8 *sound_slot;

    switch (state) {
    case 1:
        func_L24_003A53E8(pvars->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 1;
        break;
    case 2:
    case 5:
        func_L24_003A53E8(pvars->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        anim = 2;
        break;
    case 3:
        anim = 10;
        func_L24_003A53E8(pvars->spring, D_L24_001DD5DC * 0.020000001f, D_L24_001DD5D8 * 0.00040000002f, D_L24_001DD5D8 * 0.00040000002f,
                      D_L24_001DD5E8 * 0.017453292f * 0.020000001f, D_L24_001DD5E0 * 0.017453292f * 0.00040000002f, D_L24_001DD5E4 * 0.017453292f * 0.00040000002f);
        pvars->target_point = pvars->v150;
        func_003C4C18(&pvars->target_point, D_L24_001DD5F0[0]);
        pvars->target_point.z = pvars->v150.z;
        break;
    case 4:
        anim = 11;
        func_L24_003A53E8(pvars->spring, D_L24_001DD5F8 * 0.020000001f, D_L24_001DD5F4 * 0.00040000002f, D_L24_001DD5F4 * 0.00040000002f,
                      D_L24_001DD604 * 0.017453292f * 0.020000001f, D_L24_001DD5FC * 0.017453292f * 0.00040000002f, D_L24_001DD600 * 0.017453292f * 0.00040000002f);
        pvars->target_point = pvars->v150;
        func_003C4C18(&pvars->target_point, D_L24_001DD5F0[0]);
        pvars->target_point.z = pvars->v150.z;
        break;
    case 6:
    case 7:
        func_L24_003A53E8(pvars->spring, D_L24_001DD610 * 0.020000001f, D_L24_001DD614 * 0.00040000002f, D_L24_001DD618 * 0.00040000002f,
                      D_L24_001DD61C * 0.017453292f * 0.020000001f, D_L24_001DD620 * 0.017453292f * 0.00040000002f, D_L24_001DD624 * 0.017453292f * 0.00040000002f);
        anim = 3;
        break;
    case 8:
        func_L24_003A53E8(pvars->spring, 0.0f, 0.0f, 0.0f,
                      D_L24_001DD61C * 0.017453292f * 0.020000001f, D_L24_001DD620 * 0.017453292f * 0.00040000002f, D_L24_001DD624 * 0.017453292f * 0.00040000002f);
        anim = 9;
        break;
    case 9:
        if (pvars->sound_slot == -1 || (sound_slot = D_001A30B0 + (pvars->sound_slot << 7), *(void **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
            pvars->sound_slot = func_003A52A0(1, 4, moby);
        }
        qzero(&pvars->v170);
        anim = 5;
        func_L24_0035A550(moby, -pvars->f1BC);
        func_L24_003A53E8(pvars->spring, D_L24_001DD628 * 0.020000001f, D_L24_001DD62C * 0.00040000002f, D_L24_001DD62C * 0.00040000002f, 0.0f, 0.0f, 0.0f);
        break;
    case 10:
        anim = 5;
        func_L24_003A53E8(pvars->spring, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        break;
    case 11:
        slot = pvars->sound_slot;
        if (slot != -1) {
            sound_slot = D_001A30B0 + (slot << 7);
            if (*(void **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                func_003A4F28(slot);
            }
        }
        anim = 6;
        mode = 2;
        pvars->sound_slot = -1;
        func_L24_003A53E8(pvars->spring, 0.0f, 0.0f, 0.0f,
                      D_L24_001DD61C * 0.017453292f * 0.020000001f, D_L24_001DD620 * 0.017453292f * 0.00040000002f, D_L24_001DD624 * 0.017453292f * 0.00040000002f);
        break;
    }
    if (anim != -1 && moby[0x43] != anim) {
        func_003C3A10(moby, anim, mode, 2);
    }
    moby[0x20] = state;
    if (sub_state != -1 && moby[0x95] != 5) {
        moby[0x95] = sub_state;
        moby[0xBE] &= ~2;
        pvars->b198 = sub_state;
    }
}
/* localdecomp:end func_L24_0035ACB0 */
