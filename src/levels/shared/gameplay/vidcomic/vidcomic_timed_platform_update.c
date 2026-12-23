#include "common.h"

/* localdecomp:start func_L30_00345380 */
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 D_L30_001DF2C0;
__asm__(".extern D_L30_001DCF18, 4");
extern s32 D_L30_001DCF18;
__asm__(".extern D_L30_001DCF1C, 4");
extern s32 D_L30_001DCF1C;
__asm__(".extern D_L30_001DCF20, 4");
extern s32 D_L30_001DCF20;
__asm__(".extern D_L30_001DCF24, 4");
extern s32 D_L30_001DCF24;
__asm__(".extern D_L30_001DCF28, 4");
extern s32 D_L30_001DCF28;
extern u8 D_001A30B0[];
extern s32 func_L01_00451CD8(s32, s32, s32, s32);
extern s32 func_L05_00328FF8(u8 *);
extern void func_003A52A0(s32, s32, u8 *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_0038D0B0(f32);
extern void func_L30_00343798(u8 *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003A4F28(s32);

/* Update of a platform on a fixed clock: it travels out over the move time, holds, travels back
   and holds again, offset by its own phase (pvars+0x188). Plays movement sounds by class, and
   class 0x19B7 also blends between two pulsing tints. */
void func_L30_00345380(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 cycle_time = (D_L30_001DF2C0 + *(s32 *)(pvars + 0x188)) % ((*(s32 *)(pvars + 0x17C) + *(s32 *)(pvars + 0x18C)) * 2);
    s32 color_a = func_L01_00451CD8(D_L30_001DF2C0, D_L30_001DCF28, D_L30_001DCF18, D_L30_001DCF1C);
    s32 color_b = func_L01_00451CD8(D_L30_001DF2C0, D_L30_001DCF28, D_L30_001DCF20, D_L30_001DCF24);

    if (pvars[0x1B8] == 0 && func_L05_00328FF8(moby)) {
        if (*(s16 *)(moby + 0xAA) == 0x1745) {
            func_003A52A0(0, 0, moby);
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            func_003A52A0(4, 0, moby);
        }
    }

    if (cycle_time < *(s32 *)(pvars + 0x17C)) {
        *(f32 *)(pvars + 0x160) = func_L03_0034B148(*(s32 *)(pvars + 0x17C) - cycle_time, *(s32 *)(pvars + 0x17C), 0.0f);
        func_L30_00343798(moby, func_0038D0B0(*(f32 *)(pvars + 0x160) * 3.1415927f + -1.5707964f) * 0.5f + 0.5f);
        if (*(s16 *)(moby + 0xAA) == 0x1AEF) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B7) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(1, 4, moby);
            }
            *(s32 *)(moby + 0x78) = func_0038DBD8(color_a, color_b, *(f32 *)(pvars + 0x160));
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x1745) {
            if (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) >= 0.99f) {
                if (pvars[0x1B1] == 0 || *(s32 *)(pvars + 0x19C) != 0) {
                    s32 slot = *(s32 *)(pvars + 0x1A0);
                    u8 *sound_slot;
                    if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                        *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(4, 4, moby);
                    }
                }
            }
        }
        return;
    }
    cycle_time -= *(s32 *)(pvars + 0x17C);
    if (cycle_time < *(s32 *)(pvars + 0x18C)) {
        *(f32 *)(pvars + 0x160) = func_L03_0034B148(*(s32 *)(pvars + 0x18C) - cycle_time, *(s32 *)(pvars + 0x18C), 0.0f);
        func_L30_00343798(moby, 1.0f);
        if (*(s16 *)(moby + 0xAA) == 0x19B7 || *(s16 *)(moby + 0xAA) == 0x19B9 ||
            *(s16 *)(moby + 0xAA) == 0x1745 || *(s16 *)(moby + 0xAA) == 0x1AEF) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot != -1 && (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) == moby) && sound_slot[0xD0] != 0) {
                func_003A4F28(slot);
            }
            *(s32 *)(pvars + 0x1A0) = -1;
            *(s32 *)(moby + 0x78) = color_b;
        }
        return;
    }
    cycle_time -= *(s32 *)(pvars + 0x18C);
    if (cycle_time < *(s32 *)(pvars + 0x17C)) {
        *(f32 *)(pvars + 0x160) = func_L03_0034B148(*(s32 *)(pvars + 0x17C) - cycle_time, *(s32 *)(pvars + 0x17C), 0.0f);
        func_L30_00343798(moby, func_0038D0B0(1.5707964f - *(f32 *)(pvars + 0x160) * 3.1415927f) * 0.5f + 0.5f);
        if (*(s16 *)(moby + 0xAA) == 0x1AEF) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B7) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(0, 4, moby);
            }
            *(s32 *)(moby + 0x78) = func_0038DBD8(color_b, color_a, *(f32 *)(pvars + 0x160));
        }
        if (*(s16 *)(moby + 0xAA) == 0x19B9) {
            s32 slot = *(s32 *)(pvars + 0x1A0);
            u8 *sound_slot;
            if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(0, 4, moby);
            }
        }
        if (*(s16 *)(moby + 0xAA) == 0x1745) {
            if (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) >= 0.99f) {
                s32 slot = *(s32 *)(pvars + 0x1A0);
                u8 *sound_slot;
                if (slot == -1 || (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                    *(s32 *)(pvars + 0x1A0) = ((s32 (*)(s32, s32, u8 *))func_003A52A0)(4, 4, moby);
                }
            }
        }
        return;
    }
    cycle_time -= *(s32 *)(pvars + 0x17C);
    *(f32 *)(pvars + 0x160) = func_L03_0034B148(*(s32 *)(pvars + 0x18C) - cycle_time, *(s32 *)(pvars + 0x18C), 0.0f);
    func_L30_00343798(moby, 0.0f);
    if (*(s16 *)(moby + 0xAA) == 0x19B7 || *(s16 *)(moby + 0xAA) == 0x19B9 ||
        *(s16 *)(moby + 0xAA) == 0x1745 || *(s16 *)(moby + 0xAA) == 0x1AEF) {
        s32 slot = *(s32 *)(pvars + 0x1A0);
        u8 *sound_slot;
        if (slot != -1 && (sound_slot = D_001A30B0 + (slot << 7), *(u8 **)(sound_slot + 0xDC) == moby) && sound_slot[0xD0] != 0) {
            func_003A4F28(slot);
        }
        *(s32 *)(pvars + 0x1A0) = -1;
        *(s32 *)(moby + 0x78) = color_a;
    }
}
/* localdecomp:end func_L30_00345380 */
