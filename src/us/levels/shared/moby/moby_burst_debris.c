#include "common.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L41_00491978 (src/levels/shared/L41_00491978.c) */
/* localdecomp:start func_L41_0048F968 */
/* signature: void * params as L41_0041B308.c declares them; the 10th is u8 (retail lbu), see .decl */
/* log: first draft 166 diff (sd saves, gp/lui of D_001D7BC4_sda); .extern hint for the sda slot + --as ps2as;
   --flags=-fno-opt-stack gives sq $s saves but $ra stays sd in the lowest slot (sq_ra class);
   bit test written ((maskB >> i) ^ 1) & 1 for retail xori/andi/bnez (!(...&1), ~maskB, != 1 all fail).
   Best: 20 diff with --as ps2as --flags=-fno-opt-stack, all 20 in the save/restore layout only
   (same at level_42, level_45, level_51). */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00491978;
typedef struct {
    u8 pad0[0x10];
    V_00491978 x10;
    u8 pad20[0x5C];
    s16 x7C;
    u8 pad7E[0x1A];
    s32 x98;
    u8 pad9C[0xE];
    s16 xAA;
    u8 padAC[0x14];
    V_00491978 xC0;
    u8 padD0[0x20];
    V_00491978 xF0;
} BurstDebrisMoby;
typedef struct { u8 pad[0x64]; s32 x64; } BurstDrop;

__asm__(".extern D_001D7BC4_sda, 4");
extern s32 D_001D7BC4_sda;
extern s32 frame_counter_l41_us;
extern s32 moby_burst_debris_frame_count_us;
extern void moby_class_bangles(void *, s32 *, s32 *);
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void func_003888C8(void *, void *, void *);
extern BurstDrop *func_L01_003F5830(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
void moby_burst_debris(void *mv, void *bv, void *cv, void *dv, s32 maskA, s32 id, s32 skip, s32 flags,
                       s32 maskB, u8 e, s32 f) {
    BurstDebrisMoby *m = mv;
    f32 *b = bv;
    f32 *c = cv;
    f32 *d = dv;
    s32 i;
    s32 n;
    s32 cnt;
    f32 r1;
    f32 r2;
    V_00491978 v;
    BurstDrop *s;

    if (D_001D7BC4_sda != frame_counter_l41_us) {
        D_001D7BC4_sda = frame_counter_l41_us;
        moby_burst_debris_frame_count_us = 0;
    }
    moby_burst_debris_frame_count_us++;
    if (m == 0) {
        return;
    }
    m->x7C = 0;
    m->x98 = 0;
    moby_class_bangles(m, &n, &cnt);
    if (id != -1) {
        moby_play_sound_mp(id, 0, m);
    }
    for (i = 0; i < cnt; i++) {
        if (skip == i) {
            continue;
        }
        if (((maskB >> i) ^ 1) & 1) {
            continue;
        }
        r1 = rand_range_mp_us(d[0], d[1]);
        r2 = rand_range_mp_us(c[0], c[1]);
        if (flags & 2) {
            v.x = rand_range_signed_mp_us(b[0], b[4]) * 0.0166666675f;
        } else {
            v.x = rand_range_mp_us(b[0], b[4]) * 0.0166666675f;
        }
        if (flags & 4) {
            v.y = rand_range_signed_mp_us(b[1], b[5]) * 0.0166666675f;
        } else {
            v.y = rand_range_mp_us(b[1], b[5]) * 0.0166666675f;
        }
        v.z = rand_range_mp_us(b[2], b[6]) * 0.0166666675f;
        if (!(flags & 8)) {
            func_003888C8(&v, &v, &m->xC0);
        }
        if ((maskA >> i) & 1) {
            s = func_L01_003F5830(m, 2, m->xAA, i, &m->x10, &m->xF0, &v, e, r2, r1, 0xB4, 0, 0x80);
        } else {
            s = func_L01_003F5830(m, 1, m->xAA, i, &m->x10, &m->xF0, &v, e, r2, r1, 0xB4, 0, 0x80);
        }
        if (s != 0 && f != 0) {
            s->x64 = f;
        }
    }
}
/* localdecomp:end func_L41_0048F968 */
