/* NTSC-U counterpart of func_L19_003CF930 (src/levels/19_thran_asteroid_belt/L19_003CDD90.c). */
#include "common.h"
#include "vu0.h"
extern u8 D_001A4C60[];
extern u8 D_001A4C60[];
extern s32 func_0037E1D8(s32);
extern f32 func_003887C8(void *, void *);
extern void func_L19_003CD780(u8 *obj);
extern s32 func_003894E8(void *, f32);
extern s32 func_0037E1D8(s32);


/* localdecomp:start func_L19_003CD780 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF930;
typedef struct { u8 pad[0x10]; V4_3CF930 pos; u8 pad2[0x90]; } E_3CF930;
typedef struct { u8 pad[4]; s32 x4; s32 x8; u8 pad2[0x34]; E_3CF930 e[4]; u8 pad3[0x300 - 0x40 - 4 * 0xB0]; u8 x300[4]; } D_3CF930;
extern u8 D_001A4C60[];
extern f32 func_003887C8(void *, void *);
extern s32 func_003894E8(void *, f32);
extern void func_L01_0040A478(void *, void *);
extern s32 func_0037E1D8(s32);
extern void func_L19_003CD630(void *, s32, s32, s32, s32, f32, f32);

void func_L19_003CD780(u8 *obj) {
    D_3CF930 *d = *(D_3CF930 **)(obj + 0x68);
    V4_3CF930 p;
    V4_3CF930 q;
    V4_3CF930 r;
    f32 dist;
    s32 i;
    s32 n;
    s32 lvl;
    V4_3CF930 *pp;

    p = *(V4_3CF930 *)(obj + 0x10);
    p.w = 0.05f;
    dist = func_003887C8(obj + 0x10, D_001A4C60);
    for (i = 0; i < d->x8; i++) {
        pp = (V4_3CF930 *)((u8 *)d + 0x50 + i * 0xB0);
        q = *pp;
        q.w = 1.0f;
        if (func_003894E8(&q, 64.0f) >= 0 || func_003894E8(&p, 64.0f) >= 0)
            func_L01_0040A478((u8 *)pp - 0x10, d->x300);
        n = 0xF;
        lvl = 1;
        if (dist >= 10.0f) {
            n = 0xA;
            lvl = 2;
        } else if (dist >= 20.0f) {
            n = 5;
            lvl = 3;
        } else if (dist >= 30.0f) {
            n = 1;
            lvl = 4;
        } else if (dist > 35.0f) {
            lvl = 0;
        }
        if (lvl == 1 || (lvl > 0 && func_0037E1D8(lvl) == 0)) {
            r = d->e[i].pos;
            func_L19_003CD630(&r, (n), d->x4, (n), -1, 0.5f, 1.0f);
        }
    }
}
/* localdecomp:end func_L19_003CD780 */
