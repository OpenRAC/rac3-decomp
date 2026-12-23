#include "common.h"

/* declared by functions of L34_003515A0.c, which this file was cut from */
void func_L01_004450F0(s32, s32, s32);
extern u8 D_001A30B0[];
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_0038CAD0(void *);
extern void func_003A4F28(s32);

/* localdecomp:start func_L34_00352718 */
typedef struct S_00352718 {
    s32 period;
    f32 on_start;
    f32 on_end;
    s32 frames_on;
    s32 strength_frames;
    s32 reach_frames;
    s32 sound;
    u8 pad1C[4];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} S_00352718;

extern s32 D_001DF340;
extern s32 func_0038CAD0(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L34_00352430(void *, f32, f32);

/* Update of a flame jet on a timed cycle: between the two points of its period it is on (state
   2), ramping up; afterwards it dies down (state 1). Its sound loops while there is flame. */
void func_L34_00352718(u8 *moby) {
    S_00352718 *pvars = *(S_00352718 **)(moby + 0x68);
    f32 phase = (f32)(D_001DF340 % pvars->period) / (f32)pvars->period;
    u8 *sound;
    s32 frames_on;
    f32 strength;
    f32 reach;

    switch (moby[0x20]) {
    case 0:
        pvars->f2C = 0;
        pvars->f20 = 0;
        pvars->f24 = 0;
        pvars->f28 = 0;
        pvars->sound = -1;
        func_L01_004450F0((s32)moby, 1, -1);
        break;
    case 1:
        if (func_0038CAD0(&pvars->strength_frames) == 0 || func_0038CAD0(&pvars->reach_frames) == 0) {
            func_L34_00352430(moby, (f32)pvars->strength_frames * 0.125f, (f32)pvars->reach_frames / 18.0f);
            if (pvars->sound != -1) {
                sound = D_001A30B0 + (pvars->sound << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    goto check1;
                }
            }
            pvars->sound = func_003A52A0(0, 4, moby);
        } else {
            if (pvars->sound != -1) {
                sound = D_001A30B0 + (pvars->sound << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(pvars->sound);
                }
            }
            pvars->sound = -1;
        }
    check1:
        if (phase < pvars->on_end && pvars->on_start < phase) {
            pvars->frames_on = 0;
            pvars->strength_frames = 0;
            func_L01_004450F0((s32)moby, 2, -1);
        }
        break;
    case 2:
        frames_on = ++pvars->frames_on;
        strength = 1.0f;
        reach = strength;
        if (frames_on < 17) {
            strength = (f32)frames_on / 17.0f;
        }
        if (frames_on < 46) {
            reach = (f32)frames_on / 46.0f;
        }
        func_L34_00352430(moby, strength, reach);
        if (pvars->sound != -1) {
            sound = D_001A30B0 + (pvars->sound << 7);
            if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                goto check2;
            }
        }
        pvars->sound = func_003A52A0(0, 4, moby);
    check2:
        if (pvars->on_end < phase || phase < pvars->on_start) {
            pvars->strength_frames = 8;
            pvars->reach_frames = 18;
            func_L01_004450F0((s32)moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L34_00352718 */
