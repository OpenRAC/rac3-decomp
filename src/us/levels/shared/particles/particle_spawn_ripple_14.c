#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0046E380 (src/levels/shared/L01_0046A938.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_U_L01_0046ACD0 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    u8 pad10[4];
    f32 f14;
    u8 pad18[4];
    s32 i1C;
} GravityDragData;

typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
    GravityDragData q;
} GravityDragParticle;

extern f32 func_003887A0(void *);
extern s32 func_003883C8(s16 *);
extern s32 decrement_packed_countdown(u8 *, s32);
extern void func_003C7CE0(void *);

void func_U_L01_0046ACD0(GravityDragParticle *p) {
    GravityDragData *q = &p->q;
    f32 len;
    f32 scale;
    f32 t;
    p->b8 += ((u8 *)q)[0x12];
    vec_add_ab(&p->pos, &p->pos, q);
    q->f8 = q->f8 - 0.003f;
    len = func_003887A0(q);
    scale = (len * 0.97f) / len;
    q->f0 = q->f0 * scale;
    q->f4 = q->f4 * scale;
    if (func_003883C8(&p->hA) == 0) {
        t = p->fC + (q->f14 + q->f14);
        p->fC = t;
        if (t < 15000.0f) {
            p->fC = 15000.0f;
        }
    } else if (decrement_packed_countdown((u8 *)p + 4, q->i1C) != 0) {
        p->fC = 0;
        func_003C7CE0(p);
    }
}
/* localdecomp:end func_U_L01_0046ACD0 */
