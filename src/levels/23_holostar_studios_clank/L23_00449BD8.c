#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    s32 x4;
    u8 x8;
    u8 x9;
    s16 xA;
    s32 xC;
    V4 pos;
    V4 x20;
    void *x30;
} Fx_449BD8;
typedef struct { u8 pad0[0x10]; V4 pos; } Tgt_449BD8;

/* localdecomp:start func_L23_00449BD8 */
#include "vu0.h"
extern u8 *func_L01_004618E0(s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 D_L23_001D7EDC;

/* Spawns a type 0x1F particle that starts a quarter of the way from the target's position to
   `pos`, keeps `pos` and the target, and takes `color` as its color. */
void func_L23_00449BD8(s32 color, V4 *pos, Tgt_449BD8 *target) {
    Fx_449BD8 *particle;
    V4 start;
    V4 offsets[2], temp;

    start = *pos;
    particle = (Fx_449BD8 *)func_L01_004618E0(0x1F);
    if (particle != 0) {
        vec_sub_ba(&temp, &start, &target->pos);
        offsets[0] = offsets[1] = temp;
        func_0038CE20(offsets, offsets, 0.25f);
        vec_add_ba(&temp, &target->pos, offsets);
        particle->pos = offsets[1] = temp;
        particle->x20 = start;
        particle->x30 = target;
        particle->xC = color & 0xFFFFFF;
        particle->x4 = color;
        particle->x9 = 0x74;
        particle->x3 = 0x44;
        particle->x1 = 2;
        particle->xA = (D_L23_001D7EDC * 5 + 2) / 6;
    }
}
/* localdecomp:end func_L23_00449BD8 */
