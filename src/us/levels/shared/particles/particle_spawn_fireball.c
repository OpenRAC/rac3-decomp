#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005C6E90 (src/levels/shared/L39_005C6E90.c): calls func_0019D650, NTSC-U data addresses */
/* localdecomp:start func_L39_005C4B80 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005C4B80;

typedef struct {
    V_005C4B80 v;
    s32 color;
    s32 endcolor;
    u8 a;
    u8 c;
    u8 b;
    u8 life;
    f32 size;
} FireballParticleData;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    s16 life;
    f32 fC;
    V_005C4B80 pos;
    FireballParticleData q;
} FireballParticle;

extern f32 frame_time_fraction_mp_us;
extern f32 render_time_fraction_mp_us;
extern u8 *fireball_texture_mp_us[];
extern s32 rand_below_mp_us(s32);
extern void *func_003C7B98(s32);
extern s32 func_0019D650(void);
extern f32 rand_range_mp_us(f32, f32);
extern void func_00388830(void *, void *, f32);

/* from rac2-decomp's func_002BBCB0 */
void *func_L39_005C4B80(V_005C4B80 *pos, V_005C4B80 *vel, s32 color, s32 endcolor, s32 life, s32 a,
                        s32 b, f32 size, f32 jitter, s32 c) {
    FireballParticle *p;
    FireballParticleData *q;
    V_005C4B80 u;
    V_005C4B80 t;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < frame_time_fraction_mp_us || 0.85f < render_time_fraction_mp_us) && rand_below_mp_us(3) == 0) {
        return 0;
    }
    if ((0.9f < frame_time_fraction_mp_us || 0.9f < render_time_fraction_mp_us) && rand_below_mp_us(2) == 0) {
        return 0;
    }
    if ((1.0f < frame_time_fraction_mp_us || 1.0f < render_time_fraction_mp_us) && rand_below_mp_us(1) == 0) {
        return 0;
    }
    p = func_003C7B98(0xB);
    if (p != 0) {
        p->pos = *pos;
        p->color = color;
        p->f9 = 0xA4;
        p->f3 = rand_below_mp_us(100) < 20 ? 0x44 : 0x48;
        p->f1 = 0;
        p->fC = 0;
        p->f8 = func_0019D650();
        p->f2 = *fireball_texture_mp_us[0];
        q = &p->q;
        t = (V_005C4B80){0};
        t.x = rand_range_mp_us(-1.0f, 1.0f);
        t.y = rand_range_mp_us(-1.0f, 1.0f);
        t.z = rand_range_mp_us(-1.0f, 1.0f);
        u = t;
        func_00388830(&u, &u, jitter);
        vec_add_ab(&q->v, vel, &u);
        q->v.w = jitter * 0.75f;
        p->life = life;
        q->life = life;
        q->a = a;
        q->size = size;
        q->color = color;
        q->endcolor = endcolor;
        q->b = b;
        q->c = c;
    }
    return p;
}
/* localdecomp:end func_L39_005C4B80 */
