#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0046C790 (src/levels/shared/L01_0046A938.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
#define U8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
#include "vu0.h"
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
extern void func_003C7CE0(Obj *);
#include "vu0.h"

/* localdecomp:start func_L01_004690E0 */
typedef struct {
    u8 *obj;
    f32 f04;
    f32 f08;
    s16 h0C;
    s16 h0E;
    f32 f10;
    f32 f14;
} PointGlowData;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3;
    s32 rgba;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    PointGlowData sub;
} PointGlowParticle;

extern u8 *point_glow_textures_us[];
extern u8 D_L01_001E2A40_004690E0[];
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(Obj *);
extern void func_003BDA38(void *, s32, void *);
extern void func_00388830(void *, void *, f32);

void particle_point_glow_update_us(PointGlowParticle *p) {
    PointGlowData *s;
    Vec4 a;
    Vec4 b;

    if (p == 0) {
        return;
    }
    s = &p->sub;
    if (func_003883C8(&p->hA) != 0 || p->sub.obj == 0 || (s8)p->sub.obj[0x20] < 0) {
        func_003C7CE0((Obj *)p);
        return;
    }
    s->h0C = (s->h0C + 1) & 0xF;
    if (p->fC < 159600.0f) {
        p->fC += 3989.99976f;
        if (159600.0f < p->fC) {
            p->fC = 159600.0f;
        }
    } else if (159600.0f < p->fC) {
        p->fC -= 15959.999f;
        if (p->fC < 159600.0f) {
            p->fC = 159600.0f;
        }
    }
    s->f08 += 0.00100000005f;
    p->b8 = (s32)(s->f08 * 255.0f);
    p->b2 = point_glow_textures_us[0][s->h0C];
    if (p->fC <= 159600.0f || s->f10 > 0.0f) {
        s->f04 += s->f10;
    }
    if (p->fC <= 159600.0f) {
        if (0.3f < s->f04) {
            s->f10 = -s->f10;
            s->f04 += s->f10;
        } else if (s->f04 < 0.0f) {
            func_003C7CE0((Obj *)p);
            return;
        }
    } else {
        if (0.15f < s->f04) {
            s->f10 = -s->f10;
            s->f04 += s->f10;
        } else if (s->f04 < 0.0f) {
            func_003C7CE0((Obj *)p);
            return;
        }
    }
    p->rgba = (p->rgba & 0xFFFFFF) + ((s32)(s->f04 * 256.0f) << 24);
    s->f14 += (1.0f - s->f14) * 0.174999997f;
    func_003BDA38(s->obj, s->h0E, &a);
    vec_sub_ba(&b, D_L01_001E2A40_004690E0, &a);
    func_00388830(&b, &b, s->f14);
    vec_add_ab(&p->pos, &a, &b);
}
/* localdecomp:end func_L01_004690E0 */
