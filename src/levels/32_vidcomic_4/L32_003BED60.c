#include "common.h"

typedef struct S_003BED60 {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} S_003BED60;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    S_003BED60 *f68;
} S_003BED60_arg;

/* declared by functions of L32_003BE008.c, which this file was cut from */
void func_L32_003BED60(void *);
void func_L01_004450F0(void *, s32, s32);

/* localdecomp:start func_L32_003BED60 */
extern u8 D_001A30B0[];
extern f32 D_L32_001DF1E0;
extern f32 D_L32_001DF1E4;
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004AAC98(s32, s32, s32, s32);

/* The warm-up state of the flame jet: spins the base sprites, keeps a sound looping and switches
   to burning when the timer runs out. */
void func_L32_003BED60(void *moby_ptr) {
    S_003BED60_arg *moby = moby_ptr;
    S_003BED60 *pvars;
    u8 *sound_slot;
    f32 angle_a;
    f32 angle_b;

    pvars = moby->f68;
    angle_a = func_0038DAB8(pvars->f0C, D_L32_001DF1E0);
    pvars->f0C = angle_a;
    angle_b = func_0038DAB8(pvars->f10, D_L32_001DF1E4);
    pvars->f10 = angle_b;
    if (pvars->f3C != -1) {
        sound_slot = D_001A30B0 + pvars->f3C * 0x80;
        if (*(void **)(sound_slot + 0xDC) == moby) {
            if (sound_slot[0xD0] != 0) {
                goto skip;
            }
        }
    }
    pvars->f3C = func_L01_004AAC98(10, 4, (s32)moby, 0x19D1);
skip:
    if (func_0038CAD0(pvars->f04) != 0) {
        func_L01_004450F0(moby, 2, -1);
    }
}
/* localdecomp:end func_L32_003BED60 */
