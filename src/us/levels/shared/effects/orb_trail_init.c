#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003DA6A8 (src/levels/shared/L40_003DA6A8.c) */
extern void func_00389158(void *, void *, void *, f32);
extern void func_00388830(void *, void *, f32);

/* localdecomp:start func_L40_003DA4A0 */
#include "vu0.h"

extern void func_003886E8(void *, void *, f32);
extern void func_003BFD10(void *, void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern s32 rand_int_mp_us(s32, s32);

typedef struct { f32 x, y, z; } OrbTrailVec3;
typedef struct {
    u8 pad0[0x1C];
    s16 t0;
    s16 t1;
} OrbTrailParticleLife;

/* Starts a four-piece effect on a moby aimed at moby a1: sets state 3 and a 300-frame timer, and
 * positions each piece in a ring around the line between them with a random 20 to 80 timer. */
void orb_trail_init(s32 arg0, u8 *a1) {
    u8 *a0 = (u8 *)arg0;
    vu0_v4 side;
    vu0_v4 off;
    vu0_v4 dir;
    vu0_v4 base;
    vu0_v4 up;
    vu0_v4 half;
    vu0_v4 pos;
    u8 *vars;
    u8 **pp;
    u8 *p;
    OrbTrailParticleLife *q;
    OrbTrailVec3 *src;
    OrbTrailVec3 *d;
    OrbTrailVec3 *e;
    s32 i;
    s32 r;

    vars = *(u8 **)(a0 + 0x68);
    *(u8 **)(vars + 0x4C) = a1;
    a0[0x20] = 3;
    *(s16 *)(vars + 0x40) = 300;
    func_003886E8(&base, a1 + 0x250, -0.75f);
    vec_add_ba(&base, a1 + 0xA0, &base);
    func_003886E8(&side, a1 + 0x250, -5.0f);
    vec_sub_ab(&dir, &base, a0 + 0x10);
    func_003BFD10(a0 + 0x10, &dir, &dir, 0.5f);
    func_00388758(&up, &dir, &side);
    func_00388758(&side, &up, &dir);
    func_00389158(&side, &side, &dir, -1.5707964f);
    func_00388830(&side, &side, 5.0f);
    func_003886E8(&half, &dir, 0.5f);
    a0[0x30] = 0xFF;
    pp = (u8 **)(vars + 0x30);
    for (i = 0; i < 4; i++, pp++) {
        p = *pp;
        if (p != 0) {
            q = (OrbTrailParticleLife *)(p + 0x20);
            func_00389158(&off, &side, &dir, i * 0.44854963f);
            vec_add_ab(&pos, &half, &off);
            d = (OrbTrailVec3 *)(p + 0x24);
            d->x = pos.x;
            d->y = pos.y;
            d->z = pos.z;
            e = (OrbTrailVec3 *)(p + 0x30);
            src = (OrbTrailVec3 *)(*pp + 0x10);
            e->x = src->x;
            e->y = src->y;
            e->z = src->z;
            r = rand_int_mp_us(20, 80);
            q->t0 = r;
            q->t1 = r;
        }
    }
}
/* localdecomp:end func_L40_003DA4A0 */
