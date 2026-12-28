#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/particle.h"

#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L39_005487B8 */
#include "vu0.h"

extern f32 rocket_ember_cone_angle_us;
__asm__(".extern D_L39_0024B0F0, 4");
extern f32 rocket_ember_spawn_jitter_us;
__asm__(".extern D_L39_0024B0F4, 4");
extern s32 rocket_ember_alpha_us;
__asm__(".extern D_L39_0024B0F8, 4");
extern s32 rocket_ember_colour_us;
__asm__(".extern D_L39_0024B0FC, 4");
extern s32 rocket_ember_life_us;
__asm__(".extern D_L39_0024B100, 4");
extern f32 rocket_ember_drag_us;
__asm__(".extern D_L39_0024B104, 4");
extern f32 rocket_ember_min_speed_us;
__asm__(".extern D_L39_0024B108, 4");
extern f32 rocket_ember_max_speed_us;
__asm__(".extern D_L39_0024B10C, 4");
extern f32 rocket_ember_min_size_us;
__asm__(".extern D_L39_0024B110, 4");
extern f32 rocket_ember_max_size_us;
__asm__(".extern D_L39_0024B114, 4");
extern f32 rocket_ember_size_step_us;
__asm__(".extern D_L39_0024B118, 4");

extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern struct Particle *particle_spawn_fire_streak(void *, void *);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ s32 unk_2D0;
} RocketLauncherFireFxMpData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 *unk_40;
} RocketLauncherFireFxVars;


/* Spawns two sets of 20 fire-streak and ember particles around a direction taken from the moby's
 * linked object, rotated step by step by random angles and scaled by tuned constants. */
void rocket_launcher_fire_fx_mp_us(struct Moby *a0) {
    vu0_v4 q;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    u8 *s;
    struct Particle *p;
    s32 i;
    f32 ang;
    s32 life;
    s32 spin;
    f32 f;
    vu0_v4 *c;
    s32 col;

    s = ((RocketLauncherFireFxVars *)a0->pvar)->unk_40;
    if (s == 0) {
        return;
    }
    *(vu0_q *)&v20 = 0;
    v20.x = 0.3f;
    v20.y = -1.0f;
    v20.w = 1.0f;
    col = 0x307F7F7F;
    vec_rotate_by_matrix_us(&v20, &v20, a0->matrix);
    ang = 0.0f;
    vec_add_ab(&v30, &a0->position, &v20);
    a0->class_byte = 6;
    vec_rotate_axis_us(&v20, s + 0x380, s + 0x390, DEG_TO_RAD(20.0f));
    v10 = v20;
    for (i = 19; i >= 0; i--) {
        ang = angle_add_us(ang, rand_range_mp_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&v40, &v10, rand_range_mp_us(0.10000001f, 0.3f));
        p = particle_spawn_fire_streak(&v30, &v40);
        if (p != 0) {
            c = (vu0_v4 *)(&p->data.fire_streak.velocity);
            vec_scale_us(&v40, &v10, 0.75f);
            vec_add_ab(&p->position, &v30, &v40);
            p->data.fire_streak.tail = v30;
            c->w = 2.0f;
            p->position.w = 0.05f;
            p->data.fire_streak.tail.w = 0.5f;
            p->color = col;
            *(s32 *)&p->size = col;
        }
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, s + 0x380, ang);
            quat_rotate_vec_us(&v10, &v20, &q);
        }
    }
    vec_rotate_axis_us(&v20, s + 0x380, s + 0x390, rocket_ember_cone_angle_us * DEG_TO_RAD(1.0f));
    ang = 0.0f;
    v10 = v20;
    qzero(&v60);
    if (((RocketLauncherFireFxMpData *)s)->unk_2D0 != 0) {
        vec_scale_us(&v60, s + 0x140, 1.7f);
    }
    for (i = 0; i < 20; i++) {
        ang = angle_add_us(ang, rand_range_mp_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&v40, &v10, rand_range_mp_us(rocket_ember_min_speed_us * NTSC_FRAME_TIME, rocket_ember_max_speed_us * NTSC_FRAME_TIME));
        vec_add_ab(&v40, &v40, &v60);
        life = rocket_ember_life_us;
        spin = rand_range_signed_mp_us(1.0f, 2.0f);
        v50.x = v30.x + rand_range_signed_mp_us(0.0f, rocket_ember_spawn_jitter_us);
        v50.y = v30.y + rand_range_signed_mp_us(0.0f, rocket_ember_spawn_jitter_us);
        v50.z = v30.z + rand_range_signed_mp_us(0.0f, rocket_ember_spawn_jitter_us);
        f = rand_range_mp_us(rocket_ember_min_size_us, rocket_ember_max_size_us);
        vec_sub_ab(&v50, &v50, &v40);
        particle_spawn_ember_us(&v50, &v40, life, rocket_ember_alpha_us, rocket_ember_colour_us, spin,
                          f * 210000.0f, rocket_ember_size_step_us, rocket_ember_drag_us, 0.0f, 0.0f);
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, s + 0x380, ang);
            quat_rotate_vec_us(&v10, &v20, &q);
        }
    }
}
/* localdecomp:end func_L39_005487B8 */
