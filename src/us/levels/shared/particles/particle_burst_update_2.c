#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

/* NTSC-U counterpart of func_L01_00471748. */
/* localdecomp:start func_L01_0046E030 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s16 h14;
    s16 h16;
    f32 f18;
    f32 f1C;
} PushableSmokeData;

typedef struct {
    u8 pad0[4];
    s32 c4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    Vec4 pos;
    PushableSmokeData q;
} PushableSmokeParticle;

typedef struct {
    u8 pad0[0x80];
    Vec4 pos;
    u8 pad90[0x170 - 0x90];
    f32 f170;
} HeroPushSource;

extern HeroPushSource hero_us;
extern s32 D_L01_001DFBC0_0046E030;
extern vu0_v4 game_camera_us;
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_003887C8(void *, void *);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);

void func_L01_0046E030(PushableSmokeParticle *p) {
    PushableSmokeData *q = &p->q;
    Vec4 d;
    Vec4 t;
    s32 h;
    Vec4 *hp;

    vec_copy_unless_flag(&p->pos, &p->pos);
    func_003886E8(q, q, 0.9f);
    q->f8 = q->f8 - q->fC;
    vec_add_ab(&p->pos, &p->pos, q);
    hp = &hero_us.pos;
    if (func_003887C8(&p->pos, hp) < 1.05f) {
        if (hero_us.f170 != 0.0f) {
            t = *hp;
            vec_sub_ab(&d, &p->pos, &t);
            func_00388830(&d, &d, hero_us.f170 * 0.2f + func_0037E250(0.1f, 2.0f) * 0.016666668f * 0.15f);
            p->b8 += (s32)((f32)q->h16 * hero_us.f170 * 0.5f);
            vec_add_ab(&p->pos, &p->pos, &d);
        }
    }
    if (D_L01_001DFBC0_0046E030 % 10 == 0) {
        f32 sway;
        q->f1C = func_00389380(q->f1C, 1.0f);
        sway = func_00388978(q->f1C) * 0.0075f;
        func_00388830(&d, &game_camera_us, sway);
        vec_add_ab(q, q, &d);
    }
    h = q->h14;
    if (h >= 0xA0) {
        if (p->hA < h) {
            p->c4 = ((s32)((f32)p->hA / (f32)h * 128.0f) << 24) | 0x353535;
        } else {
            p->c4 = 0x9F353535;
        }
    } else {
        if (p->hA < h) {
            p->c4 = ((s32)((f32)p->hA / (f32)h * 64.0f) << 24) | 0x909090;
        } else {
            p->c4 = 0x40909090;
        }
    }
    p->b8 += q->h16;
    if (func_003883C8(&p->hA) != 0) {
        func_003C7CE0(p);
    }
}
/* localdecomp:end func_L01_0046E030 */
