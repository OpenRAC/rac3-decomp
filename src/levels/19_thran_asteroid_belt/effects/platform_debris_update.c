#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L19_003D6240 */
extern struct CollResult coll_hit_result;
extern f32 D_L19_001DF250;
extern void moby_pvar_point_position(struct Moby *self, void *out);
extern void debris_ball_fly_step(struct Moby *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern u8 *particle_spawn_fading_puff(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern s32 rand_below(s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} PlatformDebrisUpdateParticle;


/* Update of a piece broken off the platform. It runs the shared debris flight, splashes where it
   touches the surface, and after a delay (or at random late on) fades out and is removed. */
void platform_debris_update(struct Moby *moby) {
    struct PlatformDebrisVars *pvars = moby->pvar;
    vu0_v4 scratch;
    vu0_v4 points[2];
    vu0_v4 velocity[2];
    f32 angle;
    f32 speed;
    PlatformDebrisUpdateParticle *particle;
    s32 i;
    struct LaserRecord *parent;
    u32 alpha;

    moby_pvar_point_position(moby, &scratch);
    debris_ball_fly_step(moby);
    vec_rotate_by_matrix(&points[0], &pvars->unk_20, moby->matrix);
    vec_add_ab(&points[0], &points[0], &moby->position);
    if (coll_sphere_push(&points[0], 2, pvars->unk_20.w, pvars->unk_54) != 0) {
        for (i = 0; i < 2; i++) {
            angle = rand_angle();
            points[1].x = fast_cos(angle) * (pvars->unk_20.w * 0.5f);
            points[1].y = fast_sin(angle) * (pvars->unk_20.w * 0.5f);
            points[1].z = 0.0f;
            vec_add_ab(&points[1], &points[1], &moby->position);
            points[1].z = coll_hit_result.pos.z;
            angle = angle + rand_range(-0.17453292f, 0.17453292f);
            speed = -pvars->unk_08 * rand_range(0.1f, 0.25f);
            velocity[0].x = fast_cos(angle) * speed;
            velocity[0].y = fast_sin(angle) * speed;
            velocity[0].z = 0.0f;
            velocity[0].z = -pvars->unk_08 * rand_range(0.150000006f, 0.300000012f);
            vec_scale(&velocity[0], &velocity[0], 0.5f);
            velocity[0].w = 0.5f;
            vec_scale(&velocity[1], &velocity[0], 0.5f);
            velocity[1].z = 0.0f;
            velocity[1].w = 0.25f;
            particle = particle_spawn_fading_puff(points, velocity, 0.25f);
            if (particle != 0)
                particle->unk_04 = 0x50908080;
        }
    }
    switch (moby->state) {
    case 0:
        parent = (struct LaserRecord *)moby->parent;
        if (parent != 0)
            moby->opacity = parent->opacity;
        if (timer_tick_short(pvars->unk_34) != 0
            || (0.95f < D_L19_001DF250 && rand_below(10) == 0)) {
            moby_set_state(moby, 1, -1);
            moby->mode_flags |= 0x2800;
        }
        break;
    case 1:
        alpha = moby->opacity;
        if (alpha < 2)
            moby_remove(moby);
        else
            moby->opacity = alpha - 2;
        break;
    }
}
/* localdecomp:end func_L19_003D6240 */
