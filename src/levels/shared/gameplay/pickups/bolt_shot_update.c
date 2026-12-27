#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/gameplay/pickups/bolt_shot_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"

typedef struct {
    u8 pad0[0xB0];
    u8 velocity[0xC4 - 0xB0];
    struct Moby *owner;
    u8 padC8[0xD4 - 0xC8];
    f32 damage;
} V_3CC220;
typedef struct {
    u8 pad0[0x18];
    u8 unk_18;
    u8 unk_19;
    u16 attacker_class;
    u8 pad1C[0x30 - 0x1C];
} ShotDamageRecord;


/* localdecomp:start func_L01_003CCB58 */
extern void bolt_shot_collide_003CCB58(struct Moby *, void *);
extern int timer_tick(void *);
extern void moby_remove(s32);
extern void bolt_shot_draw_003CCB58(u8 *);
extern void draw_callback_add_003CCB58(void *, void *);

/* Update of the projectile spawned by `bolt_shot_spawn`: each frame adds the velocity to its
   position and tests the move for a hit, and removes it once its frame timer has run out. While
   it is alive it queues its draw callback. */
void bolt_shot_update(struct Moby *moby) {
    u8 *velocity = (u8 *)(V_3CC220 *)moby->pvar;
    vu0_q old_pos;
    switch (moby->state) {
    case 0:
        moby->state = 1;
    case 1: {
        u8 *pos = ((u8 *)&moby->position);
        old_pos = *(vu0_q *)pos;
        vec_add_ba(pos, velocity, pos);
        bolt_shot_collide_003CCB58(moby, &old_pos);
        if (timer_tick(velocity + 0x10)) {
            moby->state = 2;
        }
        break;
    }
    case 2:
        moby_remove((s32)moby);
        return;
    }
    draw_callback_add_003CCB58(bolt_shot_draw_003CCB58, moby);
}
/* localdecomp:end func_L01_003CCB58 */

