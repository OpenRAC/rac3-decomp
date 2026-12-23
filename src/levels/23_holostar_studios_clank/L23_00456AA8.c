#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef int u128_t __attribute__((mode(TI)));

extern u8 *func_L01_004618E0(s32);
extern f32 func_00382538(void);
extern s32 func_00382468(s32);
extern s32 D_L23_001D7F50;
extern f32 D_L23_001D7F5C;
__asm__(".extern D_L23_001D7F50, 4");
__asm__(".extern D_L23_001D7F5C, 4");
extern u8 *D_L23_0021EF44 __attribute__((section(".data")));

/* localdecomp:start func_L23_00456AA8 */
/* Spawns a type 0x7B particle at `position` with velocity `velocity` and size `size`, whose life
   is split into three phases of `phase1_frames`, `phase2_frames` and `phase3_frames` frames.
   Returns the particle or 0. */
void *func_L23_00456AA8(V4 *position, V4 *velocity, f32 size, s32 phase1_frames, s32 phase2_frames, s32 phase3_frames) {
    u8 *particle = func_L01_004618E0(0x7B);
    u8 *data;
    if (particle) {
        data = particle + 0x20;
        *(u128_t *)(particle + 0x20) = *(u128_t *)velocity;
        *(f32 *)(data + 0x18) = size * 210000.0f;
        data[0x15] = phase1_frames;
        data[0x16] = phase2_frames;
        data[0x17] = phase3_frames;
        data[0x14] = 0;
        *(s16 *)(data + 0x12) = *(s16 *)(data + 0x10) = data[0x15];
        *(u128_t *)(particle + 0x10) = *(u128_t *)position;
        *(s32 *)(particle + 4) = D_L23_001D7F50;
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x48;
        particle[8] = (s32)(func_00382538() * 256.0f);
        particle[2] = D_L23_0021EF44[func_00382468(2)];
        *(s16 *)(particle + 0xA) = phase1_frames + phase2_frames + phase3_frames + 4;
        *(f32 *)(particle + 0xC) = D_L23_001D7F5C;
    }
    return particle;
}
/* localdecomp:end func_L23_00456AA8 */
