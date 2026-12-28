#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `projectile_1c33_spawn` in src/levels/shared/weapons/projectile_1c33_update.c.
 * Constants changed from PAL to NTSC-U: 250 -> 300; 0.02 -> 0.0166667; 12 -> 14; 17 -> 20.
 */
#include "vu0.h"

/* localdecomp:start func_L05_003C6778 */
extern void gravity_direction_us(void *, void *, s32);
extern struct Moby *moby_spawn_us(s32, s32);
extern void func_L01_00440A88_003C6778(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern void vec3_cross_us(void *, void *, void *);
extern void func_L01_00467DA8_003C6778(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_0046D570_003C6778(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern u8 D_L05_001D66B0_003C6778;
__asm__(".extern D_L05_001DECB0_003C6778, 8");
extern s32 D_L05_001DECB0_003C6778[2];
__asm__(".extern D_L05_001DECD0_003C6778, 8");
extern f32 D_L05_001DECD0_003C6778[2];
__asm__(".extern D_L05_001DECF0_003C6778, 8");
extern f32 D_L05_001DECF0_003C6778[2];
__asm__(".extern D_L05_001DED10_003C6778, 8");
extern s32 D_L05_001DED10_003C6778[2];

/* Spawns a class 0x1C33 projectile at a position with a velocity, owner, intended target and
   damage amount, with muzzle particles. Returns the new moby, or 0. */
struct Moby *projectile_1c33_spawn_us(void *a0, void *a1, void *pos, void *dir, f32 scale)
{
    vu0_v4 v;
    vu0_v4 d;
    struct Moby *obj;
    struct Projectile1c33Vars *m;
    f32 t;
    s32 i;

    gravity_direction_us(pos, &v, 1);
    obj = moby_spawn_us(0x1C33, 0x80);
    if (obj != 0) {
        m = obj->pvar;
        obj->mode_flags |= 0x100;
        m->timer = 0x12C;
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->scale = 0.003f;
        obj->state = 0;
        *(vu0_q *)&obj->position = *(vu0_q *)pos;
        *(vu0_q *)&m->unk_00 = *(vu0_q *)dir;
        m->target = a1;
        func_L01_00440A88_003C6778(&m->unk_10, 0.2f, 1.0f);
        t = rand_range_us(-1000.0f, 1000.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
        vec_set_length_us(&m->unk_10, &m->unk_10, fast_sin_us(t));
        m->unk_10.w = fast_cos_us(t);
        m->damage = scale;
        m->unk_28 = 0;
        m->unk_24 = 0;
        vec_set_length_us(&d, dir, 1.0f);
        *(vu0_v4 *)&obj->matrix[0] = d;
        vec3_cross_us(&obj->matrix[1], obj->matrix, &v);
        vec_set_length_us(&obj->matrix[1], &obj->matrix[1], 1.0f);
        vec3_cross_us(&obj->matrix[2], &obj->matrix[1], obj->matrix);
        obj->matrix[0].w = obj->matrix[1].w = obj->matrix[2].w = 0.0f;
        m->owner = a0;
        for (i = 0; i < 4; i++) {
            func_L01_00467DA8_003C6778(pos, 0xE, D_L05_001DECD0_003C6778[i], D_L05_001DECF0_003C6778[i], D_L05_001DECB0_003C6778[i], 2, 1, &D_L05_001D66B0_003C6778, 0.0f, 1);
        }
        for (; i < 7; i++) {
            func_L01_0046D570_003C6778(pos, 0x14, D_L05_001DECD0_003C6778[i], D_L05_001DECF0_003C6778[i], D_L05_001DECB0_003C6778[i], 2, 2, &D_L05_001D66B0_003C6778, 0, D_L05_001DED10_003C6778[i - 4], 6, 1);
        }
    }
    return obj;
}
/* localdecomp:end func_L05_003C6778 */
