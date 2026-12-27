#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_missile_update.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/enemies_types.h"
#include "structs/particle.h"

/* declared by functions of L13_003C5E20.c, which this file was cut from */
extern void moby_point_position(struct Moby *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L13_003C5EA8 */
#include "vu0.h"


extern u8 zero_vector[8] __attribute__((section(".sdata")));
extern u8 *D_L13_0021EF74[];
extern u8 *coll_result[];
extern void moby_point_position(struct Moby *, s32, u8 *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);
extern void tyhrranoid_missile_trail_draw(u8 *);


static __inline__ void steer_003C5EA8(struct SteerRecord *s) {
    vu0_v4 a;
    vu0_v4 b;
    a = s->unk_00;
    b = s->unk_10;
    math_lerp_vec4(s, &a, &b, 0.005f);
    if (0.6f < vec_length(s)) {
        vec_set_length(s, s, 0.6f);
    }
    if (s->unk_20 == 1) {
        vec_set_length(s, s, 0.6f);
    }
}

/* Update of a homing projectile. It leaves embers, after 60 frames steers towards the wanted
   velocity, turns to face its motion and moves. It explodes when it hits something or after 100
   frames, and keeps a short history of nose positions for its trail. */
void tyhrranoid_missile_update(struct Moby *moby) {
    vu0_v4 tip_pos;
    struct TyhrranoidMissileVars *pvars;
    struct Particle *ember;
    s32 ember_arg;
    s32 hit_something;
    s32 owner_moby;
    f32 ember_size;
    s32 i;
    u8 *trail_point;

    pvars = moby->pvar;
    if (moby->state_time >= 0x65) {
        explosion_spawn(&moby->position, 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    moby_point_position(moby, 0, (u8 *)&tip_pos);
    ember_arg = rand_below(0x28);
    ember_size = rand_range(500.0f, 1500.0f);
    ember = particle_spawn_ember(&tip_pos, zero_vector, 0x11, 0x60, 0x101010, ember_arg, 252000.016f, ember_size, 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember->texture = *D_L13_0021EF74[0];
        ember->blend = 0x44;
    }
    if (moby->state_time >= 0x3D) {
        if (pvars->unk_20 != 0) {
            steer_003C5EA8(pvars);
        }
    }
    {
        vu0_v4 a;
        u8 *pos;
        a = moby->position;
        pos = &moby->position;
        vec_rotate_axis(pvars, pvars, &pvars->unk_10, 0.13962635f);
        moby->rotation.y = -fast_atan2(vec_length_xy(pvars), pvars->unk_00.z);
        moby->rotation.z = fast_atan2(pvars->unk_00.x, pvars->unk_00.y);
        moby->rotation.x = angle_add(moby->rotation.x, 0.13962635f);
        vec_add_ba(&moby->position, &moby->position, pvars);
        owner_moby = (s32)moby->parent;
        moby_list_coll_on();
        hit_something = coll_line(&a, pos, 0, owner_moby, 0);
    }
    if (hit_something != 0) {
        struct Moby *g = coll_result[0x18 / 4];
        if (g != 0 && g->oclass == 0x186D && g->state != 2 && g->state != 5) {
            g->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit_something != 0) {
        struct Moby *g = coll_result[0x18 / 4];
        if (g == 0 || (u32)((u16)g->oclass - 0x199A) >= 3) {
            explosion_spawn(&coll_result[0x20 / 4], 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
            return;
        }
    }
    {
        vu0_v4 b;
        b = tip_pos;
        /* Shift the trail history along and put the newest point first. */
        i = 3;
        trail_point = pvars->unk_50;
        for (; i > 0; i--) {
            ((TyhrranoidMissileUpdateTrailPoint *)trail_point)->unk_10 = *(vu0_q *)trail_point;
            trail_point -= 0x10;
        }
        pvars->pts = b;
    }
    pvars->unk_24 = pvars->unk_24 + 1;
    if (pvars->unk_24 >= 4) {
        draw_callback_add(tyhrranoid_missile_trail_draw, moby);
    }
    moby->state_time = moby->state_time + 1;
}
/* localdecomp:end func_L13_003C5EA8 */
