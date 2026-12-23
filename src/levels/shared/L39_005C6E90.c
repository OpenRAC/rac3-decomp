#include "common.h"

/* localdecomp:start func_L39_005C6E90 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005C6E90;

typedef struct {
    V_005C6E90 v;
    s32 color;
    s32 endcolor;
    u8 a;
    u8 c;
    u8 b;
    u8 life;
    f32 size;
} Q_005C6E90;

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
    V_005C6E90 pos;
    Q_005C6E90 q;
} P_005C6E90;

extern f32 D_L39_0024BB48;
extern f32 D_L39_0024BB4C;
extern u8 *D_L39_00296844[];
extern s32 func_L39_005B4398(s32);
extern void *func_003CD108(s32);
extern s32 func_0019D510(void);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038CF68(void *, void *, f32);

/* from rac2-decomp's func_002BBCB0 */
/* Spawns a type 11 particle whose velocity is `vel` plus a random offset of length `jitter`.
   Returns 0 when `life` is 0 or no particle is free; when the frame time runs high it also skips
   spawns at random, and spawns none above 1.0 of D_L39_0024BB48 or D_L39_0024BB4C. */
void *func_L39_005C6E90(V_005C6E90 *pos, V_005C6E90 *vel, s32 color, s32 endcolor, s32 life, s32 a,
                        s32 b, f32 size, f32 jitter, s32 c) {
    P_005C6E90 *particle;
    Q_005C6E90 *data;
    V_005C6E90 offset;
    V_005C6E90 random_dir;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < D_L39_0024BB48 || 0.85f < D_L39_0024BB4C) && func_L39_005B4398(3) == 0) {
        return 0;
    }
    if ((0.9f < D_L39_0024BB48 || 0.9f < D_L39_0024BB4C) && func_L39_005B4398(2) == 0) {
        return 0;
    }
    if ((1.0f < D_L39_0024BB48 || 1.0f < D_L39_0024BB4C) && func_L39_005B4398(1) == 0) {
        return 0;
    }
    particle = func_003CD108(0xB);
    if (particle != 0) {
        particle->pos = *pos;
        particle->color = color;
        particle->f9 = 0xA4;
        particle->f3 = func_L39_005B4398(100) < 20 ? 0x44 : 0x48;
        particle->f1 = 0;
        particle->fC = 0;
        particle->f8 = func_0019D510();
        particle->f2 = *D_L39_00296844[0];
        data = &particle->q;
        random_dir = (V_005C6E90){0};
        random_dir.x = func_L39_005B4410(-1.0f, 1.0f);
        random_dir.y = func_L39_005B4410(-1.0f, 1.0f);
        random_dir.z = func_L39_005B4410(-1.0f, 1.0f);
        offset = random_dir;
        func_0038CF68(&offset, &offset, jitter);
        vec_add_ab(&data->v, vel, &offset);
        data->v.w = jitter * 0.75f;
        particle->life = life;
        data->life = life;
        data->a = a;
        data->size = size;
        data->color = color;
        data->endcolor = endcolor;
        data->b = b;
        data->c = c;
    }
    return particle;
}
/* localdecomp:end func_L39_005C6E90 */
