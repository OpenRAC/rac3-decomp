#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0028EF18);
ASM_FUNC("asm/mp_core/handwritten", func_0028EF20);
ASM_FUNC("asm/mp_core/handwritten", func_0028F020);
ASM_FUNC("asm/mp_core/handwritten", func_0028F0A8);
ASM_FUNC("asm/mp_core/handwritten", func_0028FCD0);
LINKER_REMNANT("asm/mp_core/remnants", func_0028FD68);
/* localdecomp:start func_0028FFD8 */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    s128 pos;
    s8 state;
    u8 pad21[0xC0 - 0x21];
    s128 x;
    s128 y;
    s128 z;
} M_0028FFD8;
typedef struct {
    M_0028FFD8 *owner;
    s32 joint;
    f32 speed;
    u8 face;
    u8 spin;
    u8 glow;
    u8 keep;
    s128 off;
} A_0028FFD8;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 b8;
    u8 pad9;
    s16 timer;
    f32 size;
    s128 pos;
    A_0028FFD8 a;
} P_0028FFD8;

extern s32 func_002800B8(s16 *);
extern void func_0028EF20(void *);
extern void func_0029C5B8(u8 *, s32, u8 *);
extern void func_00280448(void *, void *, void *);
extern f32 func_002802B0(void *, void *);
extern void func_002803B0(void *, void *, f32);
extern vu0_v4 D_00244D40_0028FFD8;

void func_0028FFD8(P_0028FFD8 *p)
{
    A_0028FFD8 *a = &p->a;
    M_0028FFD8 *m;
    vu0_v4 w[4];
    f32 d;
    f32 max = 255.0f;

    if (p->timer >= 0 && func_002800B8(&p->timer) != 0) {
        func_0028EF20(p);
        return;
    }
    m = a->owner;
    if (m != 0) {
        if (m->state < 0) {
            func_0028EF20(p);
            return;
        }
        if (a->joint >= 0) {
            func_0029C5B8((u8 *)m, a->joint, (u8 *)w);
            func_00280448(&p->pos, &a->off, w);
            vec_add_ab(&p->pos, &p->pos, &w[3]);
            ((f32 *)&p->pos)[3] = 0.0f;
        } else {
            p->pos = m->pos;
            func_00280448(w, &a->off, &m->x);
            vec_add_ab(&p->pos, &p->pos, w);
            if (a->glow) {
                vec_sub_ba(&w[1], &p->pos, &D_00244D40_0028FFD8);
                p->b8 = func_002802B0(&w[1], (u8 *)&D_00244D40_0028FFD8 + 0x20) * 6.0f;
            }
            if (a->face) {
                switch (a->face) {
                case 1:
                    vec_sub_ba(&w[2], &p->pos, &m->pos);
                    func_002803B0(&w[2], &w[2], 1.0f);
                    break;
                case 2:
                    *(s128 *)&w[2] = m->x;
                    break;
                case 3:
                    *(s128 *)&w[2] = m->x;
                    vec_neg(&w[2], &w[2]);
                    break;
                case 4:
                    *(s128 *)&w[2] = m->y;
                    break;
                case 5:
                    *(s128 *)&w[2] = m->y;
                    vec_neg(&w[2], &w[2]);
                    break;
                case 6:
                    *(s128 *)&w[2] = m->z;
                    break;
                case 7:
                    *(s128 *)&w[2] = m->z;
                    vec_neg(&w[2], &w[2]);
                    break;
                }
                vec_sub_ba(&w[1], &p->pos, &D_00244D40_0028FFD8);
                func_002803B0(&w[1], &w[1], 1.0f);
                d = -func_002802B0(&w[1], &w[2]);
                d = d * 1.25f + 0.05f;
                if (d < 0.0f) {
                    p->color &= 0x5FFFFFF;
                } else {
                    if (d > 1.0f) {
                        d = 1.0f;
                    }
                    if (a->keep) {
                        s32 t = (f32)((p->color & 0xFF000000) >> 24) * d;
                        p->color = (p->color & 0xFFFFFF) | (t << 24);
                    } else {
                        s32 t = d * max;
                        p->color = (p->color & 0xFFFFFF) | (t << 24);
                    }
                }
            }
        }
    } else {
        p->pos = a->off;
    }
    p->size *= ((f32 *)&a->off)[3];
    p->b8 += a->spin;
}
/* localdecomp:end func_0028FFD8 */
