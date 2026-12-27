#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/collision_types.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L40_0042CE98 */


typedef struct ShockBoltVarsLocal {
    f32 angle;
    f32 angle2;
    f32 angle3;
    f32 damage;
    s32 unk_10;
    f32 unk_14;
    u8 pad18[0x1C - 0x18];
    s32 flags;
    u8 pad20[0x30 - 0x20];
    vu0_v4 target;
} ShockBoltVars;


extern s32 shock_bolt_lifetime;
__asm__(".extern D_L40_00247920, 4");
extern s16 D_L40_002499C0[] __attribute__((section(".sdata")));
extern s16 D_L40_002499D0[] __attribute__((section(".sdata")));

extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle_mp(void);

/* L40_003F4638.c declares it void (void *, void *, s32, void *, s32, f32); retail returns the moby */
/*
 * Spawns a Shock Droid's bolt moby (class 0x1B3A) at position, owned by the shooter, aimed at
 * target_pos: it lives (`shock_bolt_lifetime` x 5/6 PAL-scaled) frames, gets random spin angles, a
 * damage value and flags, and resets the three light slots D_L40_002499C0. Declared void
 * elsewhere; retail returns the new moby.
 * @return the bolt moby, or 0.
 */
void *shock_bolt_spawn(void *position, void *shooter, s32 unused, void *target_pos, s32 flags, f32 damage) {
    struct Moby *bolt;
    ShockBoltVars *bolt_vars;
    s32 n;
    s32 i;
    u16 dist;

    bolt = (struct Moby *)moby_spawn(0x1B3A, 0x80);
    if (bolt != 0) {
        bolt->update_dist = 0xFF;
        dist = 0xFF;
        bolt->in_view = 1;
        *(u16 *)&bolt->draw_dist = dist;
        bolt->state = 0;
        *(void **)&bolt->parent = shooter;
        bolt_vars = *(struct ShockBoltVarsLocal **)&bolt->pvar;
        *(vu0_q *)&bolt_vars->target = *(vu0_q *)target_pos;
        *(vu0_q *)&bolt->position = *(vu0_q *)position;
        n = (shock_bolt_lifetime * 5 + 2) / 6;
        bolt_vars->flags = flags;
        bolt_vars->unk_10 = n;
        bolt_vars->unk_14 = 1.0f / n;
        bolt->rotation.x = rand_angle_mp();
        bolt->rotation.y = rand_angle_mp();
        bolt->rotation.z = rand_angle_mp();
        bolt_vars->angle = rand_angle_mp();
        bolt_vars->angle2 = rand_angle_mp();
        bolt_vars->angle3 = rand_angle_mp();
        *(void **)&bolt->parent = shooter;
        bolt_vars->damage = damage;
        for (i = 0; i < 3; i++) {
            D_L40_002499C0[i] = -1;
            D_L40_002499D0[i] = 0x18;
        }
        bolt->state = 0;
    }
    return bolt;
}
/* localdecomp:end func_L40_0042CE98 */

/* localdecomp:start func_L40_0042D000 */
#include "vu0.h"

typedef struct {
    vu0_q unk_00, v1, v2;
} Ray;

