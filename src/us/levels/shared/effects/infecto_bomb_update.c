#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_0038E3A0 */


extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern u8 *hero_moby[];
extern vu0_q coll_hit_point_us_l01[];
extern u8 zero_vector_us_l01[8];
__asm__(".extern D_L01_001DE020, 4");
__asm__(".extern D_L01_001DE024, 4");
extern f32 D_L01_001DE020 __attribute__((section(".sdata")));
extern f32 D_L01_001DE024 __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} InfectoBombUpdateInfo;

/* Update of the Infecto-Bomb's blob: it falls under gravity, leaves a particle trail and collides
   along its path, snapping onto a mobile target it hits. In state 2 it releases gas and the burst
   moby and is deleted; it is also deleted outside the level bounds. */
void infecto_bomb_update_us(struct Moby *obj) {
    extern void blob_shadow_add(void *, f32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void infecto_bomb_particles_us(struct Moby *);
    extern s32 rand_below_us(s32);
    extern void gravity_up(void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void infecto_bomb_ground_gas(vu0_v4 *);
    extern void gravity_direction_us(void *, void *, s32);
    extern void carry_vector_if_platform(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_gravity(void *, void *, f32);
    extern s32 shot_bounce_resolve(CollSweepMove *, s32);
    extern u8 *moby_damage_record_us(void *);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern f32 rand_angle_us(void);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern u8 *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern struct Moby *infecto_burst_spawn_us(vu0_q *, vu0_q *);
    extern void projectile_curve_release(s32);
    extern void moby_remove_us(struct Moby *);
    extern f32 angle_add_us(f32, f32);
    vu0_v4 old;
    s32 options[2];
    vu0_v4 direction;
    CollSweepMove move;
    vu0_v4 point, normal, offset;
    struct InfectoBombVars *vars = obj->pvar;
    blob_shadow_add(obj, 1.0f);
    if (hero_ground_carry_check()) vec_copy_unless_flag(&obj->position, &obj->position);
    switch (obj->state) {
    case 0:
        obj->state = 1;
    case 1:
        infecto_bomb_particles_us(obj);
        if (!level_custom_gravity_us && !hero_ground_carry_check() && rand_below_us(2)) {
            gravity_up(&obj->position, &direction);
            vec_set_length_us(&direction, &direction, -5.0f);
            vec_add_ba(&direction, (&obj->position), &direction);
            if (coll_line_us(&obj->position, &direction, 0, hero_moby[0], 0)) infecto_bomb_ground_gas((vu0_v4 *)coll_hit_point_us_l01);
        }
        old = obj->position;
        gravity_direction_us(&old, &direction, 1);
        vec_add_ab((&obj->position), (&obj->position), vars);
        vec_copy_unless_flag(&obj->position, &obj->position);
        carry_vector_if_platform(vars, vars);
        projectile_curve_update(vars->unk_34, vars, 0);
        projectile_gravity(&obj->position, vars, 0.00333333341f);
        options[0] = 0;
        options[1] = 0xCE3;
        move.start = *(vu0_q *)&old;
        move.end = *(vu0_q *)&obj->position;
        move.velocity = *(vu0_q *)&vars->velocity;
        move.hit = obj;
        move.options = options;
        move.mode = 2;
        move.radius = 0.25f;
        move.factor0 = D_L01_001DE020;
        move.factor1 = D_L01_001DE024;
        move.flags = 0;
        move.unknown = 0;
        move.unk_58 = 0;
        if (shot_bounce_resolve(&move, -1) == 2) obj->state = 2;
        *(vu0_q *)&obj->position = move.end;
        *(vu0_q *)&vars->velocity = move.velocity;
        *(vu0_q *)&vars->unk_20 = move.start;
        if (move.hit && ((*(u8 **)&((struct Moby *)move.hit)->pclass)[0x46] == 5 ||
            (*(u8 **)&((struct Moby *)move.hit)->pclass)[0x46] == 9 || (((struct Moby *)move.hit)->mode_flags & 0x4000))) {
            InfectoBombUpdateInfo *info = moby_damage_record_us(move.hit);
            gravity_up(move.hit + 0x10, &normal);
            point = obj->position;
            if (info) {
                vec_scale_us((f32 *)&offset, (f32 *)&normal, info->unk_10);
                vec_add_ab(&point, &point, &offset);
            }
            vec_scale_us((f32 *)&normal, (f32 *)&normal, -3.0f);
            obj->state = 2;
            vec_add_ab(&normal, &normal, &point);
            *(vu0_q *)&obj->position = coll_hit_point_us_l01[0];
            *(vu0_q *)&vars->unk_20 = coll_hit_point_us_l01[2];
            vec_set_length_us(&vars->unk_20, &vars->unk_20, 1.0f);
            if (coll_line_us(&point, &normal, 6, move.hit, 0)) {
                *(vu0_q *)&obj->position = coll_hit_point_us_l01[0];
                *(vu0_q *)&vars->unk_20 = coll_hit_point_us_l01[2];
                vec_set_length_us(&vars->unk_20, &vars->unk_20, 1.0f);
            }
        }
        break;
    case 2:
        moby_play_sound_us(0, 0, obj);
        if (!level_custom_gravity_us && !hero_ground_carry_check()) {
            s32 i;
            for (i = 0; i < 1; i++) {
                f32 angle = rand_angle_us();
                f32 radius = rand_range_us(0, 0.6f);
                f32 size = rand_range_us(0, 1.5f);
                f32 lifetime = rand_range_us(1.5f, 5.5f);
                s32 alpha = rand_int_us(100, 160);
                direction.x = fast_cos_us(angle) * radius;
                direction.y = fast_sin_us(angle) * radius;
                direction.z = 0;
                vec_add_ba(&direction, &direction, (&obj->position));
                particle_spawn_gas_cloud(&direction, 0x30305020, 0x182810, size, lifetime, alpha);
                }
        }
        {
            struct Moby *burst = infecto_burst_spawn_us(&obj->position, (vu0_q *)zero_vector_us_l01);
            burst->parent = vars->parent;
        }
        projectile_curve_release(vars->unk_34);
        moby_remove_us(obj);
        return;
    }
    obj->rotation.x = angle_add_us(obj->rotation.x, vars->angle);
    obj->rotation.y = angle_add_us(obj->rotation.y, vars->angle2);
    blob_shadow_add(obj, 0.2f);
    if (obj->position.x < 2.0f || obj->position.x > 1021.0f ||
        obj->position.y < 2.0f || obj->position.y > 1021.0f ||
        obj->position.z < 2.0f || obj->position.z > 1021.0f) {
        projectile_curve_release(vars->unk_34);
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L01_0038E3A0 */
