#include "common.h"

/* localdecomp:start func_L31_003AB8D0 */
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_00456250(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_L05_00441508(f32, f32, f32);
extern u8 D_001A30B0[];

/* Update of a triggered swinging part: when triggered it eases its angle at +0xF4 from rest to
   the open angle, holds it there while the trigger stays, then swings back, playing a sound
   while it moves. */
void func_L31_003AB8D0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 sound_slot;
    u8 *sound;
    f32 rest_angle;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)vars = *(f32 *)vars * 3.1415927f / 180.0f;
        /* The duration is converted from 60 Hz to 50 Hz frames; the open angle from degrees to
           radians. */
        *(s32 *)(vars + 4) = (*(s32 *)(vars + 4) * 5 + 2) / 6;
        rest_angle = *(f32 *)(moby + 0xF4);
        *(f32 *)(vars + 0xC) = rest_angle;
        *(f32 *)vars = func_0038DAB8(*(f32 *)vars, rest_angle);
        *(s32 *)(vars + 0x10) = -1;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby)) {
            sound_slot = *(s32 *)(vars + 0x10);
            if (sound_slot != -1) {
                sound = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            *(s32 *)(vars + 0x10) = -1;
            *(f32 *)(moby + 0xF4) = *(f32 *)(vars + 0xC);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        if (func_L01_00456250(moby)) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(vars + 8) = *(s32 *)(vars + 4);
            if (*(s32 *)(vars + 0x14) == 0) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        if (*(s32 *)(vars + 0x10) == -1 || (sound = D_001A30B0 + (*(s32 *)(vars + 0x10) << 7), *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x10) = func_003A52A0(0, 4, moby);
        }
        *(f32 *)(moby + 0xF4) = func_L05_00441508(*(f32 *)(vars + 0xC), *(f32 *)vars, func_L03_0034B148(*(s32 *)(vars + 8), *(s32 *)(vars + 4), 0.0f));
        if (func_0038CAD0(vars + 8)) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            sound_slot = *(s32 *)(vars + 0x10);
            if (sound_slot != -1) {
                sound = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            *(s32 *)(vars + 0x10) = -1;
            *(f32 *)(moby + 0xF4) = *(f32 *)vars;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        if (func_L01_00456250(moby) == 0) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(vars + 8) = *(s32 *)(vars + 4);
            if (*(s32 *)(vars + 0x14) == 0) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        if (*(s32 *)(vars + 0x10) == -1 || (sound = D_001A30B0 + (*(s32 *)(vars + 0x10) << 7), *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x10) = func_003A52A0(0, 4, moby);
        }
        *(f32 *)(moby + 0xF4) = func_0038DB48(*(f32 *)vars * (1.0f - func_L03_0034B148(*(s32 *)(vars + 8), *(s32 *)(vars + 4), 0.0f)));
        if (func_0038CAD0(vars + 8)) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L31_003AB8D0 */