extern vu0_v4 shock_bolt_muzzle_offset __attribute__((section(".sdata")));
__asm__(".extern D_L40_00247930, 8");
extern f32 shock_bolt_bend_depth;
__asm__(".extern D_L40_00247924, 4");
__asm__(".extern D_L40_00247920, 4");
extern LineHit coll_hit_moby;
extern u8 ranger_debris_pieces[] __attribute__((section(".sdata")));
extern u8 *particle_texture_table[];

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_point_position(void *, s32, void *);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_mp(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void shock_bolt_impact_effects(void *, s32, s32);
extern f32 vec_length(void *);
extern s32 point_light_add_mp(void *, f32, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern void light_remove(s32);
extern void moby_remove(void *);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern void lightning_bolt_strands_update(void *);
extern void draw_callback_add(void *, void *);
extern void shock_bolt_draw_callback(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s32 unk_98;
} ShockBoltSpawnData;


/*
 * Update of the Shock Droid bolt: it starts at the shooter's muzzle point (joint 3, plus an offset
 * in the shooter's matrix) and bends a curved path to the target (pVar +0x30). State 0 line-tests
 * the shot (coll_line); a hit queues a ball of damage (`ball_damage_pushed`, radius 1.5, the
 * damage float) and bursts sparks (shock_bolt_impact_effects), then it sets a light and goes to
 * state 1, which burns off flame particles, queues the glow draw (shock_bolt_draw_callback) and
 * ends after its timer. It is removed outside the 2..1021 map box.
 * @param bolt the bolt moby.
 */
void shock_bolt_update(struct Moby *bolt)
{
    vu0_v4 delta;
    Ray ray;
    vu0_v4 dir;
    vu0_v4 hit_point;
    struct ShockBoltVars *bolt_vars = bolt->pvar;
    f32 angle;
    f32 size;
    struct Particle *particle;
    s32 i;

    vec_rotate_by_matrix(&delta, &shock_bolt_muzzle_offset, bolt->parent->matrix);
    moby_point_position(bolt->parent, 3, &bolt->position);
    vec_add_ba(&bolt->position, &bolt->position, &delta);
    ray.unk_00 = *(vu0_q *)&bolt->position;
    gravity_up_at_mp(&bolt->position, &ray.v1, 1);
    ray.v2 = *(vu0_q *)&bolt->position;
    vec_sub_ba(&dir, &bolt_vars->unk_30, &bolt->position);
    vec_set_length(&dir, &dir, 1.0f);
    if (fast_atan2(bolt_vars->unk_30.x - bolt->position.x,
                      bolt_vars->unk_30.y - bolt->position.y) < 1.5707964f) {
        angle = rand_range_mp(0.0f, -0.7853982f);
    } else {
        angle = rand_range_mp(0.0f, 0.7853982f);
    }
    *(vu0_q *)&bolt_vars->unk_40 = *(vu0_q *)&bolt->position;
    bolt_vars->unk_40.z -= shock_bolt_bend_depth;
    vec_sub_ba(&bolt_vars->unk_40, &bolt_vars->unk_40, &bolt->position);
    vec_rotate_axis(&bolt_vars->unk_40, &bolt_vars->unk_40, &dir, angle);
    vec_add_ab(&bolt_vars->unk_40, &bolt->position, &bolt_vars->unk_40);

    switch (bolt->state) {
    case 0:
        if (coll_line(&bolt->position, &bolt_vars->unk_30, 0, bolt->parent, 0) != 0) {
            *(vu0_q *)&hit_point = *(vu0_q *)&coll_hit_moby.point;
            ball_damage_pushed(bolt, 1.5f, &hit_point, 0x210001, bolt_vars->damage, 1.0f, 1, 1, 0);
            if (coll_hit_moby.moby == 0) {
                shock_bolt_impact_effects(&hit_point, 0xF, 0);
            } else if (((ShockBoltSpawnData *)(coll_hit_moby.moby))->unk_98 != 0) {
                shock_bolt_impact_effects(&hit_point, 0xA, 0);
            }
            bolt->state = 1;
            bolt_vars->timer = (shock_bolt_lifetime * 5 + 2) / 6;
        } else {
            bolt->state = 1;
            bolt_vars->timer = (shock_bolt_lifetime * 5 + 2) / 6;
        }
        vec_sub_ba(&hit_point, &bolt_vars->unk_30, &bolt->position);
        vec_set_length(&hit_point, &hit_point, vec_length(&hit_point) * 0.5f);
        vec_add_ba(&hit_point, &bolt->position, &hit_point);
        bolt_vars->slot = point_light_add_mp(&hit_point, 10.0f, 0.0f, 0.1f, 0.1f, 1.0f);
        break;
    case 1:
        if (timer_tick(&bolt_vars->timer) != 0) {
            if (bolt_vars->slot != -1) {
                light_remove(bolt_vars->slot);
            }
            moby_remove(bolt);
            return;
        }
        for (i = 9; i >= 0; i--) {
            size = rand_range_mp(0.25f, 0.4f) * 210000.0f;
            particle = particle_spawn_flame(&bolt->position, ranger_debris_pieces, 2, 0x804020, 2, 0x7F, 0x10, size, size, 0, 0.0f);
            if (particle != 0) {
                particle->texture = particle_texture_table[25][0];
            }
            particle = particle_spawn_flame(&bolt->position, ranger_debris_pieces, 2, 0xFF8040, -1, 0x7F, 0x10, size, size, 0, 0.0f);
            if (particle != 0) {
                particle->texture = particle_texture_table[25][0];
            }
        }
        lightning_bolt_strands_update(bolt);
        draw_callback_add(shock_bolt_draw_callback, bolt);
        break;
    }
    if (bolt->position.x < 2.0f || 1021.0f < bolt->position.x ||
        bolt->position.y < 2.0f || 1021.0f < bolt->position.y ||
        bolt->position.z < 2.0f || 1021.0f < bolt->position.z) {
        moby_remove(bolt);
    }
}
/* localdecomp:end func_L40_0042D000 */