/* localdecomp:start func_L01_003CCC20 */
typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ s32 frames_left;
    /* 0x14 */ s32 scroll_phase;
    /* 0x18 */ s32 distance_travelled;
    /* 0x1C */ f32 damage;
    /* 0x20 */ void *owner;
    /* 0x24 */ s32 full_push;
} BoltShotVars;
__asm__(".extern D_L01_001DEF90, 4");
__asm__(".extern D_L01_001DEF94, 4");
__asm__(".extern D_L01_001DEF98, 4");
__asm__(".extern D_L01_001DEF9C, 4");
__asm__(".extern D_L01_001DEFA0, 4");
__asm__(".extern D_L01_001DEFC0, 4");
__asm__(".extern D_L01_001DEFE0, 4");
__asm__(".extern D_L01_001DF000, 4");
extern f32 D_L01_001DEF90;
extern f32 D_L01_001DEF94;
extern f32 D_L01_001DEF98;
extern f32 D_L01_001DEF9C;
extern s32 bolt_shot_muzzle_colors;
extern s32 D_L01_001DEFA4;
extern f32 bolt_shot_muzzle_sizes;
extern f32 bolt_shot_muzzle_start_sizes;
extern s32 D_L01_001DF000;
extern u8 zero_vector[8];
extern void gravity_direction(void *, void *, s32);
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(f32 *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Spawns a projectile (moby class 0x1B33) at pos with velocity dir, oriented along it with the
   level's up, and throws ten ray particles and seven sparkle and burst particles at the muzzle.
   damage is what a hit deals, full_push keeps the push on the target at full strength (halved
   when 0). Returns the moby, or 0 if none could be spawned. */
struct Moby *bolt_shot_spawn(void *owner, u8 *pos, vu0_v4 *dir, f32 damage, s32 full_push) {
    vu0_v4 up;
    vu0_v4 forward;
    vu0_v4 spark_velocity;
    struct Moby *shot;
    BoltShotVars *pvars;
    s32 i;

    gravity_direction(pos, &up, 1);
    shot = (struct Moby *)moby_spawn(0x1B33, 0x80);
    if (shot != 0) {
        pvars = *(BoltShotVars **)&shot->pvar;
        pvars->frames_left = 0x43;
        shot->update_dist = 0xFF;
        shot->draw_dist = 0xFF;
        shot->state = 0;
        shot->position = *(vu0_v4 *)pos;
        pvars->dir = *dir;
        pvars->damage = damage;
        pvars->distance_travelled = 0;
        pvars->scroll_phase = 0;
        vec_set_length((f32 *)&forward, dir, 1.0f);
        shot->matrix[0] = forward;
        vec3_cross(&shot->matrix[1], &shot->matrix[0], &up);
        vec_set_length((f32 *)&shot->matrix[1], &shot->matrix[1], 1.0f);
        vec3_cross(&shot->matrix[2], &shot->matrix[1], &shot->matrix[0]);
        shot->matrix[0].w = shot->matrix[1].w = shot->matrix[2].w = 0.0f;
        pvars->owner = owner;
        pvars->full_push = full_push;
        for (i = 0; i < 10; i++) {
            rand_direction(&spark_velocity, 0.100000009f, 0.200000018f);
            particle_spawn_moving_ray(pos, &spark_velocity, (rand_int(10, 0x19) * 5 + 2) / 6, D_L01_001DEF90, D_L01_001DEF94,
                              D_L01_001DEF98, D_L01_001DEF9C, bolt_shot_muzzle_colors, D_L01_001DEFA4, 0, 0);
        }
        for (i = 0; i < 4; i++)
            particle_spawn_sparkle(pos, 0xC, (&bolt_shot_muzzle_sizes)[i], (&bolt_shot_muzzle_start_sizes)[i], (&bolt_shot_muzzle_colors)[i],
                              2, 1, zero_vector, 0.0f, 1);
        for (; i < 7; i++)
            particle_spawn_burst(pos, 0x11, (&bolt_shot_muzzle_sizes)[i], (&bolt_shot_muzzle_start_sizes)[i], (&bolt_shot_muzzle_colors)[i], 2, 2,
                              zero_vector, 0, (&D_L01_001DF000)[i - 4], 6, 1);
    }
    return shot;
}
/* localdecomp:end func_L01_003CCC20 */

/* localdecomp:start func_L01_003CCED8 */
__asm__(".extern D_L01_001DF00C_003CCED8, 4");
__asm__(".extern D_L01_001DF010_003CCED8, 4");
extern f32 D_L01_001DF00C_003CCED8;
extern f32 D_L01_001DF010_003CCED8;
typedef struct {
    u8 pad0[0x1C];
    f32 damage;
    struct Moby *owner;
    s32 full_push;
} V_3CCED8;
extern struct Moby *coll_hit_moby_003CCED8[];
extern struct CollResult coll_result_003CCED8;
extern void moby_list_coll_on_003CCED8(void);
extern void moby_list_coll_off_003CCED8(void);
extern int coll_line_003CCED8(void *, void *, int, struct Moby *, int);
extern void vec_set_length_003CCED8(f32 *, V_3CCED8 *, f32);
extern void damage_queue_add(struct Moby *, struct Moby *, int, void *, f32 *, f32);
extern void bolt_shot_impact_effect_003CCED8(void *, int, int, int, struct Moby *);

/* Tests the projectile's move from old_pos for a hit. A hit moby that is not the owner and has
   mode flag 0x4000 gets damage queued with a push along the velocity, and an impact effect
   plays; a hit on no moby plays a larger one. Any hit ends the projectile (state 2); a moby of
   class 6253 that was hit is also put into state 4. */
void bolt_shot_collide(struct Moby *moby, void *old_pos) {
    f32 push[4];
    void *pos = ((u8 *)&moby->position);
    V_3CCED8 *pvars = (V_3CCED8 *)(V_3CC220 *)moby->pvar;
    struct Moby *other;
    int hit;
    f32 push_length;

    moby_list_coll_on_003CCED8();
    hit = coll_line_003CCED8(old_pos, pos, 0, moby, 0);
    if (hit != 0) {
        other = coll_hit_moby_003CCED8[0];
        if (other != 0 && other->oclass == 6253 && other->state != 2 && other->state != 5) {
            other->state = 4;
        }
    }
    moby_list_coll_off_003CCED8();
    if (hit == 0) {
        return;
    }
    if (coll_result_003CCED8.moby != 0) {
        if (coll_result_003CCED8.moby != pvars->owner && (coll_result_003CCED8.moby->mode_flags & 0x4000)) {
            push_length = D_L01_001DF00C_003CCED8;
            if (pvars->full_push == 0) {
                push_length *= 0.5f;
            }
            vec_set_length_003CCED8(push, pvars, push_length);
            push[2] = D_L01_001DF010_003CCED8;
            push[3] = 5627.9248046875f;
            damage_queue_add(coll_result_003CCED8.moby, moby, 0x10001, ((u8 *)&moby->position), push, pvars->damage);
            bolt_shot_impact_effect_003CCED8(((u8 *)&moby->position), 10, 2, 1, moby);
        }
        if (coll_result_003CCED8.moby != 0) {
            moby->state = 2;
            return;
        }
    }
    bolt_shot_impact_effect_003CCED8(((u8 *)&moby->position), 15, 5, 0, moby);
    moby->state = 2;
}
/* localdecomp:end func_L01_003CCED8 */

/* localdecomp:start func_L01_003CD068 */
__asm__(".extern D_L01_001DF028, 4");
__asm__(".extern D_L01_001DF018, 4");
__asm__(".extern D_L01_001DF058, 4");
__asm__(".extern D_L01_001DF068, 4");
__asm__(".extern D_L01_001DF038, 4");
__asm__(".extern D_L01_001DF048, 4");
extern u32 bolt_shot_glow_color_0;
extern u32 bolt_shot_glow_color_1;
extern u32 bolt_shot_glow_color_2;
extern f32 bolt_shot_glow_size_0;
extern f32 bolt_shot_glow_size_1;
extern f32 bolt_shot_glow_size_2;
extern u32 bolt_shot_trail_near_color_0;
extern u32 bolt_shot_trail_near_color_1;
extern u32 bolt_shot_trail_near_color_2;
extern s32 bolt_shot_trail_far_color_0;
extern s32 bolt_shot_trail_far_color_1;
extern s32 bolt_shot_trail_far_color_2;
extern f32 bolt_shot_trail_width_0;
extern f32 bolt_shot_trail_width_1;
extern f32 bolt_shot_trail_width_2;
extern f32 bolt_shot_trail_length_0;
typedef struct {
    /* 0x00 */ f32 a;
    /* 0x04 */ f32 b;
} BoltShotTrailLengthPair;
__asm__(".extern D_L01_001DF04C, 16");
extern BoltShotTrailLengthPair bolt_shot_trail_lengths;
extern f32 vec_length(void *);
extern f32 rand_angle(void);
extern void fx_billboard(u8 *, s32, s32, s32, f32, f32, f32);
extern void fx_moby_quad(void *, void *, s32, u32, s32, s32, f32, f32, f32);


/* Draw callback of the projectile: scrolls its texture phase and draws three camera-facing quads
   at its position, and once it has travelled more than 1 unit also three quads on the moby's
   axes. */
void bolt_shot_draw(u8 *moby) {
    struct BoltShotVars *pvars;
    vu0_v4 offset;

    *(vu0_q *)&offset = 0;
    pvars = *(u8 **)&((struct Moby *)moby)->pvar;
    offset.w = 1.0f;
    pvars->tex = pvars->tex - 0.1f;
    if (pvars->tex <= -8.0f)
        pvars->tex = pvars->tex + 8.0f;
    pvars->unk_18 = pvars->unk_18 + vec_length(pvars);
    fx_billboard(moby + 0x10, 0x31, bolt_shot_glow_color_0, 1, bolt_shot_glow_size_0, 0.0f, rand_angle());
    fx_billboard(moby + 0x10, 0x31, bolt_shot_glow_color_1, 0, bolt_shot_glow_size_1, 0.0f, rand_angle());
    fx_billboard(moby + 0x10, 0x2F, bolt_shot_glow_color_2, 1, bolt_shot_glow_size_2, 0.0f, rand_angle());
    if (1.0f < pvars->unk_18) {
        fx_moby_quad(moby, &offset, 1, bolt_shot_trail_near_color_0, bolt_shot_trail_far_color_0, 0x17, bolt_shot_trail_width_0, bolt_shot_trail_length_0, pvars->tex);
        fx_moby_quad(moby, &offset, 1, bolt_shot_trail_near_color_1, bolt_shot_trail_far_color_1, 0x17, bolt_shot_trail_width_1, bolt_shot_trail_lengths.a, pvars->tex);
        fx_moby_quad(moby, &offset, 1, bolt_shot_trail_near_color_2, bolt_shot_trail_far_color_2, 0x17, bolt_shot_trail_width_2, bolt_shot_trail_lengths.b, pvars->tex);
    }
}
/* localdecomp:end func_L01_003CD068 */

/* localdecomp:start func_L01_003CD248 */
__asm__(".extern D_L01_001DF078, 4");
__asm__(".extern D_L01_001DF080, 4");
__asm__(".extern D_L01_001DF084, 4");
__asm__(".extern D_L01_001DF088, 4");
__asm__(".extern D_L01_001DF08C, 4");
__asm__(".extern D_L01_001DF090, 4");
__asm__(".extern D_L01_001DF094, 4");
__asm__(".extern D_L01_001DF098, 4");
extern s32 bolt_shot_impact_color;
extern s32 bolt_shot_impact_glow_color;
extern f32 bolt_shot_impact_speed_min;
extern f32 bolt_shot_impact_speed_max;
extern f32 bolt_shot_impact_rise_min;
extern f32 bolt_shot_impact_rise_max;
extern f32 D_L01_001DF090;
extern f32 bolt_shot_impact_size_min;
extern f32 bolt_shot_impact_size_max;
extern vu0_v4 camera_position;
extern vu0_v4 hero_gravity_down;
extern u8 *particle_type_textures[];
extern f32 rand_range_signed(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void vec_rotate_axis(void *, f32, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *particle_spawn_glow(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect at a point: spark_count sparkle particles thrown towards `camera_position`
   (probably the camera), smoke_count puffs of dark smoke and two glows. short_glow gives the
   glows a shorter random life (8 to 17 instead of 21 to 50). Moves the point towards
   `camera_position` as it places the glows; the moby argument is unused. */
void bolt_shot_impact_effect(void *point, s32 smoke_count, s32 spark_count, s32 short_glow, u8 *moby) {
    vu0_v4 *pos = point;
    vu0_v4 up_axis;
    vu0_v4 velocity;
    vu0_v4 to_camera;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 size;
    f32 yaw;
    f32 pitch;
    struct BoltShotImpactSmoke *smoke;
    struct BoltShotImpactSmokeData *smoke_data;
    u8 *glow;

    *(vu0_q *)&up_axis = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    vec_sub_ab(&to_camera, &camera_position, pos);
    for (i = 0; i < spark_count; i++) {
        {
            a = *pos;
            a.x += rand_range_signed(0.0f, 0.05f);
            a.y += rand_range_signed(0.0f, 0.05f);
            a.z += rand_range_signed(0.0f, 0.05f);
            spin = rand_below(2);
            if (spin == 0)
                spin--;
            vec_rotate_axis(&velocity, rand_range(-1.0471976f, 1.0471976f), &to_camera, &up_axis);
            vec_set_length((f32 *)&velocity, &velocity, rand_range(bolt_shot_impact_speed_min, bolt_shot_impact_speed_max) * 0.020000001f);
            velocity.z = rand_range(bolt_shot_impact_rise_min, bolt_shot_impact_rise_max) * 0.020000001f;
            particle_spawn_sparkle((u8 *)&a, 0x32, rand_range(bolt_shot_impact_size_min, bolt_shot_impact_size_max), bolt_shot_impact_size_max,
                              bolt_shot_impact_color, 0, spin, &velocity, D_L01_001DF090 * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            vec_scale(&a, &hero_gravity_down, -(rand_range(0.1f, 1.5f) * 0.020000001f));
            k = (s32)rand_range_signed(1.0f, 2.0f);
            size = rand_range(0.15f, 0.35f) * 210000.0f;
            c.x = pos->x + rand_range_signed(0.0f, 0.1f);
            c.y = pos->y + rand_range_signed(0.0f, 0.1f);
            c.z = pos->z + rand_range_signed(0.0f, 0.1f);
            smoke = particle_spawn_smoke(&c, 0.0f, 1.0f, 1.01f, size, k, &a, 0x7F202020, 0);
            if (smoke != 0) {
                smoke->unk_0A = 0x4B;
                smoke_data = (u8 *)smoke + 0x20;
                smoke->unk_03 = 0x44;
                smoke->unk_09 = 0x44;
                smoke_data->unk_1C = 4.0f;
                smoke_data->unk_04 = 3;
                smoke_data->unk_0A = 0x30;
                smoke_data->unk_0B = (u8)smoke->unk_0A;
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        pitch = rand_range(-0.9599311f, -1.3962634f);
        yaw = rand_angle();
        dir_from_angles(&a, rand_range(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
        vec_sub_ab(&c, &camera_position, pos);
        vec_set_length((f32 *)&c, &c, 0.3f);
        vec_add_ba(pos, pos, &c);
        size = rand_range(20000.0f, 75000.0f);
        glow_pos.x = pos->x + rand_range_signed(0.0f, 0.02f);
        glow_pos.y = pos->y + rand_range_signed(0.0f, 0.02f);
        glow_pos.z = pos->z + rand_range_signed(0.01f, 0.05f);
        if (short_glow)
            glow = particle_spawn_glow(&glow_pos, &a, bolt_shot_impact_color, bolt_shot_impact_glow_color, size, 0.1f, rand_int(8, 0x11), 1, 1, -1, one);
        else
            glow = particle_spawn_glow(&glow_pos, &a, bolt_shot_impact_color, bolt_shot_impact_glow_color, size, 0.1f, rand_int(0x15, 0x32), 1, 1, -1, one);
        if (glow != 0)
            glow[2] = particle_type_textures[0x16C / 4][1];
    }
}
/* localdecomp:end func_L01_003CD248 */

/* localdecomp:start func_L01_003CD778 */
extern void arc_shot_impact_effect(void *, int, int, int, struct Moby *, int);
extern void arc_shot_collide(struct Moby *, int);
extern void arc_shot_update_curve(u8 *);
extern void arc_shot_draw(u8 *);
extern void draw_callback_add_003CD778(void *, void *);

/* Update of the moby spawned by `arc_shot_spawn` (class 0x1B3C): moves it by its velocity,
   tests for a hit, reshapes its curve back to the owner and counts its lifetime down, ending
   with an impact effect. Queues its draw callback while it is alive. */
void arc_shot_update(struct Moby *moby) {
    V_3CC220 *pvars = (V_3CC220 *)moby->pvar;
    vu0_q old_pos;
    switch (moby->state) {
    case 0:
        moby->state = 1;
    case 1: {
        u8 *pos = ((u8 *)&moby->position);
        old_pos = *(vu0_q *)pos;
        vec_add_ba(pos, pvars->velocity, pos);
        arc_shot_collide(moby, (int)&old_pos);
        arc_shot_update_curve((u8 *)moby);
        if (timer_tick((u8 *)pvars + 0xD0)) {
            moby->state = 2;
            arc_shot_impact_effect(pos, 20, 5, 0, moby, pvars->owner != 0);
        }
        break;
    }
    case 2:
        moby_remove((s32)moby);
        return;
    }
    draw_callback_add_003CD778(arc_shot_draw, moby);
}
/* localdecomp:end func_L01_003CD778 */

/* localdecomp:start func_L01_003CD878 */
typedef struct {
    u8 pad0[0x20];
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u8 pad30[0x80];
    vu0_v4 velocity;
    void *wobble_params;
    s32 owner;
    s32 owner_point;
    s32 scroll_phase;
    s32 frames_left;
    f32 damage;
} ArcShotVars;

__asm__(".extern D_L01_001DF0F0, 4");
__asm__(".extern D_L01_001DF110, 4");
__asm__(".extern D_L01_001DF130, 4");
__asm__(".extern D_L01_001DF150, 4");
__asm__(".extern D_L01_001DF0B0, 4");
__asm__(".extern D_L01_001DF0A0, 4");
__asm__(".extern D_L01_001DF0A4, 4");
__asm__(".extern D_L01_001DF0A8, 4");
extern s32 arc_shot_muzzle_colors;
extern f32 arc_shot_muzzle_sizes;
extern f32 arc_shot_muzzle_start_sizes;
extern s32 D_L01_001DF150;
extern s32 arc_shot_curve_params;
extern s32 arc_shot_curve_color_0;
extern s32 arc_shot_curve_color_1;
extern s32 arc_shot_default_lifetime;
extern void fx_curve_wobble_init(void *, void *);

/* Spawns a moby of class 0x1B3C at pos flying along dir, drawn as a wobbling curve tied to point
   owner_point of the owner, and throws seven sparkle and burst particles. lifetime is in frames
   at 60 Hz (-1 takes the default) and damage is what a hit deals. Returns the moby, or 0 if none
   could be spawned. */
struct Moby *arc_shot_spawn(s32 owner, vu0_v4 *pos, vu0_v4 *dir, s32 owner_point, f32 damage, s32 lifetime) {
    vu0_v4 up;
    vu0_v4 forward;
    struct Moby *bolt;
    ArcShotVars *pvars;
    s32 i;

    gravity_direction(pos, &up, 1);
    bolt = (struct Moby *)moby_spawn(0x1B3C, 0x100);
    if (bolt != 0) {
        pvars = *(ArcShotVars **)&bolt->pvar;
        if (lifetime == -1) {
            pvars->frames_left = (arc_shot_default_lifetime * 5 + 2) / 6;
        } else {
            pvars->frames_left = (lifetime * 5 + 2) / 6;
        }
        bolt->update_dist = 0xFF;
        bolt->draw_dist = 0xFF;
        bolt->state = 0;
        bolt->position = *pos;
        pvars->velocity = *dir;
        pvars->owner_point = owner_point;
        pvars->damage = damage;
        pvars->scroll_phase = 0;
        vec_set_length((f32 *)&forward, dir, 1.0f);
        bolt->matrix[0] = forward;
        vec3_cross(&bolt->matrix[1], &bolt->matrix[0], &up);
        vec_set_length((f32 *)&bolt->matrix[1], &bolt->matrix[1], 1.0f);
        vec3_cross(&bolt->matrix[2], &bolt->matrix[1], &bolt->matrix[0]);
        bolt->matrix[0].w = bolt->matrix[1].w = bolt->matrix[2].w = 0.0f;
        pvars->owner = owner;
        for (i = 0; i < 4; i++) {
            particle_spawn_sparkle((u8 *)pos, 0xC, (&arc_shot_muzzle_sizes)[i], (&arc_shot_muzzle_start_sizes)[i], (&arc_shot_muzzle_colors)[i], 2, 1, zero_vector, 0.0f, 1);
        }
        for (; i < 7; i++) {
            particle_spawn_burst((u8 *)pos, 0x11, (&arc_shot_muzzle_sizes)[i], (&arc_shot_muzzle_start_sizes)[i], (&arc_shot_muzzle_colors)[i], 2, 2, zero_vector, 0, (&D_L01_001DF150)[i - 4], 6, 1);
        }
        pvars->wobble_params = &arc_shot_curve_params;
        pvars->unk_24 = pvars->unk_20 = arc_shot_curve_color_0;
        pvars->unk_2C = pvars->unk_28 = arc_shot_curve_color_1;
        fx_curve_wobble_init(pvars, &arc_shot_curve_params);
    }
    return bolt;
}
/* localdecomp:end func_L01_003CD878 */

/* localdecomp:start func_L01_003CDB08 */


extern struct Moby *coll_hit_moby[];
extern struct CollResult coll_result;
extern void damage_info_fill(ShotDamageRecord *, struct Moby *, int, f32, f32 *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern int coll_line(int, void *, int, struct Moby *, ShotDamageRecord *);
extern void damage_queue(struct Moby *, ShotDamageRecord *);

/* Hit test for the class 0x1B3C projectile's move from old_pos: fills a damage record with a
   push along the velocity and runs a line test. A hit moby that is not the owner and has mode
   flag 0x4000 gets the damage queued and an impact effect plays; a hit on no moby plays a
   smaller one. Any hit ends the projectile (state 2); a moby of class 6253 that was hit is also
   put into state 4. */
void arc_shot_collide(struct Moby *moby, int old_pos) {
    f32 push_dir[4];
    ShotDamageRecord damage;
    void *pos = ((u8 *)&moby->position);
    V_3CC220 *pvars = (V_3CC220 *)moby->pvar;
    struct Moby *other;
    int hit;

    vec_set_length(push_dir, pvars->velocity, 1.0f);
    damage_info_fill(&damage, moby, 0x410001, pvars->damage, push_dir);
    damage.unk_18 = 5;
    damage.attacker_class = moby->oclass;
    damage.unk_19 = 3;
    moby_list_coll_on();
    hit = coll_line(old_pos, pos, 16, moby, &damage);
    if (hit != 0) {
        other = coll_hit_moby[0];
        if (other != 0 && other->oclass == 6253 && other->state != 2 && other->state != 5) {
            other->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit == 0) {
        return;
    }
    if (coll_result.moby != 0) {
        if (coll_result.moby != pvars->owner && (coll_result.moby->mode_flags & 0x4000)) {
            vec_set_length(push_dir, pvars->velocity, 1.0f);
            damage_info_fill(&damage, moby, 0x410001, pvars->damage, push_dir);
            damage.unk_18 = 5;
            damage.unk_19 = 3;
            damage.attacker_class = moby->oclass;
            damage_queue(coll_result.moby, &damage);
            arc_shot_impact_effect(((u8 *)&moby->position), 30, 10, 1, moby, pvars->owner != 0);
        }
        if (coll_result.moby != 0) {
            moby->state = 2;
            return;
        }
    }
    arc_shot_impact_effect(((u8 *)&moby->position), 20, 5, 0, moby, pvars->owner != 0);
    moby->state = 2;
}
/* localdecomp:end func_L01_003CDB08 */

/* localdecomp:start func_L01_003CDCE8 */
__asm__(".extern D_L01_001DF160, 8");
__asm__(".extern D_L01_001DF170, 8");
__asm__(".extern D_L01_001DF180, 8");
__asm__(".extern D_L01_001DF190, 8");
extern f32 arc_shot_glow_sizes[2];
extern s32 arc_shot_glow_colors[2];
extern s32 arc_shot_glow_textures[2];
extern s32 arc_shot_glow_blends[2];
extern void jagged_curve_draw(struct ArcShot2Vars *, s32);

/* Draw callback of the class 0x1B3C projectile: scrolls its texture phase, draws three
   camera-facing quads at its position and then the jagged curve. */
void arc_shot_draw(u8 *moby) {
    struct ArcShot2Vars *pvars = *(u8 **)&((struct Moby *)moby)->pvar;
    f32 phase = pvars->phase - 0.1f;
    s32 i;
    pvars->phase = phase;
    if (phase <= -8.0f) {
        pvars->phase = phase + 8.0f;
    }
    for (i = 0; i < 3; i++) {
        fx_billboard(moby + 0x10, arc_shot_glow_textures[i], arc_shot_glow_colors[i], arc_shot_glow_blends[i], arc_shot_glow_sizes[i], 0.0f, rand_angle());
    }
    jagged_curve_draw(pvars, pvars->params);
}
/* localdecomp:end func_L01_003CDCE8 */

/* localdecomp:start func_L01_003CDDD8 */
__asm__(".extern D_L01_001DF1A0, 4");
__asm__(".extern D_L01_001DF1A8, 4");
__asm__(".extern D_L01_001DF1AC, 4");
__asm__(".extern D_L01_001DF1B0, 4");
__asm__(".extern D_L01_001DF1B4, 4");
__asm__(".extern D_L01_001DF1B8, 4");
__asm__(".extern D_L01_001DF1BC, 4");
__asm__(".extern D_L01_001DF1C0, 4");
__asm__(".extern D_L01_001DF1C4, 4");
__asm__(".extern D_L01_001DF1C8, 4");
__asm__(".extern D_L01_001DF1CC, 4");
__asm__(".extern D_L01_001DF1D0, 4");
__asm__(".extern D_L01_001DF1D4, 4");
extern s32 arc_shot_impact_color;
extern s32 arc_shot_impact_glow_color;
extern s32 arc_shot_impact_sparkle_color;
extern f32 arc_shot_impact_speed_min;
extern f32 arc_shot_impact_speed_max;
extern f32 arc_shot_impact_rise_min;
extern f32 arc_shot_impact_rise_max;
extern f32 D_L01_001DF1BC;
extern f32 arc_shot_impact_size_min;
extern f32 arc_shot_impact_size_max;
extern f32 arc_shot_impact_glow_size_min;
extern f32 arc_shot_impact_glow_size_max;
extern f32 arc_shot_impact_smoke_size_min;
extern f32 arc_shot_impact_smoke_size_max;
extern vu0_v4 camera_position_003CDDD8;
extern vu0_v4 hero_gravity_down_003CDDD8;

/* Impact effect like `bolt_shot_impact_effect` with its own tuning values: spark_count sparkles,
   smoke_count smoke puffs and, only if draw_glows is set, two glows. short_glow gives the glows
   a shorter life. Moves the point towards `camera_position` (probably the camera) when it places
   glows. */
void arc_shot_impact_effect(void *point, s32 smoke_count, s32 spark_count, s32 short_glow, struct Moby *unused, s32 draw_glows) {
    vu0_v4 *pos = point;
    vu0_v4 up_axis;
    vu0_v4 velocity;
    vu0_v4 to_camera;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j, m;
    s32 one;
    f32 size;
    f32 yaw;
    f32 pitch;
    struct ArcShotImpactSmoke *smoke;
    struct ArcShotImpactSmokeData *smoke_data;
    u8 *glow;

    *(vu0_q *)&up_axis = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    vec_sub_ab(&to_camera, &camera_position_003CDDD8, pos);
    for (i = 0; i < spark_count; i++) {
        {
            a = *pos;
            a.x += rand_range_signed(0.0f, 0.05f);
            a.y += rand_range_signed(0.0f, 0.05f);
            a.z += rand_range_signed(0.0f, 0.05f);
            spin = rand_below(2);
            if (spin == 0)
                spin--;
            vec_rotate_axis(&velocity, rand_range(-1.0471976f, 1.0471976f), &to_camera, &up_axis);
            vec_set_length((f32 *)&velocity, &velocity, rand_range(arc_shot_impact_speed_min, arc_shot_impact_speed_max) * 0.020000001f);
            velocity.z = rand_range(arc_shot_impact_rise_min, arc_shot_impact_rise_max) * 0.020000001f;
            particle_spawn_sparkle((u8 *)&a, 0x32, rand_range(arc_shot_impact_size_min, arc_shot_impact_size_max), arc_shot_impact_size_max,
                              arc_shot_impact_sparkle_color, 0, spin, &velocity, D_L01_001DF1BC * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            vec_scale(&a, &hero_gravity_down_003CDDD8, -(rand_range(0.1f, 1.5f) * 0.020000001f));
            k = (s32)rand_range_signed(1.0f, 2.0f);
            size = rand_range(arc_shot_impact_smoke_size_min, arc_shot_impact_smoke_size_max) * 210000.0f;
            c.x = pos->x + rand_range_signed(0.0f, 0.1f);
            c.y = pos->y + rand_range_signed(0.0f, 0.1f);
            c.z = pos->z + rand_range_signed(0.0f, 0.1f);
            smoke = particle_spawn_smoke(&c, 0.0f, 1.0f, 1.01f, size, k, &a, 0x7F202020, 0);
            if (smoke != 0) {
                smoke->unk_0A = 0x4B;
                smoke_data = (u8 *)smoke + 0x20;
                smoke->unk_03 = 0x44;
                smoke->unk_09 = 0x44;
                smoke_data->unk_1C = 4.0f;
                smoke_data->unk_04 = 3;
                smoke_data->unk_0A = 0x30;
                smoke_data->unk_0B = (u8)smoke->unk_0A;
            }
        }
    }
    if (draw_glows != 0) {
        for (m = 0; m < 2; m++) {
            pitch = rand_range(-0.9599311f, -1.3962634f);
            yaw = rand_angle();
            dir_from_angles(&a, rand_range(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
            vec_sub_ab(&c, &camera_position_003CDDD8, pos);
            vec_set_length((f32 *)&c, &c, 0.3f);
            vec_add_ba(pos, pos, &c);
            size = rand_range(arc_shot_impact_glow_size_min, arc_shot_impact_glow_size_max);
            glow_pos.x = pos->x + rand_range_signed(0.0f, 0.02f);
            glow_pos.y = pos->y + rand_range_signed(0.0f, 0.02f);
            glow_pos.z = pos->z + rand_range_signed(0.01f, 0.05f);
            one = 1;
            if (short_glow)
                glow = particle_spawn_glow(&glow_pos, &a, arc_shot_impact_color, arc_shot_impact_glow_color, size, 0.1f, rand_int(8, 0x11), 1, 1, -1, one);
            else
                glow = particle_spawn_glow(&glow_pos, &a, arc_shot_impact_color, arc_shot_impact_glow_color, size, 0.1f, rand_int(0x15, 0x32), 1, 1, -1, one);
            if (glow != 0)
                glow[2] = particle_type_textures[0x16C / 4][1];
        }
    }
}
/* localdecomp:end func_L01_003CDDD8 */

/* localdecomp:start func_L01_003CE2E8 */
__asm__(".extern D_L01_001DF0A8, 4");
__asm__(".extern D_L01_001DF0A0, 4");
__asm__(".extern D_L01_001DF0A4, 4");
extern void moby_point_position_l01(s32, s32, struct ArcShotVars *);
extern s32 colour_lerp(s32, s32, f32);
extern void curve_handles_wobble(struct ArcShotVars *, s32);

/* While the projectile has an owner, sets one end of its curve to the owner's point and the
   other to its own position, scales the curve's two pairs of values by the share of lifetime
   left, and wobbles the curve's handles. */
void arc_shot_update_curve(u8 *moby) {
    struct ArcShotVars *pvars = *(u8 **)&((struct Moby *)moby)->pvar;
    if (pvars->kind != 0) {
        f32 life_share;
        s32 a;
        s32 b;
        s32 c;
        moby_point_position_l01(pvars->kind, pvars->unk_C8, pvars);
        *(vu0_q *)&pvars->unk_10 = *(vu0_q *)&((struct Moby *)moby)->position;
        life_share = (f32)pvars->owner;
        life_share = life_share / (f32)((arc_shot_default_lifetime * 5 + 2) / 6);
        a = colour_lerp(0, arc_shot_curve_color_0, life_share);
        b = arc_shot_curve_color_1;
        pvars->unk_24 = a;
        c = colour_lerp(0, b, life_share);
        b = arc_shot_curve_color_0;
        pvars->unk_2C = c;
        c = colour_lerp(0, b, life_share);
        b = arc_shot_curve_color_1;
        pvars->unk_20 = c;
        c = colour_lerp(0, b, life_share);
        pvars->unk_28 = c;
        curve_handles_wobble(pvars, (s32)(void *)pvars->unk_C0);
    }
}
/* localdecomp:end func_L01_003CE2E8 */

/* localdecomp:start func_L01_003CE3D0 */
typedef struct {
    f32 velocity[4];
    u8 pad10[4];
    f32 damage;
    s32 life_timer;
    s32 shrink_delay;
    f32 intensity;
    f32 size_share;
} V_3CE3D0;
typedef struct StripShotMoby StripShotMoby;
struct StripShotMoby {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 state;
    u8 pad21[0x68 - 0x21];
    V_3CE3D0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 attacker_class;
    u8 padAC[0xB2 - 0xAC];
    s16 uid;
    u8 padB4[0xB8 - 0xB4];
    StripShotMoby *owner;
    u8 padBC[0xC0 - 0xBC];
    u8 rot[0x10];
};

__asm__(".extern D_L01_001DF1DC_003CE3D0, 4");
__asm__(".extern D_L01_001DF1E0_003CE3D0, 4");
__asm__(".extern D_L01_001DF1E4_003CE3D0, 4");
__asm__(".extern D_L01_001DF1E8_003CE3D0, 4");
__asm__(".extern D_L01_001DF1EC_003CE3D0, 4");
__asm__(".extern D_L01_001DF1F4_003CE3D0, 4");
__asm__(".extern D_L01_001DF1F8_003CE3D0, 4");
__asm__(".extern D_L01_001DF204_003CE3D0, 4");
__asm__(".extern D_L01_001DF208_003CE3D0, 4");
extern f32 D_L01_001DF1DC_003CE3D0;
extern f32 D_L01_001DF1E0_003CE3D0;
extern f32 D_L01_001DF1E4_003CE3D0;
extern f32 D_L01_001DF1E8_003CE3D0;
extern f32 D_L01_001DF1EC_003CE3D0;
extern f32 D_L01_001DF1F4_003CE3D0;
extern f32 D_L01_001DF1F8_003CE3D0;
extern f32 D_L01_001DF204_003CE3D0;
extern f32 D_L01_001DF208_003CE3D0;
extern s32 frame_counter;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern struct Moby *coll_hit_moby_003CE3D0[];
extern void damage_info_fill_003CE3D0(ShotDamageRecord *, struct Moby *, int, f32, f32 *);
extern void moby_list_coll_on_003CE3D0(void);
extern void moby_list_coll_off_003CE3D0(void);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, u8 *);
extern void moby_set_state_003CE3D0(struct Moby *, s32, s32);
extern s32 sphere_frustum_classify(void *, f32);
extern void strip_shot_draw_003CE3D0(StripShotMoby *);
extern void draw_callback_add_003CE3D0(void *, void *);

/* Update of the projectile spawned by `strip_shot_spawn`: grows in (and fades out once in state
   2, being removed below 0.01) while flying along its velocity. On a hit, on a sphere contact
   (tested every other frame) or when its life timer ends it damages what it touches, explodes
   and enters state 2. Queues its draw callback when its glow is in view. */
void strip_shot_update(StripShotMoby *moby) {
    V_3CE3D0 *pvars = moby->vars;
    vu0_v4 next_pos;
    f32 sphere[4];
    ShotDamageRecord damage;
    f32 length;
    int hit;
    u8 *pos;
    StripShotMoby *owner;
    ShotDamageRecord *damage_ptr;

    if (moby->state == 2) {
        pvars->intensity = pvars->intensity - D_L01_001DF1E4_003CE3D0;
        if (pvars->intensity < 0.01f) {
            moby_remove((s32)moby);
            return;
        }
    } else {
        if (pvars->intensity < D_L01_001DF1E0_003CE3D0) {
            pvars->intensity = pvars->intensity + D_L01_001DF1DC_003CE3D0;
            if (D_L01_001DF1E0_003CE3D0 < pvars->intensity) {
                pvars->intensity = D_L01_001DF1E0_003CE3D0;
            }
        }
        vec_add_ba(&next_pos, moby->pos, pvars);
        damage_info_fill_003CE3D0(&damage, (struct Moby *)moby->owner, 1, pvars->damage, (f32 *)pvars);
        damage.unk_18 = 1;
        damage.attacker_class = moby->attacker_class;
        owner = moby->owner;
        moby_list_coll_on_003CE3D0();
        hit = coll_line((int)moby->pos, &next_pos, 0, (struct Moby *)owner, &damage);
        if (hit != 0) {
            struct Moby *other = coll_hit_moby_003CE3D0[0];
            if (other != 0 && other->oclass == 0x186D && other->state != 2 && other->state != 5) {
                other->state = 4;
            }
        }
        moby_list_coll_off_003CE3D0();
        pos = moby->pos;
        damage_ptr = &damage;
        if (hit != 0 ||
            (((frame_counter + moby->owner->uid) & 1) && coll_sphere_push(pos, 1, moby->owner, D_L01_001DF1E8_003CE3D0) != 0) ||
            timer_tick(&pvars->life_timer) != 0) {
            ball_damage(pos, 0, moby->owner, damage_ptr, D_L01_001DF1EC_003CE3D0);
            explosion_spawn(pos, 0, 5, 5, 5, 5, 5, 0, 0.2f, 0.0f, 0.0f, 1.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x38F7, 0xF7, 0x40FF, 0xFF, 0xFF, 0x30FF,
                              0x7F0060FF, 0x280000FF, 0x30FF, 0);
            moby_play_sound(0, 0, (u8 *)moby);
            moby_set_state_003CE3D0((struct Moby *)moby, 2, -1);
        }
        *(vu0_v4 *)moby->pos = next_pos;
    }
    if (timer_tick(&pvars->shrink_delay) != 0) {
        if (D_L01_001DF1F8_003CE3D0 < pvars->size_share) {
            pvars->size_share = pvars->size_share - D_L01_001DF1F4_003CE3D0;
            if (pvars->size_share < D_L01_001DF1F8_003CE3D0) {
                pvars->size_share = D_L01_001DF1F8_003CE3D0;
            }
        }
    }
    length = pvars->size_share * pvars->intensity;
    vec_set_length(sphere, moby->rot, -D_L01_001DF204_003CE3D0 * length);
    vec_add_ab(sphere, sphere, moby->pos);
    sphere[3] = D_L01_001DF208_003CE3D0 * length;
    if ((level_current != 1 || moby->owner->attacker_class != 0xC23 ? sphere_frustum_classify(sphere, 64.0f) : sphere_frustum_classify(sphere, 255.0f)) >= 0) {
        draw_callback_add_003CE3D0(strip_shot_draw_003CE3D0, moby);
    }
}
/* localdecomp:end func_L01_003CE3D0 */

/* localdecomp:start func_L01_003CE780 */
extern u8 *moby_spawn(int,int);
extern void moby_set_state(void *,int,int);
extern float vec_length_xy(void *);
extern float fast_atan2(float,float);
extern void mat3_from_euler_vu0(void *,void *);
extern float strip_shot_start_intensity;
extern int strip_shot_shrink_delay;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 pad_36[0x32];
    /* 0x68 */ void *pvars;
    /* 0x6C */ u8 pad_6C[0x4C];
    /* 0xB8 */ void *owner;
    /* 0xBC */ u8 pad_BC[0x38];
    /* 0xF4 */ float unk_F4;
    /* 0xF8 */ float angle;
} BoltShotUpdateShot;

__asm__(".extern D_L01_001DF1D8,4");
__asm__(".extern D_L01_001DF1F0,4");
typedef struct { vu0_q velocity; int unk_10; float damage; int life_timer; int shrink_delay; float intensity; float size_share; int color0; int color1; } StripShotVars;
/* Spawns a projectile (moby class 0x1B62) at position, turned to face its velocity, with a life
   timer of 500 frames. damage is what it deals; the two colors are stored but the draw callback
   overwrites them. Returns the moby, or 0 if none could be spawned. */
u8 *strip_shot_spawn(void *owner,void *position,struct StripShotSpawnVelocity *velocity,int color0,int color1,float damage) {
    u8 *shot;
    struct StripShotVars *pvars;
    float start_intensity; int shrink_delay;
    shot=moby_spawn(0x1B62,0x80);
    if(shot) {
        ((BoltShotUpdateShot *)shot)->owner=owner;
        ((BoltShotUpdateShot *)shot)->unk_34|=1;
        shot[0x31]=0;
        pvars=((StripShotVars *)((BoltShotUpdateShot *)shot)->pvars);
        shot[0x30]=255;
        moby_set_state(shot,1,-1);
        ((BoltShotUpdateShot *)shot)->unk_10=*(vu0_q *)position;
        ((BoltShotUpdateShot *)shot)->unk_F4=-fast_atan2(vec_length_xy(velocity),velocity->unk_08);
        ((BoltShotUpdateShot *)shot)->angle=fast_atan2(*(float *)velocity,velocity->unk_04);
        mat3_from_euler_vu0(shot+0xC0,shot+0xF0);
        *(vu0_q *)&pvars->unk_00=*(vu0_q *)velocity;
        pvars->damage=damage;
        start_intensity=strip_shot_start_intensity;
        shrink_delay=strip_shot_shrink_delay;
        pvars->intensity=start_intensity;
        pvars->shrink_delay=shrink_delay;
        pvars->size_share=1.0f;
        pvars->life_timer=500;
        pvars->color0=color0;
        pvars->color1=color1;
    }
    return shot;
}
/* localdecomp:end func_L01_003CE780 */

/* localdecomp:start func_L01_003CE8A8 */
/* Qualify the regional data references and the small-data vector declaration used by this caller. */
typedef struct {
    u8 pad0[0x10];
    f32 phase;      /* 0x10 */
    u8 pad14[0xC];
    f32 intensity;  /* 0x20 */
    f32 size_share; /* 0x24 */
    s32 color0;     /* 0x28 */
    s32 color1;     /* 0x2C */
} V_003CE8A8;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 pad20[0x48];
    V_003CE8A8 *vars; /* 0x68 */
    u8 pad6C[0x54];
    vu0_v4 rot[3];  /* 0xC0 */
} M_003CE8A8;

extern vu0_v4 camera_position_003CE8A8 __attribute__((section(".sdata")));
extern s32 D_L01_001DBCA0;
extern s32 strip_shot_color_0;
__asm__(".extern D_L01_001DF250, 4");
extern s32 strip_shot_color_1;
__asm__(".extern D_L01_001DF254, 4");
extern f32 D_L01_001DF20C_003CE8A8;
__asm__(".extern D_L01_001DF20C_003CE8A8, 4");
extern f32 D_L01_001DF1FC_003CE8A8;
__asm__(".extern D_L01_001DF1FC_003CE8A8, 4");
extern f32 D_L01_001DF200_003CE8A8;
__asm__(".extern D_L01_001DF200_003CE8A8, 4");
extern f32 D_L01_001DF210_003CE8A8[2];
__asm__(".extern D_L01_001DF210_003CE8A8, 8");
extern f32 D_L01_001DF214_003CE8A8[] __attribute__((section(".sdata")));
extern f32 D_L01_001DF230_003CE8A8[2];
__asm__(".extern D_L01_001DF230_003CE8A8, 8");
extern f32 strip_shot_strip_base_uv_v[] __attribute__((section(".sdata")));
extern f32 strip_shot_strip_positions[] __attribute__((section(".sdata")));
extern f32 strip_shot_strip_positions_y[] __attribute__((section(".sdata")));
extern f32 strip_shot_strip_positions_z[] __attribute__((section(".sdata")));
extern s32 strip_shot_strip_colors[] __attribute__((section(".sdata")));
extern f32 strip_shot_strip_uvs[] __attribute__((section(".sdata")));
extern f32 strip_shot_strip_uvs_v[] __attribute__((section(".sdata")));
extern f32 strip_shot_shape_table[];

/* Draw callback of the class 0x1B62 projectile: builds its shape from triangle strips in the
   moby's frame, one four-vertex strip and then five more from a table, each drawn textured and
   again tinted with a scrolling texture. It shrinks as it nears `camera_position` (probably the
   camera). */
void strip_shot_draw(M_003CE8A8 *self) {
    extern void packet_set_gs_register(s32, unsigned long);
    extern void fx_strip_vu1_setup(void);
    extern f32 vec_distance(void *, void *);
    extern void fx_strip(s32, void *, void *, void *, s32);
    extern unsigned long fx_tex0(s32);
    vu0_v4 corner;
    vu0_v4 offset;
    V_003CE8A8 *pvars;
    s32 color0;
    s32 color1;
    s32 i;
    s32 j;
    f32 *row;
    f32 *row2;
    f32 phase;
    f32 camera_distance;
    f32 near_scale;
    f32 width;
    f32 length;
    f32 c, cy;

    pvars = self->vars;
    color0 = strip_shot_color_0;
    color1 = strip_shot_color_1;
    pvars->color0 = color0;
    pvars->color1 = color1;
    if ((u32)(color0 & 0xFF000000) > 0x80000000 || (u32)(color1 & 0xFF000000) > 0x80000000) {
        D_L01_001DBCA0 |= 1;
    }
    phase = pvars->phase + D_L01_001DF20C_003CE8A8;
    pvars->phase = phase - (f32)(s32)phase;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260);
    packet_set_gs_register(0x47, 0x513F1);
    fx_strip_vu1_setup();
    camera_distance = vec_distance(&self->pos, &camera_position_003CE8A8);
    if (camera_distance < D_L01_001DF1FC_003CE8A8) {
        near_scale = D_L01_001DF200_003CE8A8 + camera_distance / D_L01_001DF1FC_003CE8A8 * (1.0f - D_L01_001DF200_003CE8A8);
    } else {
        near_scale = 1.0f;
    }
    width = pvars->size_share * near_scale;
    length = width * pvars->intensity;
    for (i = 0; i < 4; i++) {
        vec_scale(&corner, &self->rot[0], D_L01_001DF210_003CE8A8[i + i] * length);
        vec_scale(&offset, &self->rot[1], D_L01_001DF214_003CE8A8[i + i] * width);
        vec_add_ab(&corner, &offset, &corner);
        vec_add_ab(&corner, &corner, &self->pos);
        cy = corner.y;
        c = corner.x;
        strip_shot_strip_positions[i * 3] = c;
        c = corner.z;
        strip_shot_strip_positions_y[i * 3] = cy;
        strip_shot_strip_positions_z[i * 3] = c;
        strip_shot_strip_colors[i] = -1;
        strip_shot_strip_uvs[i + i] = D_L01_001DF230_003CE8A8[i + i];
        strip_shot_strip_uvs_v[i + i] = strip_shot_strip_base_uv_v[i + i];
    }
    packet_set_gs_register(6, fx_tex0(0x3A));
    packet_set_gs_register(0x42, 0x800000006A);
    fx_strip(4, strip_shot_strip_positions, strip_shot_strip_colors, strip_shot_strip_uvs, 1);
    for (i = 0; i < 4; i++) {
        strip_shot_strip_colors[i] = pvars->color0;
        strip_shot_strip_uvs_v[i + i] += pvars->phase;
    }
    packet_set_gs_register(0x42, 0x8000000058);
    fx_strip(4, strip_shot_strip_positions, strip_shot_strip_colors, strip_shot_strip_uvs, 1);
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 4; i++) {
            row = &strip_shot_shape_table[j * 12];
            row2 = &strip_shot_shape_table[j * 12 + 2];
            vec_scale(&corner, &self->rot[0], row[i * 3] * length);
            vec_scale(&offset, &self->rot[1], row[i * 3 + 1] * width);
            vec_add_ab(&corner, &offset, &corner);
            vec_scale(&offset, &self->rot[2], row2[i * 3] * width);
            vec_add_ab(&corner, &offset, &corner);
            vec_add_ab(&corner, &corner, &self->pos);
            cy = corner.y;
            c = corner.x;
            strip_shot_strip_positions[i * 3] = c;
            c = corner.z;
            strip_shot_strip_positions_y[i * 3] = cy;
            strip_shot_strip_positions_z[i * 3] = c;
            strip_shot_strip_colors[i] = -1;
            strip_shot_strip_uvs[i + i] = D_L01_001DF230_003CE8A8[i + i];
            strip_shot_strip_uvs_v[i + i] = strip_shot_strip_base_uv_v[i + i];
        }
        packet_set_gs_register(0x42, 0x800000006A);
        fx_strip(4, strip_shot_strip_positions, strip_shot_strip_colors, strip_shot_strip_uvs, 1);
        for (i = 0; i < 4; i++) {
            strip_shot_strip_colors[i] = pvars->color1;
            strip_shot_strip_uvs_v[i + i] += pvars->phase;
        }
        packet_set_gs_register(0x42, 0x8000000058);
        fx_strip(4, strip_shot_strip_positions, strip_shot_strip_colors, strip_shot_strip_uvs, 1);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003CE8A8 */

/* localdecomp:start func_L01_003CEE90 */
extern struct Hero hero;
extern u8 cheat_big_clank[8];
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
__asm__(".extern D_001D5470, 16");
__asm__(".extern D_L01_001DF258, 4");
__asm__(".extern D_L01_001DF260, 4");
__asm__(".extern D_L01_001D6694, 4");
extern f32 wrench_blade_scale;
extern s32 wrench_blade_trail_length;
extern s32 game_mode_current;
extern void moby_sounds_stop(void *, s32);
extern s32 hero_camera_allowed(void);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_point_position(u8 *, s32, f32 *);
extern void copy_matrix_rows3(void *, void *);
extern void approach_float(void *, f32, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void wrench_blade_draw(u8 *);
extern void wrench_blade_record_trail(u8 *);

/* Update of the moby held for hero item 9, probably a blade weapon: follows the hero's hand and
   hides it when the game mode or hero state calls for it, removing it once the hand item
   changes. In hero states 0x13 and 0x14 (or with hero byte 0x121A set) it runs line tests along
   the blade and back to the previous tip position to deal the weapon's damage. */
void wrench_blade_update(struct Moby *moby) {
    BoltShotUpdateWrenchBladeVars *pvars = (BoltShotUpdateWrenchBladeVars *)*(struct Moby **)&moby->pvar;
    s32 draw_blade = 1;
    vu0_v4 points[4];
    ShotDamageRecord damage;
    struct WeaponRow *weapon_row;
    vu0_v4 *p1, *p3, *p70, *p80, *p90;
    ShotDamageRecord *damage_ptr;
    f32 damage_amount;
    s32 n2;
    vu0_v4 tip_rel;
    vu0_v4 sweep_point;
    vu0_v4 prev_rel;
    s32 i;
    u8 *prev_tip;

    if (moby->state == 0) {
        moby->update_dist = 0xFF;
        hero.unk_25E6 = 1;
        if (hero.item_slots[0].item != 9) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            if ((struct Moby *)*(WrenchBladeMoby **)&hero.pending != moby) {
                moby->state_time = 0;
            } else {
                *(WrenchBladeMoby **)&hero.pending = 0;
                moby_remove((s32)moby);
                return;
            }
        } else {
            ((u16 *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0x1A] |= 0x80;
            moby->state = 1;
            moby->mode_flags |= 0x100;
            moby->scale = ((f32 *)*(struct Moby **)&moby->pclass)[0x9] * 0.3f * wrench_blade_scale;
            pvars->unk_610 = 0x4096006B;
            pvars->unk_614 = 0x450030;
            pvars->unk_604 = 2.0f;
            pvars->unk_608 = 2.0f;
            moby->state_time = 0;
        }
    }
    if (moby->state != 1) {
        return;
    }
    if (moby->state_time < 200) {
        moby->state_time = moby->state_time + 1;
    }
    if (hero.item_slots[0].item != 9) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if ((struct Moby *)*(WrenchBladeMoby **)&hero.pending == moby) {
            *(WrenchBladeMoby **)&hero.pending = 0;
            moby_remove((s32)moby);
            return;
        }
    } else {
        if (hero.body_kind == 1 || game_mode_current == 2 || (hero.no_firing != 0 && hero.state != 0x37)) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            return;
        }
        if ((hero_camera_allowed() == 2 || hero.state == 1 || hero.state == 0x1D) && hero.item_slots[0].thrown == 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            draw_blade = 0;
        } else {
            if (hero.body_kind == 3) {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                return;
            }
            if (cheat_big_clank[9] == 0) {
                moby->collision = 0;
                moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
                ((u16 *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0x1A] &= 0xFF7F;
                if ((struct Moby *)*(WrenchBladeMoby **)&hero.pending == moby) {
                    *(WrenchBladeMoby **)&hero.pending = 0;
                    moby_remove((s32)moby);
                    return;
                }
            } else {
                ((u16 *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0x1A] |= 0x80;
                for (i = 0; i < 4; i++) {
                    if (((WrenchBladeHeroView *)&(*(struct Hero *)&hero))->ptr[0x1E00 / 4 + i] != 0) {
                        ((u16 *)((WrenchBladeHeroView *)&(*(struct Hero *)&hero))->ptr[0x1E00 / 4 + i])[0x1A] |= 0x80;
                    }
                }
                moby->mode_flags &= 0xFFBE;
                moby->mode_flags |= ((u16 *)*(struct Moby **)&moby->pclass)[0x22] & 0x1000;
                moby->collision = ((s32 *)*(struct Moby **)&moby->pclass)[0x4];
            }
        }
    }
    if (pvars->unk_620 < 6) {
        pvars->unk_620 = pvars->unk_620 + 1;
    }
    if (hero.item_slots[0].item == 9) {
        *(vu0_q *)&moby->position.x = ((vu0_q *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0x1];
        *(vu0_q *)&moby->matrix[0].x = ((vu0_q *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0xC];
        *(vu0_q *)&moby->matrix[1].x = ((vu0_q *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0xD];
        *(vu0_q *)&moby->matrix[2].x = ((vu0_q *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0xE];
        *(vu0_q *)&moby->rotation.x = ((vu0_q *)*(WrenchBladeMoby **)&hero.item_slots[0].moby)[0xF];
        mat3_normalize_columns(&*(u8 *)&moby->matrix[0].x);
        refresh_moby_spatial_bounds_from_basis(moby);
    } else {
        moby_joint_matrix(*(WrenchBladeMoby **)&hero.body_moby, 0, points);
        *(vu0_q *)&moby->position.x = *(vu0_q *)&points[3];
        copy_matrix_rows3(&*(u8 *)&moby->matrix[0].x, points);
        mat3_normalize_columns(&*(u8 *)&moby->matrix[0].x);
        refresh_moby_spatial_bounds_from_basis(moby);
    }
    if ((hero.state - 0x13 < 2U || hero.item_slots[0].thrown != 0) && moby->state_time >= 9) {
        approach_float(&pvars->unk_604, 3.5f, 0.120000005f);
        approach_float(&pvars->unk_608, 1.5f, 0.120000005f);
        moby_point_position((u8 *)moby, 2, (f32 *)&points[0]);
        p1 = &points[1];
        moby_point_position((u8 *)moby, 3, (f32 *)p1);
        vec_sub_ba(&points[2], &points[0], &points[1]);
        vec_set_length((f32 *)&points[2], &points[2], pvars->unk_608);
        vec_add_ba(&points[1], &points[2], &points[0]);
        p3 = &points[3];
        n2 = wrench_blade_trail_length - 2;
        prev_tip = (u8 *)(((pvars->unk_60C + n2) % wrench_blade_trail_length) * 16) + (s32)pvars;
        vec_sub_ab(&points[3], &((u8 *)pvars)[pvars->unk_60C * 16], prev_tip);
        vec_set_length((f32 *)p3, p3, 2.5f);
        points[3].z = 1.0f;
        points[3].w = 5627.9248f;
        weapon_row = &weapon_table_l01[item_weapon_rows[9]];
        damage_amount = weapon_row->damage;
        if (hero.state == 0x14) {
            damage_amount = weapon_row->damage_more[0];
        }
        damage_ptr = &damage;
        damage_info_fill(damage_ptr, (struct Moby *)moby, 0x10000, damage_amount, (f32 *)p3);
        damage.unk_19 = 1;
        damage.attacker_class = moby->oclass;
        damage.unk_18 = 0;
        coll_line((int)&points[0], p1, 9, (struct Moby *)moby, damage_ptr);
        p80 = &sweep_point;
        p90 = &prev_rel;
        p70 = &tip_rel;
        vec_sub_ba(&prev_rel, prev_tip, &*(u8 *)&hero.pos.x);
        vec_sub_ba(&tip_rel, &points[1], &*(u8 *)&hero.pos.x);
        dir_turn_towards(p80, p90, p70, 0, 0.2f);
        vec_add_ab(&sweep_point, &sweep_point, &*(u8 *)&hero.pos.x);
        coll_line((int)&points[0], p80, 9, (u8 *)hero.body_moby, damage_ptr);
        dir_turn_towards(p80, p90, p70, 0, 0.4f);
        vec_add_ab(&sweep_point, &sweep_point, &*(u8 *)&hero.pos.x);
        coll_line((int)&points[0], p80, 9, (u8 *)hero.body_moby, damage_ptr);
        dir_turn_towards(p80, p90, p70, 0, 0.6f);
        vec_add_ab(&sweep_point, &sweep_point, &*(u8 *)&hero.pos.x);
        coll_line((int)&points[0], p80, 9, (u8 *)hero.body_moby, damage_ptr);
        dir_turn_towards(p80, p90, p70, 0, 0.8f);
        vec_add_ba(&sweep_point, &sweep_point, &*(u8 *)&hero.pos.x);
        coll_line((int)&points[0], p80, 9, (u8 *)hero.body_moby, damage_ptr);
        coll_line((int)&points[0], prev_tip, 9, (u8 *)hero.body_moby, damage_ptr);
    } else {
        approach_float(&pvars->unk_604, 1.75f, 0.120000005f);
        approach_float(&pvars->unk_608, 2.0f, 0.120000005f);
    }
    if (hero.item_slots[0].item == 9 && draw_blade != 0) {
        draw_callback2_add(wrench_blade_draw, moby);
    }
    wrench_blade_record_trail((u8 *)moby);
}
/* localdecomp:end func_L01_003CEE90 */

/* localdecomp:start func_L01_003CF5E0 */
extern void moby_point_position_003CF5E0(s32, s32, u8 *);
extern void moby_joint_matrix_003CF5E0(void *, s32, void *);
extern void vec_set_length_003CF5E0(void *, void *, f32);
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void fx_trail(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L01_001DF25C_003CF5E0, 4");
__asm__(".extern D_L01_001DF260_003CF5E0, 4");
extern const u32 D_L01_001DF25C_003CF5E0;
extern s32 wrench_blade_trail_length_003CF5E0;

/* Draw callback of the hero item 9 moby: takes four points of the model, stretches the two pairs
   by the lengths in the pvars, draws a thin and a wide beam along each pair and then the trail
   ribbon from the stored tip positions. */
void wrench_blade_draw(u8 *moby) {
    struct WrenchBladeVars *pvars = *(u8 **)&((struct Moby *)moby)->pvar;
    f32 point0[4] __attribute__((aligned(16)));
    f32 point2[4] __attribute__((aligned(16)));
    f32 point1[4] __attribute__((aligned(16)));
    f32 point3[4] __attribute__((aligned(16)));
    f32 span0[4] __attribute__((aligned(16)));
    f32 span1[4] __attribute__((aligned(16)));
    f32 joint_matrix[16] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 phase;
    u8 *q;

    phase = pvars->phase - 0.1f;
    pvars->phase = phase;
    if (phase <= -8.0f) {
        pvars->phase = phase + 8.0f;
    }
    moby_point_position_003CF5E0((s32)moby, 0, (u8 *)point0);
    moby_point_position_003CF5E0((s32)moby, 2, (u8 *)point2);
    moby_point_position_003CF5E0((s32)moby, 1, (u8 *)point1);
    moby_point_position_003CF5E0((s32)moby, 3, (u8 *)point3);
    vec_sub_ba(span0, point0, point1);
    vec_set_length_003CF5E0(span0, span0, pvars->unk_608);
    vec_add_ba(point1, span0, point0);
    vec_sub_ba(span1, point2, point3);
    vec_set_length_003CF5E0(span1, span1, pvars->unk_604);
    vec_add_ab(point3, span1, point2);
    moby_joint_matrix_003CF5E0(moby, 1, joint_matrix);
    *(vu0_q *)w = *(vu0_q *)joint_matrix;
    vec_set_length_003CF5E0(w, w, -2.75f);
    *(vu0_q *)&pvars->unk_410 = *(vu0_q *)w;
    pvars->unk_410.w = 1.0f;
    *(vu0_q *)w = *(vu0_q *)joint_matrix;
    vec_set_length_003CF5E0(w, w, 0.75f);
    *(vu0_q *)&pvars->unk_400 = *(vu0_q *)w;
    pvars->unk_400.w = 1.0f;
    q = &pvars->unk_400;
    fx_beam(point0, point1, D_L01_001DF25C_003CF5E0, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, pvars->phase);
    fx_beam(point2, point3, D_L01_001DF25C_003CF5E0, 1, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0x6FFFFFFF, 0.035f, 0.45f, pvars->phase);
    fx_beam(point0, point1, D_L01_001DF25C_003CF5E0, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, pvars->phase);
    fx_beam(point2, point3, D_L01_001DF25C_003CF5E0, 1, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0x7F96006B, 0.08f, 0.75f, pvars->phase);
    fx_trail(q, wrench_blade_trail_length_003CF5E0, pvars, pvars->rotations, pvars->unk_60C, pvars->steps, pvars->color0, pvars->color1, pvars->tex, 5);
}
/* localdecomp:end func_L01_003CF5E0 */

/* localdecomp:start func_L01_003CF918 */
extern void dir_turn_towards_003CF918(void *, void *, void *, s32, f32);
extern void matrix_from_angles_xyz(void *, void *);
__asm__(".extern D_L01_001DF260_003CF918, 4");
extern s32 wrench_blade_trail_length_003CF918;
extern u8 hero_position[];

/* Records the blade tip (model point 2 extended away from point 3) in the trail ring buffer in
   the pvars. Once two points exist it also inserts a point between the previous and new ones,
   turned around the hero's position so the trail follows an arc. */
void wrench_blade_record_trail(u8 *moby) {
    vu0_v4 tip;
    vu0_v4 mtx[4];
    vu0_v4 point2;
    vu0_v4 span;
    vu0_v4 zero;
    vu0_v4 tip_rel;
    vu0_v4 prev_rel;
    vu0_v4 mid_rel;
    struct WrenchBladeVars *pvars = *(u8 **)&((struct Moby *)moby)->pvar;

    pvars->color0 = 0.0f;
    moby_point_position(moby, 3, (f32 *)&tip);
    moby_joint_matrix(moby, 3, mtx);
    moby_point_position(moby, 2, (f32 *)&point2);
    vec_sub_ba(&span, &point2, &tip);
    vec_set_length((f32 *)&span, &span, pvars->unk_604);
    vec_add_ab(&tip, &span, &point2);
    if (pvars->color0 == 0.0f) {
        s32 n = wrench_blade_trail_length_003CF918;
        pvars->unk_60C = (pvars->unk_60C + 1) % n;
        if (pvars->steps < n) {
            pvars->steps = pvars->steps + 1;
        }
    }
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.w = 0.0f;
    if (pvars->unk_620 >= 2) {
        s32 n = wrench_blade_trail_length_003CF918;
        s32 i = (pvars->unk_60C - 1 + n) % n;
        vec_sub_ab(&tip_rel, &tip, hero_position);
        vec_sub_ba(&prev_rel, (u8 *)pvars + i * 16, hero_position);
        dir_turn_towards_003CF918(&mid_rel, &prev_rel, &tip_rel, 0, 0.5f);
        matrix_from_angles_xyz((u8 *)pvars->rotations + pvars->unk_60C * 16, &zero);
        vec_add_ba((u8 *)pvars + pvars->unk_60C * 16, &mid_rel, hero_position);
        pvars->unk_60C = (pvars->unk_60C + 1) % wrench_blade_trail_length_003CF918;
    }
    matrix_from_angles_xyz((u8 *)pvars->rotations + pvars->unk_60C * 16, &zero);
    ((vu0_q *)pvars)[pvars->unk_60C] = *(vu0_q *)&tip;
}
/* localdecomp:end func_L01_003CF918 */
