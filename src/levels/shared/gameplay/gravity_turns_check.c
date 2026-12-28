#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/gameplay/gravity_turns_check.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/sound.h"
#include "structs/globals_enemies.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/gameplay_types.h"
#include "structs/globals_camera.h"
#include "structs/pad.h"
#include "structs/globals_network.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef struct {
    /* 0x00 */ u8 pad[0x6C];
    /* 0x6C */ f32 scale;
    /* 0x70 */ u8 pad70[0x80];
} Row;

/* localdecomp:start func_L01_003D9510 */
extern s32 gravity_cylinder_mode;
extern s16 hero_on_gravity_boots[];

/* Returns 1 while gravity can point away from straight down, probably: the cylinder gravity mode
   (`gravity_cylinder_mode`) is set or the hero halfword at `hero_on_gravity_boots` is non-zero (probably gravity
   boots). The spherical mode is checked separately by `sphere_gravity_mode`. */
s32 gravity_turns_check(void) {
    s32 turned = 0;
    if (gravity_cylinder_mode != 0 || hero_on_gravity_boots[0] != 0) {
        turned = 1;
    }
    return turned;
}
/* localdecomp:end func_L01_003D9510 */

/* localdecomp:start func_L01_003D9540 */
extern s32 level_custom_gravity_003D9540;
/* Returns `level_custom_gravity`, the flag for a level with spherical gravity. */
s32 sphere_gravity_mode(void) {
    return level_custom_gravity_003D9540;
}
/* localdecomp:end func_L01_003D9540 */

/* localdecomp:start func_L01_003D9548 */
typedef struct BlitzerDuckMoby BlitzerDuckMoby;


struct BlitzerDuckMoby {
    u8 pad0[0x10];
    vu0_v4 pos;                     /* 0x10 */
    u8 state;                       /* 0x20 */
    u8 pad21[3];
    GravityTurnsCheckClass *cls;            /* 0x24 */
    u8 pad28[0x34 - 0x28];
    u16 flags;                      /* 0x34 */
    u8 pad36[0x42 - 0x36];
    u8 anim_state;                  /* 0x42 */
    u8 anim;                        /* 0x43 */
    u8 pad44[0x68 - 0x44];
    struct BlitzerDuckVarsLocal *vars;     /* 0x68 */
    u8 pad6C[0x98 - 0x6C];
    s32 collision;                        /* 0x98 */
    u8 pad9C[0xC0 - 0x9C];
    vu0_q m[3];                    /* 0xC0 */
    u8 padF0[8];
    f32 rot;                        /* 0xF8 */
};

typedef struct BlitzerDuckVarsLocal {
    u8 pad0[0x14];
    f32 speed;                      /* 0x14 */
    BlitzerDuckMoby *look_target;     /* 0x18 */
    f32 turn_velocity;              /* 0x1C */
    u8 pad20[0x28 - 0x20];
    BlitzerDuckMoby *target;          /* 0x28 */
    u8 pad2C[0x3C - 0x2C];
    s32 peck_count;                      /* 0x3C */
    u8 pad40[0x48 - 0x40];
    s32 uses_hero_basis;            /* 0x48 */
    s32 sound;                      /* 0x4C */
} BlitzerDuckVars;


extern struct Hero hero_003D9548;
extern f32 hero_position[];
extern s32 hero_moby[];
extern u8 item_weapon_rows[];
/* a weapon row (include/structs/weapon.h, struct WeaponRow): 0xF0 bytes, damage at 0x6C */
typedef struct {
    u8 pad0[0x6C];
    f32 damage;                     /* 0x6C */
    u8 pad70[0xF0 - 0x70];
} Row_003D9548;

extern Row_003D9548 weapon_table_l01_003D9548[];
extern vu0_v4 hero_duck_point __attribute__((section(".sdata")));
extern u8 blitzer_duck_swarm_timer[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E2420, 16");
__asm__(".extern D_L01_001E2430, 16");

/* the 8-byte stub at 0x3D9540 in level 01; other levels call another copy of it (`level_custom_gravity_get` in level 02) */
extern s32 sphere_gravity_mode_003D9548(void);
extern s32 gravity_turns_check(void);
extern s32 qwack_duck_v5_tick(void *);
extern void duck_v5_update(u8 *);
extern void qwack_duck_v5_glow_draw(void *);
extern s32 timer_tick(void *);
/* the file declares `moby_set_state` with void * and with u8 * (in other functions): an alias of its own */
extern void moby_set_state_003D9548(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern struct DamageRecord *moby_damage_record_003D9548(void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void vec_spring(void *, void *, void *, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern BlitzerDuckMoby *target_search_level(void *, f32, f32, f32, f32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 rand_range(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
/* declared as `ryno_sun_update` (waiting to land in this file) declares it: the callback takes the moby */
extern void draw_callback2_add(void (*)(u8 *), void *);


/* moves pos toward target through vel, the same acceleration on both axes */
static __inline__ void move_003D9548(vu0_v4 *pos, vu0_v4 *target, f32 *vel, f32 acc, f32 max) {
    vec_spring(pos, target, vel, acc, acc, max);
}

/* Update of the Qwack-O-Blitzer's duck. It attacks its target (state 2), pecking within 0.75
   units and then picking the next one; flies to the rally point at `hero_duck_point` (state 3); and
   hovers around there (state 4). Under turned or spherical gravity it takes over the hero moby's
   orientation. */
void blitzer_duck_update(struct Moby *duck) {
    BlitzerDuckVars *vars = duck->pvar;
    vu0_v4 a, b, c;
    f32 distance_or_angle;                          /* the distance, then the turn angle */
    f32 hero_distance;
    f32 saved;                      /* the distance in state 2, the old speed in state 4 */
    f32 saved2;
    struct Moby *enemy_data;
    struct Moby *target;
    struct Moby *next_target;
    struct Moby *look_target;

    if (qwack_duck_v5_tick(duck) != 0) {
        return;
    }

    switch (duck->state) {
    case 0:
        if (timer_tick(blitzer_duck_swarm_timer) == 0) {
            duck_v5_update((u8 *)duck);
        } else {
            moby_set_state_003D9548(duck, 3, -1);
            if (duck->cur_seq != 2) {
                moby_anim_blend(duck, 2, 0, 0);
            }
        }
        break;
    case 1:
        break;
    case 2:
        duck->collision = 0;
        if (sphere_gravity_mode_003D9548() || ((s32 (*)(void *))gravity_turns_check)(duck)) {
            vars->uses_hero_basis = 1;
            duck->mode_flags |= 0x100;
            *(vu0_q *)&duck->matrix[0] = *(vu0_q *)&hero_003D9548.body_moby->matrix[0];
            *(vu0_q *)&duck->matrix[1] = *(vu0_q *)&hero_003D9548.body_moby->matrix[1];
            *(vu0_q *)&duck->matrix[2] = *(vu0_q *)&hero_003D9548.body_moby->matrix[2];
        }
        target = vars->target;
        if (target != 0 && target->state != 0xFE && target->state != 0xFD) {
            a = target->position;
            enemy_data = moby_damage_record_003D9548(vars->target);
            if (enemy_data != 0) {
                vec_scale(&a, vars->target->m + 2, enemy_data->position.x);
                vec_add_ab(&a, &a, &vars->target->pos);
            }
            distance_or_angle = vec_distance_squared(&a, &duck->position);
            move_003D9548(&duck->position, &a, &vars->speed, 0.00160000008f, 0.26000002f);
            saved = distance_or_angle;
            if (!(sphere_gravity_mode_003D9548() || ((s32 (*)(void *))gravity_turns_check)(duck))) {
                f32 *rot = &duck->rotation.z;
                distance_or_angle = fast_atan2(a.x - duck->position.x, a.y - duck->position.y);
                angle_approach(rot, distance_or_angle, &vars->turn_velocity, 0.0062831854f, 0.0062831854f, 0.31415927f, 0);
            }
            if (saved < 0.75f) {
                if (vars->sound == 0) {
                    vars->sound = 8;
                    moby_play_sound(3, 0, duck);
                }
                vars->peck_count++;
                ball_damage_pushed(duck, &duck->position, 0x110000, 2.0f, (weapon_table_l01_003D9548 + item_weapon_rows[0x8F])->damage * 0.2f, 1.0f, 0, 1, 0);
                b = duck->position;
                next_target = target_search_level(&b, 1.0471976f, 30.0f, -1.0f, -1.0f, 0);
                vars->target = next_target;
                if (next_target != 0 && !(next_target->mode_flags & 2) && next_target->state != 0xFE && next_target->state != 0xFD && next_target->pclass != 0 && next_target->pclass->kind == 5) {
                    b = next_target->position;
                    enemy_data = moby_damage_record_003D9548(vars->target);
                    if (enemy_data != 0) {
                        vec_scale(&b, vars->target->m + 2, enemy_data->position.x);
                        vec_add_ab(&b, &b, &vars->target->pos);
                    }
                    if (coll_line(&duck->position, &b, 2, duck, 0) != 0) {
                        vars->target = 0;
                        moby_set_state_003D9548(duck, 3, -1);
                        if (duck->cur_seq != 3) {
                            moby_anim_blend(duck, 3, 0, 0);
                        }
                    }
                } else {
                    vars->target = 0;
                }
            }
        } else {
            vars->target = 0;
            moby_set_state_003D9548(duck, 3, -1);
            if (duck->cur_seq != 3) {
                moby_anim_blend(duck, 3, 0, 0);
            }
        }
        break;
    case 3:
        if (sphere_gravity_mode_003D9548() || ((s32 (*)(void *))gravity_turns_check)(duck)) {
            vars->uses_hero_basis = 1;
            duck->mode_flags |= 0x100;
            *(vu0_q *)&duck->matrix[0] = *(vu0_q *)&hero_003D9548.body_moby->matrix[0];
            *(vu0_q *)&duck->matrix[1] = *(vu0_q *)&hero_003D9548.body_moby->matrix[1];
            *(vu0_q *)&duck->matrix[2] = *(vu0_q *)&hero_003D9548.body_moby->matrix[2];
        }
        duck->collision = 0;
        vec_spring(&duck->position, &hero_duck_point, &vars->speed,
                          rand_range(3.0f, 4.0f) * 0.000400000019f,
                          rand_range(2.0f, 3.0f) * 0.000400000019f,
                          rand_range(6.0f, 8.0f) * 0.020000001415610313f);
        if (!(sphere_gravity_mode_003D9548() || ((s32 (*)(void *))gravity_turns_check)(duck))) {
            angle_approach(&duck->rotation.z, fast_atan2(hero_003D9548.pos.x - duck->position.x, hero_003D9548.pos.y - duck->position.y), &vars->turn_velocity, 0.012566371f, 0.012566371f, 0.62831855f, 0);
        }
        {
            f32 t3 = moby_anim_frame_number(duck);
            if (duck->prev_seq == 2 && t3 >= 9.0f && duck->cur_seq != 3) {
                moby_anim_blend(duck, 3, 0, 0);
            }
        }
        if (vec_distance_xy(&duck->position, &hero_duck_point) < 0.5f) {
            moby_set_state_003D9548(duck, 4, -1);
            if (duck->cur_seq != 3) {
                moby_anim_blend(duck, 3, 0, 0);
            }
        }
        break;
    case 4:
        if (sphere_gravity_mode_003D9548() || ((s32 (*)(void *))gravity_turns_check)(duck)) {
            vars->uses_hero_basis = 1;
            duck->mode_flags |= 0x100;
            *(vu0_q *)&duck->matrix[0] = *(vu0_q *)&hero_003D9548.body_moby->matrix[0];
            *(vu0_q *)&duck->matrix[1] = *(vu0_q *)&hero_003D9548.body_moby->matrix[1];
            *(vu0_q *)&duck->matrix[2] = *(vu0_q *)&hero_003D9548.body_moby->matrix[2];
        }
        duck->collision = 0;
        hero_distance = vec_distance_squared(&duck->position, hero_position);
        if (hero_distance > 50.0f) {
            move_003D9548(&duck->position, &hero_duck_point, &vars->speed, 0.00160000008f, 0.20000002f);
        } else if (hero_distance > 20.0f && hero_distance < 50.0f) {
            a = duck->position;
            saved = vars->speed;
            move_003D9548(&a, &hero_duck_point, &vars->speed, 0.00160000008f, 0.20000002f);
            vec_sub_ba(&b, &a, &duck->position);
            vec_set_length(&b, &b, 0.2f);
            vec_add_ab(&c, &b, &duck->position);
            if (coll_line(&duck->position, &c, 0, duck, 0) != 0) {
                vars->speed = saved;
            } else {
                duck->position = a;
            }
        } else {
            a = duck->position;
            saved2 = vars->speed;
            vec_spring(&a, &hero_duck_point, &vars->speed,
                              rand_range(0.5f, 1.0f) * 0.000400000019f,
                              rand_range(0.5f, 1.0f) * 0.000400000019f,
                              rand_range(3.0f, 6.0f) * 0.020000001415610313f);
            vec_sub_ba(&b, &a, &duck->position);
            vec_set_length(&b, &b, 0.2f);
            vec_add_ab(&c, &b, &duck->position);
            if (coll_line(&duck->position, &c, 0, duck, 0) != 0) {
                vars->speed = saved2;
            } else {
                duck->position = a;
            }
        }
        if (!(sphere_gravity_mode_003D9548() || ((s32 (*)(void *))gravity_turns_check)(duck))) {
            look_target = vars->look_target;
            if (look_target != 0 && look_target->state != 0xFE && look_target->state != 0xFD) {
                angle_approach(&duck->rotation.z, fast_atan2(look_target->position.x - duck->position.x, look_target->position.y - duck->position.y), &vars->turn_velocity, 0.012566371f, 0.012566371f, 0.62831855f, 0);
            } else if (vec_distance(&duck->position, &hero_duck_point) < 0.1f) {
                vec_add_ab(&a, &duck->position, (u8 *)hero_moby[0] + 0xC0);
                angle_approach(&duck->rotation.z, fast_atan2(a.x - duck->position.x, a.y - duck->position.y), &vars->turn_velocity, 0.002792527f, 0.002792527f, 0.13962635f, 0);
            } else {
                angle_approach(&duck->rotation.z, fast_atan2(hero_duck_point.x - duck->position.x, hero_duck_point.y - duck->position.y), &vars->turn_velocity, 0.0062831854f, 0.0062831854f, 0.31415927f, 0);
            }
        }
        break;
    case 5:
        break;
    }

    /* Gravity is normal again: drop the borrowed flag and copy the orientation one last time. */
    if (!(sphere_gravity_mode_003D9548() || ((s32 (*)(void *))gravity_turns_check)(duck)) && vars != 0 && vars->uses_hero_basis != 0) {
        vars->uses_hero_basis = 0;
        duck->mode_flags &= ~0x100;
        *(vu0_q *)&duck->matrix[0] = *(vu0_q *)&hero_003D9548.body_moby->matrix[0];
        *(vu0_q *)&duck->matrix[1] = *(vu0_q *)&hero_003D9548.body_moby->matrix[1];
        *(vu0_q *)&duck->matrix[2] = *(vu0_q *)&hero_003D9548.body_moby->matrix[2];
    }
    draw_callback2_add((void (*)(u8 *))qwack_duck_v5_glow_draw, duck);
}
/* localdecomp:end func_L01_003D9548 */

/* localdecomp:start func_L01_003D9FD0 */
extern struct LightSlots light_slots[];
/* Per-frame upkeep of the Blitzer duck: moves and pulses its blue light, looks for a target when
   it is not already attacking or hovering at rest (switching to state 2 if the line to it is
   clear, else state 3), bobs it, emits its particles and explodes it after 11 pecks. Returns 1
   if the duck has no pvars, else 0. */
s32 qwack_duck_v5_tick(void *object) {
    struct Moby *duck = object;
    extern void blob_shadow_add(void *, f32);
    extern s32 light_add(void *, f32, f32, u32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void blitzer_duck_particles(void *);
    extern void qwack_duck_v5_explode(void *);
    vu0_v4 pos;
    vu0_v4 target_pos;
    struct QwackDuckV5ExplodeVars *vars = duck->pvar;
    u8 *duck_pos;
    f32 phase, bob;
    s32 color;
    if (!vars) return 1;
    duck_pos = &duck->position;
    blob_shadow_add(duck, 0.6f);
    timer_tick(vars->unk_4C);
    if (vars->slot == -1)
        vars->slot = light_add(duck_pos, 5.5f, 0.0f, 0x4080FF);
    pos = duck->position;
    if (vars->slot >= 0) {
        ((struct LightSlots *)((vars->slot<<5)+(s32)light_slots))->pos = pos.x;
        ((struct LightSlots *)((vars->slot<<5)+(s32)light_slots))->y = pos.y;
        ((struct LightSlots *)((vars->slot<<5)+(s32)light_slots))->z = pos.z;
        phase = rand_range(800.0f,160.0f) * 0.01745329238474369f;
        phase = angle_add(vars->phase, phase * 0.020000001415610313f);
        vars->phase = phase;
        ((struct LightSlots *)((vars->slot<<5)+(s32)light_slots))->w = (fast_sin(phase * 0.1f) * 0.5f + 0.5f) + 3.5f;
        color = colour_lerp(0x3065FF,0x5585FF,fast_sin(vars->phase)*0.5f+0.5f);
        ((struct LightSlots *)((vars->slot<<5)+(s32)light_slots))->red = (color & 255) * 0.0078125f;
        ((struct LightSlots *)((vars->slot<<5)+(s32)light_slots))->green = ((color >> 8) & 255) * 0.0078125f;
        ((struct LightSlots *)((vars->slot<<5)+(s32)light_slots))->blue = ((color >> 16) & 255) * 0.0078125f;
    }
    if (duck->state != 2 && duck->state != 3 && duck->state != 0) {
        struct Moby *target;
        target_pos = duck->position;
        target = (struct Moby *)target_search_level(&target_pos,1.0471975803375244f,30.0f,-1.0f,-1.0f,0);
        vars->target = target;
        if (!target || (target->mode_flags&2) || target->state == 0xFE || target->state == 0xFD ||
            !target->pclass || target->pclass->kind != 5) goto clear_target;
        {
            struct DamageRecord *enemy_data;
            target_pos = target->position;
            enemy_data = moby_damage_record(vars->target);
            if (enemy_data) {
                vec_scale(&target_pos, (u8 *)vars->target+0xE0, enemy_data->aim_height);
                vec_add_ab(&target_pos,&target_pos,(u8 *)vars->target+0x10);
            }
            if (coll_line(duck_pos,&target_pos,2,duck,0)) {
                vars->target = 0;
                moby_set_state(duck,3,-1);
                if (duck->cur_seq != 3) moby_anim_blend(duck,3,0,0);
            } else {
                moby_set_state(duck,2,-1);
                moby_anim_blend(duck,5,0,8);
            }
        }
        goto search_done;
clear_target:
        vars->target = 0;
    }
search_done:
    if (duck->state == 2) {
        vars->angle2 = angle_add(vars->angle2,vars->angle);
        bob = fast_sin(vars->angle2);
        bob *= rand_range(0.01f,0.03f);
        duck->position.z += bob;
    } else {
        vars->angle2 = angle_add(vars->angle2,vars->angle);
        bob = fast_sin(vars->angle2);
        bob *= rand_range(0.0025f,0.0075f);
        duck->position.z += bob;
    }
    blitzer_duck_particles(duck);
    if (vars->unk_3C >= 11) qwack_duck_v5_explode(duck);
    return 0;
}
/* localdecomp:end func_L01_003D9FD0 */

/* localdecomp:start func_L01_003DA3F0 */
#include "vu0.h"
typedef vu0_v4 V_003DA3F0;
extern s32 level_custom_gravity;
extern s32 qwack_duck_skill_count;
extern s32 level_current_003DA3F0;
__asm__(".extern D_001D545C_003DA3F0, 16");
extern s32 blitzer_duck_available;
extern vu0_v4 camera_position;
__asm__(".extern D_L01_001DDBB0, 4");
/* Turns an enemy into the Qwack-O-Blitzer's duck: spawns a class 0x1D3E moby where the enemy
   stands, sets up its V5 duck swarm, orients it to local gravity, counts the kill and removes
   the enemy. Returns the duck, or 0 if no moby slot was free. */
u8 *blitzer_duck_spawn(struct Moby *enemy) {
    extern u8 *moby_spawn_003DA3F0(s32,s32);
    extern f32 rand_range(f32,f32);
    extern void duck_v5_clear_003DA3F0(void);
    extern void duck_v5_spawn_003DA3F0(void *);
    extern void skill_point_award(s32);
    extern void gravity_up(void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void mat4_from_mat3(void *,void *);
    extern void matrix_to_angles(void *,void *);
    extern void moby_killed(void *,s32,s32);
    extern struct DamageRecord *moby_damage_record_003DA3F0(u8 *);
    extern void moby_remove(struct Moby *);
    extern void moby_set_state_003DA3F0(u8 *,s32,s32);
    extern void moby_update_bounds(void *);
    V_003DA3F0 a,b,c;
    f32 matrix[16] __attribute__((aligned(16)));
    u8 *duck=moby_spawn_003DA3F0(0x1D3E,0x100);
    struct BlitzerDuckVars *vars;
    u8 *enemy_data;
    u8 *rotation;
    s32 i;
    if (duck) {
        duck[0x30]=127; ((struct Moby *)duck)->draw_dist=127; duck[0x31]=1;
        ((struct Moby *)duck)->position=enemy->position;
        vars=((struct Moby *)duck)->pvar;
        vars->unk_00=rand_range(4.0f,5.5f);
        vars->unk_04=rand_range(5.5f,6.5f);
        ((struct Moby *)duck)->glow_color=0x80808080;
        ((struct Moby *)duck)->scale=((struct BlitzerDuckSpawnRecord *)((struct Moby *)duck)->pclass)->unk_24*0.7f;
        vars->unk_08=rand_range(0.02617993950843811f,0.06981317698955536f);
        vars->unk_24=-1;
        vars->unk_30=-1;
        vars->unk_3C=0;
        *(s32 *)blitzer_duck_swarm_timer=50;
        blitzer_duck_available=0;
        duck_v5_clear_003DA3F0();
        for(i=63;i>=0;i--) duck_v5_spawn_003DA3F0(&a);
        if(level_current_003DA3F0==5 && enemy->oclass==0x19DB) {
            if(++qwack_duck_skill_count>=15) skill_point_award(7);
        }
        if(gravity_cylinder_mode || level_custom_gravity) {
            gravity_up(duck+0x10,&a);
            rotation=duck+0xF0;
            vec_set_length(&a,&a,-1.0f);
            vec_sub_ba(&b,&camera_position,duck+0x10);
            vec_set_length(&b,&b,1.0f);
            vec3_cross(&b,&b,&a);
            vec3_cross(&c,&b,&a);
            ((struct Moby *)duck)->matrix[0]=c;
            ((struct Moby *)duck)->matrix[1]=b;
            ((struct Moby *)duck)->matrix[2]=a;
            ((struct Moby *)duck)->rotation=((struct Moby *)duck)->position;
            mat4_from_mat3(matrix,duck+0xC0);
            matrix_to_angles(matrix,rotation);
        }
        vars->unk_48=0;
        vars->unk_4C=8;
        if(((struct Moby *)duck)->mode_flags&0x1000) moby_killed(enemy,0,3);
        enemy_data=moby_damage_record_003DA3F0((u8 *)enemy);
        if(enemy_data && enemy_data[0xE]==1) enemy_data[0xE]=2;
        else moby_remove(enemy);
        vars->unk_28=0;
        vars->unk_20=2500;
        ((struct Moby *)duck)->collision=((struct BlitzerDuckSpawnRecord *)((struct Moby *)duck)->pclass)->collision;
        moby_set_state_003DA3F0(duck,0,-1);
        if(duck[0x43]!=1) moby_anim_blend(duck,1,0,0);
        moby_update_bounds(duck);
    }
    return duck;
}
/* localdecomp:end func_L01_003DA3F0 */

/* localdecomp:start func_L01_003DA6E8 */
extern u8 *particle_type_textures[];
/* Emits the duck's particles for this frame: eight small sparks around model point 13, a falling
   puff and, while attacking, a feather trail. */
void blitzer_duck_particles(struct Moby *duck) {
    extern s32 rand_int(s32,s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32,f32);
    extern void moby_point_position(void *,s32,vu0_q *);
    extern void gravity_up(void *,void *);
    extern void vec_scale(void *,void *,f32);
    extern void vec_set_length(void *,void *,f32);
    extern struct Particle *particle_spawn_sprite(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    extern struct BlitzerDuckParticlesParticle *particle_spawn_smoke(void *,s32,void *,s32,s32,f32,f32,f32,f32);
    extern void blitzer_duck_trail(void *,void *);
    extern s32 random_next(void);
    extern void particle_spawn_spark(void *,void *,s32,f32,f32);
    union {vu0_q q; f32 v[4];} pos;
    vu0_q vel,point;
    s32 i,color,kind;
    f32 scale;
    struct BlitzerDuckParticlesParticle *particle;
    for(i=0;i<8;i++) {
        struct BlitzerDuckParticlesParticle *particle;
        moby_point_position(duck,rand_int(1,13),&pos.q);
        pos.v[0]+=rand_range(-0.02f,0.02f);
        pos.v[1]+=rand_range(-0.02f,0.02f);
        pos.v[2]+=rand_range(-0.02f,0.02f);
        gravity_up(&duck->position,&vel);
        vec_scale(&vel,&vel,rand_range(0.4f,1.0f)*0.020000001415610313f);
        if(rand_below(4)) color=rand_int(64,100)|0x5F404000;
        /* BUG: the limits are the wrong way round, so this gives 150 to 198. */
        else color=(rand_int(150,100)<<16)|0x5F002C2C;
        particle=particle_spawn_sprite(&pos,&vel,(rand_int(10,15)*5+2)/6,color,1,79,0,58800.0f,27299.998046875f,0.0f,0);
        if(particle)particle->unk_02=particle_type_textures[0x5B][0];
    }
    gravity_up(&duck->position,&vel);
    vec_scale(&vel,&vel,rand_range(0.4f,1.0f)*0.020000001415610313f);
    pos.v[0]+=rand_range(-0.02f,0.02f);
    pos.v[1]+=rand_range(-0.02f,0.02f);
    pos.v[2]+=rand_range(-0.02f,0.02f);
    kind=rand_below(5)+1;
    scale=rand_range(0.25f,0.4f)*210000.0f;
    color=rand_int(64,80)|0x404000;
    particle=particle_spawn_smoke(&pos,kind,&vel,color,0,0.0f,0.99f,0.995f,scale);
    if(particle) {
        particle->unk_03=rand_below(2)?68:72;
        particle->unk_0A=2;
    }
    if(duck->state==2) {
        moby_point_position(duck,0,&point);
        blitzer_duck_trail(duck,&point);
    }
    moby_point_position(duck,17,&point);
    vec_set_length(&vel,&vel,rand_range(0.0025f,0.01f));
    if(random_next()%15==0)particle_spawn_spark(&point,&vel,0,-1.0f,0.0f);
}
/* localdecomp:end func_L01_003DA6E8 */

/* localdecomp:start func_L01_003DAAE0 */
extern void moby_point_position(void *, s32, vu0_q *);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback of the duck: puts a small glow at each of model points 14 and 15. */
void qwack_duck_v5_glow_draw(void *duck) {
    vu0_q point;
    moby_point_position(duck, 14, &point);
    fx_billboard(&point, 11, 0x40202080, 1, rand_range(0.09f, 0.16f), 0.08f, 0.0f);
    moby_point_position(duck, 15, &point);
    fx_billboard(&point, 11, 0x40202080, 1, rand_range(0.09f, 0.16f), 0.08f, 0.0f);
}
/* localdecomp:end func_L01_003DAAE0 */

/* localdecomp:start func_L01_003DABC8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x6C];
    /* 0x6C */ f32 damage;
    /* 0x70 */ u8 unk_70[0xF0 - 0x70];
} Weapon;
extern struct GameCameraMp game_camera;
extern Weapon weapon_table_l01_003DABC8[];
extern u8 *ball_touched_mobys[];
extern s32 carry_platform;
__asm__(".extern D_L01_001E2430, 16");
extern s32 blitzer_duck_available_003DABC8;
/* Blows up the duck: throws particles, spawns an explosion and damages every enemy (or moby with
   flag 0x4000) within 3 units for a fifth of the row damage of weapon item 0x8F, then removes
   its light and the duck. */
void qwack_duck_v5_explode(struct Moby *duck) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_growing_puff(void *, void *, u32, u32, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void particle_spawn_ash_flake(void *, void *, s32);
    extern void flutter_burst_spawn(void *, s32, s32, s32, s32, f32, f32);
    extern void flutter_piece_spawn(void *, void *, void *);
    extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern s32 ball_damage(void *, s32, f32, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void light_remove(s32);
    extern void moby_remove(void *);
    vu0_v4 velocity, position;
    QwackDuckV5ExplodeDamage damage;
    struct QwackDuckV5ExplodeVars *vars = duck->pvar;
    s32 i, count;

    u8 **moby_list;
    for (i = 29; i >= 0; --i) {
        f32 speed, yaw, pitch;
        speed = rand_range(0.0f, 0.37f);
        yaw = rand_angle();
        dir_from_angles(&position, speed, yaw, rand_angle());
        position.z += rand_range(0.35f, 0.6f);
        vec_add_ba(&position, &position, &duck->position);
        speed = rand_range(0.0030000002589076757f, 0.024000002071261406f);
        yaw = rand_angle();
        dir_from_angles(&velocity, speed, yaw, rand_angle());
        particle_spawn_growing_puff(&position, &velocity, 0x4F7F7F7F, 0x202020, rand_int(25, 47), 150000.0f);
    }
    {
    u8 *place = &duck->position;
    for (i = 49; i >= 0; --i) {
        f32 yaw, speed, pitch, angle;
        yaw = fast_atan2(game_camera.x - duck->position.x, game_camera.y - duck->position.y);
        rand_range_signed(1.0f, 2.0f);
        velocity.x = duck->position.x + rand_range_signed(0.0f, 0.15f);
        velocity.y = duck->position.y + rand_range_signed(0.0f, 0.15f);
        velocity.z = duck->position.z + rand_range_signed(0.0f, 0.15f);
        speed = rand_range(3.0f, 7.0f);
        pitch = rand_range_signed(0.0f, 2.6179938316345215f);
        speed *= 0.020000001415610313f;
        angle = angle_add(yaw, pitch);
        position.x = fast_cos(angle) * speed;
        position.y = fast_sin(angle) * speed;
        position.z = 0.0f;
        position.z = rand_range(5.0f, 10.0f) * 0.020000001415610313f;
        particle_spawn_ash_flake(&velocity, &position, 0x8E);
    }
    flutter_burst_spawn(duck, 0x4E, 0x4F, 10, 1, 1.5f, 1.2f);
    for (i = 9; i >= 0; --i) {
        f32 speed, yaw, pitch;
        speed = rand_range(0.0f, 0.35f);
        yaw = rand_angle();
        dir_from_angles(&position, speed, yaw, rand_angle());
        position.z += 0.25f;
        vec_add_ba(&position, &position, &duck->position);
        { f32 next_speed = rand_range(0.06000000238418579f, 0.12000000476837158f);
        f32 next_yaw = rand_angle();
        dir_from_angles(&velocity, next_speed, next_yaw, 1.2217304706573486f); }
        velocity.z = rand_range(3.0f, 5.0f) * 0.020000001415610313f;
        flutter_piece_spawn(duck, &position, &velocity);
    }
    explosion_spawn(place, 1, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 0.0f, 0.0f,
        0, 1, 1, 0, 0, 0, 0x10000, carry_platform, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_play_sound(3, 0, duck);
    count = ball_damage(place, 0, 3.0f, duck, 0);
    if (count > 0) {
        s32 remaining;
        moby_list = ball_touched_mobys;
        remaining = count;
        do {
            struct Moby *moby = *moby_list;
            if (moby->pclass->kind == 5 || (moby->mode_flags & 0x4000)) {
                vec_sub_ba(&velocity, &moby->position, &duck->position);
                vec_set_length(&velocity, &velocity, 1.0f);
                vec_set_length(&damage, &damage, 1.0f);
                damage_info_fill(&damage, duck, 0x1010000, ((Weapon *)((u32)weapon_table_l01_003DABC8 + item_weapon_rows[0x8F] * sizeof(Weapon)))->damage * 0.2f, &velocity);
                damage.flags = 1;
                damage.direction = velocity;
                damage.direction.w = 5627.9248046875f;
                damage.kind = 5;
                damage.mode = 3;
                damage.cls = moby->oclass;
                damage_queue(moby, &damage);
            }
            --remaining;
            ++moby_list;
        } while (remaining);
    }
    if (vars->slot != -1) {
        light_remove(vars->slot);
        vars->slot = -1;
    }
    blitzer_duck_available_003DABC8 = 1;
    *(s32 *)blitzer_duck_swarm_timer = 50;
    moby_remove(duck);
    }
}
/* localdecomp:end func_L01_003DABC8 */

/* localdecomp:start func_L01_003DB200 */
#include "vu0.h"
extern vu0_v4 hero_gravity_down;
/* Scatters ten sparks along the line from position to the duck, drifting down against the world
   up. */
void blitzer_duck_trail(u8 *duck, vu0_q *position) {
    extern void vec_set_length(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern s32 random_next(void);
    extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    vu0_v4 start;
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 step;
    s32 count, frames, mode, intensity;
    s32 i;
    u32 color;
    f32 speed;
    *(vu0_q *)&start = *position;
    pos = start;
    vec_sub_ab(&step, duck + 0x10, &start);
    vec_set_length(&step, &step, 0.1f);
    i = 9;
    while (i >= 0) {
        struct Particle *particle;
        {
            f32 n = rand_range_signed(1.0f, 3.0f);
            count = n;
        }
        {
            f32 scale = rand_range(0.2f, 1.0f);
            vec_scale(&velocity, &hero_gravity_down, -(scale * 0.020000001415610313f));
        }
        frames = rand_int(30, 55);
        {
            f32 s = rand_range(200.0f, 1000.0f);
            speed = s;
        }
        {
            s32 r = random_next();
            if (r & 2) { color = 0x104080; intensity = 64; speed += speed; }
            else { color = 0x4080FF; intensity = 80; }
        }
        particle = particle_spawn_ember(&pos, &velocity, (frames * 5 + 2) / 6, intensity, color, count, 31500.001953125f, speed, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (particle) {
            u8 *tex = particle_type_textures[0x17];
            particle->texture = tex[0];
            particle->blend = intensity == 80 ? 0x48 : 0x44;
        }
        i--;
    }
}
/* localdecomp:end func_L01_003DB200 */

/* localdecomp:start func_L01_003DB3F8 */
extern u8 duck_v5_slots_003DB3F8[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0xC];
} GravityTurnsCheckSlotEntry;


/* Frees all 64 V5 duck slots. */
void duck_v5_clear(void) {
    s32 i;
    u8 *slots = duck_v5_slots_003DB3F8;

    for (i = 0; i < 64; i++) {
        ((GravityTurnsCheckSlotEntry *)slots)[i].unk_20 = 0;
    }
}
/* localdecomp:end func_L01_003DB3F8 */

/* localdecomp:start func_L01_003DB428 */
typedef struct {
    vu0_q position;           /* 0x00 */
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    s32 active;                /* 0x20 */
    f32 angle;
    f32 phase;                 /* 0x28 */
    u8 pad_2C[0x30 - 0x2C];
} DuckV5Slot;

/* The V5 ducks in flight, 64 slots */
extern DuckV5Slot duck_v5_slots[];
extern f32 fast_sin(f32 angle);
extern void camera_facing_quad_distort_draw(void *position, s32 texture, s32 blend, f32 size, f32 a, f32 b, f32 c);

/*
 * Draws each V5 Qwack-O-Ray duck in flight: two stars of texture 57 turning both ways, pulsing
 * with the duck's phase, and a 0x3B glow.
 */
void qwack_duck_v5_star_draw(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (duck_v5_slots[i].active != 0) {
            DuckV5Slot *duck = &duck_v5_slots[i];

            fx_billboard(duck, 0x39, 0x207F7F8F, 1, fast_sin(duck->phase) * 0.25f + 0.5f, -0.1f, duck->phase);
            fx_billboard(duck, 0x39, 0x207F7F8F, 1, fast_sin(duck->phase) * 0.25f + 0.5f, -0.1f, -duck->phase);
            camera_facing_quad_distort_draw(duck, 0x3B, 1, (fast_sin(duck->phase) * 0.7f + 0.75f) * 0.1f, 0.2f, 0.0f, 0.005f);
        }
    }
}
/* localdecomp:end func_L01_003DB428 */

/* localdecomp:start func_L01_003DB588 */
extern DuckV5Slot duck_v5_slots[64];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} GravityTurnsCheckSlot;

/* Moves the active V5 ducks around the Blitzer duck: each orbits about the local up axis at its
   own rate and bobs a little. Then it queues their draw callback. */
void duck_v5_update(u8 *duck) {
    extern void gravity_up(void *,void *);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern f32 angle_add(f32,f32);
    extern void qwack_duck_v5_star_draw(void);
    extern void draw_callback_add_003DB588(void (*)(void),void *);
    vu0_v4 up;
    vu0_v4 temp;
    DuckV5Slot *slot;
    DuckV5Slot *end;
    u8 *offset;
    f32 c;
    s32 address;
    gravity_up(duck+0x10,&up);
    address=(s32)duck_v5_slots;
    offset=(u8 *)(address+0x10);
    slot=(DuckV5Slot *)address;
    end=(DuckV5Slot *)((u8 *)slot+0xC00);
    do {
        if (slot->active) {
            vec_rotate_axis(&temp,offset,&up,slot->phase);
            vec_add_ab(slot,&temp,duck+0x10);
            slot->phase=angle_add(slot->phase,slot->angle);
            c=fast_sin(slot->phase);
            c*=rand_range(0.01f,0.015f);
            ((GravityTurnsCheckSlot *)slot)->unk_08+=c;
        }
        slot++;
        offset+=0x30;
    } while ((s32)slot<(s32)end);
    draw_callback_add_003DB588(qwack_duck_v5_star_draw,duck);
}
/* localdecomp:end func_L01_003DB588 */

/* localdecomp:start func_L01_003DB680 */
/* Starts one V5 duck in the first free slot, with a random offset and a random orbit rate. Does
   nothing if all 64 are in use. */
void duck_v5_spawn(void) {
    extern f32 rand_range(f32, f32);
    DuckV5Slot *slot = duck_v5_slots;
    DuckV5Slot *end = (DuckV5Slot *)((u8 *)slot + 0xC00);
    do {
        if (!slot->active) {
            slot->active = 1;
            slot->unk_10 = rand_range(-0.65f, 0.65f);
            slot->unk_14 = rand_range(-0.65f, 0.65f);
            slot->unk_18 = rand_range(0.3f, 1.0f);
            slot->unk_1C = 1.0f;
            slot->angle = rand_range(0.10471975803375244f, 0.19198623299598694f);
            break;
        }
        slot++;
    } while ((s32)slot < (s32)end);
}
/* localdecomp:end func_L01_003DB680 */

/* localdecomp:start func_L01_003DB768 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    u8 pad70[0x18]; unsigned long tag;
} BillboardQuadPacket;
typedef struct {
    /* 0x000 */ BillboardQuadPacket draw;
    /* 0x090 */ vu0_v4 basis[3];
    /* 0x0C0 */ vu0_v4 pos;
    /* 0x0D0 */ vu0_v4 delta;
    /* 0x0E0 */ vu0_v4 matrix[3];
} BillboardQuadWork;
extern vu0_v4 billboard_quad_corners[];
/* Draws a camera-facing textured quad at position, moved by offset toward the camera and rolled
   by angle, then draws it again with texture coordinates taken from its screen position
   (probably a distortion of the frame behind). If blend is non-zero the coordinates are spread
   to twice the size about the center; jitter adds random noise to them. */
void camera_facing_quad_distort_draw(void *position, s32 texture, s32 magnify, f32 size, f32 camera_offset, f32 roll, f32 uv_jitter) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void fx_quad_draw(void *, s32, s32);
    extern void world_to_screen_uv(void *, f32 *, f32 *);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    BillboardQuadWork w;
    s32 i;
    fx_quad_setup(&w.draw, texture, 1, 0x80);
    w.draw.tag = 0x800000004A;
    w.draw.color[3] = 0x80808080;
    w.draw.color[2] = 0x80808080;
    w.draw.color[1] = 0x80808080;
    w.draw.color[0] = 0x80808080;
    *(vu0_q *)&w.pos = *(vu0_q *)position;
    w.draw.uv[0][0] = 0; w.draw.uv[0][1] = 0;
    w.draw.uv[1][0] = 0; w.draw.uv[1][1] = 1;
    w.draw.uv[2][0] = 1; w.draw.uv[2][1] = 0;
    w.draw.uv[3][0] = 1; w.draw.uv[3][1] = 1;
    vec_sub_ab(&w.basis[0], &camera_position, &w.pos);
    vec_set_length(&w.basis[0], &w.basis[0], 1.0f);
    vec3_cross(&w.basis[1], &w.basis[0], &hero_gravity_down);
    vec_set_length(&w.basis[1], &w.basis[1], 1.0f);
    vec3_cross(&w.basis[2], &w.basis[1], &w.basis[0]);
    if (roll != 0.0f) {
        *(vu0_q *)&w.delta = 0;
        w.delta.x = roll;
        mat3_from_euler_vu0(w.matrix, &w.delta);
        matrix_multiply(w.basis, w.basis, w.matrix);
    }
    vec_scale(&w.delta, w.basis, camera_offset);
    vec_add_ab(&w.pos, &w.pos, &w.delta);
    for (i = 0; i < 4; i++) {
        vec_scale(&w.draw.v[i], &billboard_quad_corners[i], size);
        vec4_transform(&w.draw.v[i], &w.draw.v[i], w.basis);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&w.draw, 0, 0);
    if (magnify) {
        s32 k;
        s32 j;
        w.matrix[0] = w.draw.v[0];
        for (k = 1; k < 4; k++) vec_add_ba(&w.matrix[0], &w.matrix[0], &w.draw.v[k]);
        vec_scale(&w.matrix[0], &w.matrix[0], 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ba(&w.matrix[1], &w.draw.v[j], &w.matrix[0]);
            vec_scale(&w.matrix[1], &w.matrix[1], 2.0f);
            vec_add_ab(&w.matrix[1], &w.matrix[0], &w.matrix[1]);
            world_to_screen_uv(&w.matrix[1], &w.draw.uv[j][0], &w.draw.uv[j][1]);
            /* BUG: a random number below 1 is always 0, here and below. */
            if (!rand_below(1)) {
                w.draw.uv[j][0] += rand_range(-uv_jitter, uv_jitter);
                w.draw.uv[j][1] += rand_range(-uv_jitter, uv_jitter);
            }
            if (w.draw.uv[j][0] > 1.0f) w.draw.uv[j][0] = 1.0f;
            else if (w.draw.uv[j][0] < 0.0f) w.draw.uv[j][0] = 0.0f;
            if (w.draw.uv[j][1] > 1.0f) w.draw.uv[j][1] = 1.0f;
            else if (w.draw.uv[j][1] < 0.0f) w.draw.uv[j][1] = 0.0f;
        }
    } else {
        s32 j;
        for (j = 0; j < 4; j++) {
            world_to_screen_uv(&w.draw.v[j], &w.draw.uv[j][0], &w.draw.uv[j][1]);
            if (!rand_below(1)) {
                w.draw.uv[j][0] += rand_range(-uv_jitter, uv_jitter);
                w.draw.uv[j][1] += rand_range(-uv_jitter, uv_jitter);
            }
            if (w.draw.uv[j][0] > 1.0f) w.draw.uv[j][0] = 1.0f;
            else if (w.draw.uv[j][0] < 0.0f) w.draw.uv[j][0] = 0.0f;
            if (w.draw.uv[j][1] > 1.0f) w.draw.uv[j][1] = 1.0f;
            else if (w.draw.uv[j][1] < 0.0f) w.draw.uv[j][1] = 0.0f;
        }
    }
    fx_quad_setup(&w.draw, -1, 6, 0x80);
    packet_set_gs_register(0x47, 0x53001);
    fx_quad_draw(&w.draw, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003DB768 */

/* localdecomp:start func_L01_003DBC60 */
extern u8 D_L01_001DF538[8];
__asm__(".extern D_L01_001DF538, 8");

/* If a1 is 0, sets the output count to 4 and returns the 8-byte table at D_L01_001DF538;
   otherwise returns 0. */
u8 *func_L01_003DBC60(s32 a0, s32 a1, s32 *count_out) {
    if (a1 == 0) {
        *count_out = 4;
        return D_L01_001DF538;
    }
    return 0;
}
/* localdecomp:end func_L01_003DBC60 */

/* localdecomp:start func_L01_003DBC80 */
typedef struct {
    vu0_q direction;
    f32 damage;
    s32 ticks, target_moby, trail_handle;
    f32 speed;
    s32 owns_sound, sound_slot;
} HomingShotVars;
extern u8 sound_slots_base[];
extern f32 homing_shot_cruise_speed;
extern f32 homing_shot_accel;
extern f32 homing_shot_decel;
extern s32 homing_shot_near_life_min;
extern s32 homing_shot_near_life_max;
extern f32 homing_shot_hit_radius;
extern f32 homing_shot_roll_rate;
extern s32 homing_shot_loop_sound_end;
extern s32 homing_shot_hit_sound_next;
extern s32 homing_shot_hit_sound_interval;
extern s32 frame_counter;
__asm__(".extern D_L01_001DF500, 4");
__asm__(".extern D_L01_001DF504, 4");
__asm__(".extern D_L01_001DF508, 4");
__asm__(".extern D_L01_001DF50C, 4");
__asm__(".extern D_L01_001DF510, 4");
__asm__(".extern D_L01_001DF514, 4");
__asm__(".extern D_L01_001DF51C, 4");
__asm__(".extern D_L01_001DF530, 4");
__asm__(".extern D_L01_001DF534, 4");
__asm__(".extern D_L01_001DF528, 4");
/* Returns 1 if the word at pvars+0xE8 of the moby is greater than the one at pvars+0xE4. */
static __inline__ s32 weak_003DBC80(struct Moby *moby) {
    struct WeakVars *vars = moby->pvar;
    return vars->unk_E8 > vars->unk_E4;
}
/* Update of the class 0x1D84 homing shot: accelerates it to its cruise speed, steers it, emits
   its trail, and on hitting something queues damage to every moby in range, explodes and removes
   the shot. Otherwise it moves it on. */
void homing_shot_update(void *object) {
    extern s32 moby_play_sound(s32, s32, void *);
    extern void sound_stop(s32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern void homing_shot_steer(void *, void *);
    extern void homing_shot_particles(struct Moby *, struct HomingShotVars *, void *);
    extern void damage_info_fill(void *, void *, u32, f32, void *);
    extern void damage_queue(void *, void *);
    extern f32 rand_angle(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 ball_damage(void *, s32, f32, void *, s32);
    extern s32 rand_int(s32, s32);
    extern s32 timer_tick(void *);
    extern void moby_remove(struct Moby *);
    extern s32 particle_spawn_on_moby(void *, void *, u32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern struct Moby *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    struct { vu0_q next; HomingShotDamage hit; vu0_v4 temp; HomingShotDamage special; } w;
    struct SoundSlot *handle;
    f32 cruise_speed;
    struct Moby *shot;
    struct HomingShotVars *vars;
    s32 count, i;
    s32 weak;
    u8 **list;
    struct Moby *other;
    u8 *owner;
    f32 reach;
    u32 color;
    f32 scale;
    s32 now;
    shot = object;
    vars = shot->pvar;
    if (vars->owns_sound) {
        if (vars->sound_slot == -1) goto acquire;
        handle = (struct SoundSlot *)(sound_slots_base + (vars->sound_slot << 7));
        if (handle->owner == shot && handle->state != 0) goto acquired;
acquire:
        vars->sound_slot = moby_play_sound(0, 4, shot);
    acquired:;

    }
    cruise_speed = homing_shot_cruise_speed;
    if (vars->length < cruise_speed) {
        vars->length += homing_shot_accel;
        if (vars->length > cruise_speed) vars->length = cruise_speed;
    } else if (vars->length > cruise_speed) {
        vars->length -= homing_shot_decel;
        cruise_speed = homing_shot_cruise_speed;
    if (vars->length < cruise_speed) vars->length = homing_shot_cruise_speed;
    }
    if (shot->uid & 1) shot->rotation.x = angle_add(shot->rotation.x, homing_shot_roll_rate);
    else shot->rotation.x = angle_sub(shot->rotation.x, homing_shot_roll_rate);
    homing_shot_steer(shot, vars);
    vec_add_ba(&w.next, &shot->position, &((HomingShotVars *)vars)->direction);
    damage_info_fill(&w.hit, shot->parent, 0x20000001, vars->damage, vars);
    w.hit.kind = 3;
    w.hit.cls = shot->oclass;
    w.hit.position.x = fast_cos(rand_angle()) * 4.000000476837158f;
    w.hit.position.y = fast_sin(rand_angle()) * 4.000000476837158f;
    w.hit.position.z = 0.0f;
    w.hit.position.w = 5627.9248046875f;
    w.hit.flags |= 1;
    if (vars->ticks > homing_shot_near_life_max && !vars->target_moby) {
        if (!weak_003DBC80(shot->parent)) {
            reach = (f32)(homing_shot_near_life_max + 12);
            vec_scale(&w.temp, vars, reach);
            vec_add_ab(&w.temp, &w.temp, &shot->position);
            if (ball_damage(&shot->position, 0x11, homing_shot_hit_radius * 1.5f, shot->parent, 0)) {
                vars->ticks = rand_int(homing_shot_near_life_min, homing_shot_near_life_max);
            } else {
                vec_scale(&w.temp, vars, reach * 0.5f);
                vec_add_ab(&w.temp, &w.temp, &shot->position);
                if (ball_damage(&shot->position, 0x11, homing_shot_hit_radius * 1.5f, shot->parent, 0))
                    vars->ticks = rand_int(homing_shot_near_life_min, homing_shot_near_life_max) / 2;
            }
        }
    }
    count = ball_damage(&shot->position, 0x11, homing_shot_hit_radius, shot->parent, 0);
    if (count == 0 && timer_tick(&vars->ticks) == 0) goto no_collision;
    {
        weak = weak_003DBC80(shot->parent);
        for (i = 0; i < count; i++) {
            other = ball_touched_mobys[i];
            if (other->oclass == 0x1AE6) {
                if (weak) {
                    damage_info_fill(&w.special, shot->parent, 1, 9999.0f, vars);
                    w.special.kind = 3;
                    w.special.cls = shot->oclass;
                    damage_queue(other, &w.special);
                }
            } else damage_queue(other, &w.hit);
        }
        explosion_spawn(&shot->position, 0, 20, 15, 15, 15, 35, 0, 1.75f, 0.0f, 0.0f, 2.0f,
            0, 0, 0, 0, 0, 1, 0x01010000, 0, 0x00388EF7, 0x63F7, 0x00407FFF, 0x20FF, 0x8FFF, 0x003064FF,
            0x7F60A0FF, 0x280000FF, 0x003064FF, 0);
        if (vars->sound_slot != -1) {
            handle = (sound_slots_base + (vars->sound_slot << 7));
            if (handle->owner == shot && handle->state) sound_stop(vars->sound_slot);
        }
        now = frame_counter;
        vars->sound_slot = -1;
        if (now + homing_shot_hit_sound_interval < homing_shot_hit_sound_next) homing_shot_loop_sound_end = -1;
        if (homing_shot_hit_sound_next < now || count) {
            moby_play_sound(1, 0, shot);
            homing_shot_hit_sound_next = frame_counter + homing_shot_hit_sound_interval;
        }
        moby_remove(shot);
        return;
    }
no_collision:
    {
        if (!vars->trail_handle) {
            if (vars->target_moby && vars->target_moby == hero_moby[0]) { color = 0x7F0000FF; scale = 3.0f; }
            else { color = 0x7F10203F; scale = 2.25f; }
            qzero(&w.temp);
            w.temp.x = -1.2f;
            vars->trail_handle = particle_spawn_on_moby(&w.temp, shot, color, -1, 1, -1, 0, shot->draw_dist, 0, 0, scale * 210000.0f, -0.1f, 1.0f);
        }
        homing_shot_particles(shot, vars, &w.next);
        *(vu0_q *)&shot->position = w.next;
    }
}
/* localdecomp:end func_L01_003DBC80 */

/* localdecomp:start func_L01_003DC268 */
typedef struct {
    vu0_q direction;
    f32 damage;
    s32 ticks;
    s32 target_moby;
    s32 trail_handle;
    f32 speed;
    s32 owns_sound;
    s32 sound_slot;
} Vars;
typedef struct {
    u8 pad0[16];
    vu0_q position;
    u8 pad20[4];
    u8 *cls;
    u8 pad28[4];
    f32 scale;
    u8 opacity;
    u8 mode;
    u16 flags;
    u16 mode_flags;
    u8 pad_36[0x32];
    Vars *vars;
    u8 pad6C[0x4C];
    void *parent;
    u8 padBC[4];
    u8 matrix[0x30];
    f32 rotation[4];
} HomingShotMoby;
extern s32 homing_shot_life_max;
extern s32 homing_shot_life_min;
extern s32 homing_shot_loop_sound_window;
__asm__(".extern D_L01_001DF4F8, 4");
__asm__(".extern D_L01_001DF4FC, 4");
__asm__(".extern D_L01_001DF528, 4");
__asm__(".extern D_L01_001DF52C, 4");
/* Spawns a class 0x1D84 homing shot at pos with the given velocity and damage, homing on the
   moby target (0 for none). Only the first shot in each time window is marked to play the
   looping sound. Returns the shot, or 0 if no moby slot was free. */
HomingShotMoby *homing_shot_spawn(void *parent, s32 target, vu0_q *pos, f32 *velocity, f32 damage) {
    extern struct Moby *moby_spawn(s32, s32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern f32 vec_length(void *);
    extern s32 rand_int(s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_update_bounds(void *);
    struct Moby *shot;
    Vars *vars;
    s32 end;
    s32 now;
    shot = moby_spawn(7556, 128);
    if (shot) {
        vars = shot->pvar;
        shot->parent = parent;
        vars->target_moby = target;
        shot->update_dist = 255;
        shot->draw_dist = 128;
        shot->in_view = 1;
        shot->scale = ((struct MobyClass *)shot->pclass)->scale * 0.75f;
        *(vu0_q *)&shot->position = *pos;
        shot->rotation.y = -fast_atan2(vec_length_xy(velocity), velocity[2]);
        shot->rotation.z = fast_atan2(velocity[0], velocity[1]);
        mat3_from_euler_vu0(&shot->matrix[0], &shot->rotation.x);
        vars->direction = *(vu0_q *)velocity;
        vars->speed = vec_length(velocity);
        vars->damage = damage;
        if (vars->target_moby) vars->ticks = homing_shot_life_max * 2;
        else vars->ticks = rand_int(homing_shot_life_min, homing_shot_life_max);
        now = frame_counter;
        vars->sound_slot = -1;
        vars->trail_handle = 0;
        end = now + homing_shot_loop_sound_window;
        if (end < homing_shot_loop_sound_end) homing_shot_loop_sound_end = -1;
        if (homing_shot_loop_sound_end < now) {
            vars->owns_sound = 1;
            homing_shot_loop_sound_end = end;
        } else vars->owns_sound = 0;
        moby_set_state(shot, 1, -1);
        moby_update_bounds(shot);
    }
    return shot;
}
/* localdecomp:end func_L01_003DC268 */

/* localdecomp:start func_L01_003DC400 */
#include "vu0.h"
extern f32 homing_shot_trail_length_scale;
__asm__(".extern D_L01_001DF518, 4");
/* Emits the homing shot's trail particles behind it and between its previous position and now,
   with an extra bright one while it homes on `hero_moby`. */
void homing_shot_particles(struct Moby *shot, struct HomingShotVars *vars, void *previous_position) {
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length(void *);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range(f32, f32);
    extern void particle_spawn_smoke(void *, s32, void *, s32, s32, f32, f32, f32, f32);
    extern void particle_spawn_growing_puff(void *, void *, s32, s32, s32, f32);
    vu0_v4 old, velocity, pos, delta;
    s32 shade, color, choice, rgb, blue, low, high;
    f32 length;
    f32 size;
    *(vu0_q *)&old = *(vu0_q *)previous_position;
    pos = shot->position;
    vec_scale(&pos, &shot->matrix[0], -1.2f);
    vec_add_ab(&pos, &pos, &shot->position);
    length = vec_length(vars);
    vec_scale(&velocity, &shot->matrix[0], length * homing_shot_trail_length_scale);
    shade = rand_int(32, 64);
    { s32 red = shade + 8;
    s32 green = shade << 8;
    green |= 0x7F000000;
    red <<= 16;
    red |= green;
    color = red | shade; }
    choice = rand_int(0, 2) - 1;
    particle_spawn_smoke(&pos, choice, &velocity, color, 0, 0.25f, 0.8f, 1.01f, rand_range(1.5f, 2.0f) * 210000.0f);
    vec_sub_ba(&delta, &shot->position, &old);
    vec_scale(&delta, &delta, 0.5f);
    vec_add_ab(&pos, &pos, &delta);
    shade = rand_int(64, 128);
    low = (shade << 8) | 0x40000000;
    rgb = (shade << 16) | low;
    color = rgb | shade;
    size = rand_range(2.0f, 2.5f) * 210000.0f;
    particle_spawn_growing_puff(&pos, &velocity, color, 0x101010, (rand_int(25, 30) * 5 + 2) / 6, size);
    if (vars->target_moby != 0 && vars->target_moby == hero_moby[0]) {
        color = rgb | (shade << 1);
        size = rand_range(2.5f, 3.0f) * 210000.0f;
        particle_spawn_growing_puff(&pos, &velocity, color, 0x101010, (rand_int(25, 30) * 5 + 2) / 6, size);
    }
}
/* localdecomp:end func_L01_003DC400 */

/* localdecomp:start func_L01_003DC690 */
#include "vu0.h"
/* Turns the moby's pitch and yaw toward the target point by at most rate, rebuilds its matrix
   and writes its forward axis times the speed (velocity_out+0x20) into velocity_out as the new
   velocity. A point less than 3 units above makes it pitch to -90 degrees (probably straight
   up). */
void turn_toward_point(struct Moby *moby, struct MiniturretVars *velocity_out, vu0_q *target, f32 max_turn) {
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 StepAngleTowardTarget(void *, s32, f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void vec_scale(void *, void *, f32);
    vu0_v4 pos;
    vu0_v4 delta;
    f32 pitch;
    f32 yaw;
    pos = *(vu0_v4 *)target;
    vec_sub_ba(&delta, &pos, &moby->position);
    if (delta.z < 3.0f) pitch = -DEG_TO_RAD(90.0f);
    else pitch = -fast_atan2(vec_length_xy(&delta), delta.z);
    StepAngleTowardTarget(&moby->rotation.y, 0, pitch, max_turn);
    yaw = fast_atan2(delta.x, delta.y);
    StepAngleTowardTarget(&moby->rotation.z, 0, yaw, max_turn);
    mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    vec_scale(velocity_out, moby->matrix, velocity_out->unk_20.x);
}
/* localdecomp:end func_L01_003DC690 */

/* localdecomp:start func_L01_003DC780 */
extern struct Hero hero_003DC780;
extern f32 homing_shot_turn_rate_hero;
extern f32 homing_shot_turn_rate;
__asm__(".extern D_L01_001DF520, 4");
__asm__(".extern D_L01_001DF524, 4");
__asm__(".extern D_L01_001DF510, 4");
__asm__(".extern D_L01_001DF50C, 4");
extern void turn_toward_point(struct Moby *, struct MiniturretVars *, vu0_q *, f32);
typedef struct {
    vu0_v4 direction;
    f32 life;
    s32 ticks;
    u8 *target;
    s32 state;
    f32 speed;
} Vars_003DC780;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} GravityTurnsCheckState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} Vars_003DC780Target;


/* Steers the homing shot. With no target it pitches up and flies along its nose. With one it
   leads the aim with a gravity-style drop, drops a dead or removed target, and turns toward the
   aim point; the hero and other targets use different turn rates. */
void homing_shot_steer(void *shot_object, struct HomingShotVars *vars_data) {
    struct Moby *shot = shot_object;
    Vars_003DC780 *vars = vars_data;
    extern f32 StepAngleTowardTarget(void *, s32, f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_distance(void *, void *);
    extern f32 vec3_dot(void *, void *);
    extern s32 moby_damage_record_003DC780(u8 *);
    extern s32 rand_int(s32, s32);
    vu0_v4 gravity, delta, target, copy, half;
    vu0_v4 origin, origin_copy, aim_direction, hero_direction;
    GravityTurnsCheckState *state;
    f32 turn_rate;
    u8 *locked_target = vars->target;

    if (locked_target == 0) {
        turn_rate = hero_moby[0] ? homing_shot_turn_rate : homing_shot_turn_rate_hero;
        StepAngleTowardTarget(&shot->rotation.y, 0, -1.5707964f, turn_rate * 0.5f);
        mat3_from_euler_vu0(shot->matrix, &shot->rotation);
        vec_scale(vars, shot->matrix, vars->speed);
        return;
    }
    if (locked_target == (u8 *)hero_003DC780.body_moby) {
        if (hero_003DC780.health <= 0) {
            vars->target = 0;
            return;
        }
        qzero(&gravity);
        gravity.z = -0.120000005f;
        {
            f32 distance = vec_distance(&hero_003DC780.body_center, &shot->position);
            vec_scale(&delta, &gravity, distance / vars->speed);
        }
        vec_add_ba(&target, &hero_003DC780.body_center, &delta);
        vec_scale(&half, hero_003DC780.body_moby->matrix, 0.5f);
        {
            vu0_q aim, half_velocity, position;

            __asm__("lqc2 %0, %1" : "=j"(aim) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(half_velocity) : "m"(half));
            __asm__("vadd.xyz %0, %0, %1" : "+j"(half_velocity) : "j"(aim));
            __asm__("lqc2 %0, %1" : "=j"(position) : "m"(shot->position));
            __asm__("sqc2 %2, %0\n\tsqc2 %3, %1"
                : "=m"(origin), "=m"(target)
                : "j"(position), "j"(half_velocity));
        }
        /* Compare headings from the projectile to the predicted and current hero positions. */
        vec_copy(&hero_direction, &hero_003DC780.body_center);
        __asm__(
            "lqc2 $vf1, %3\n\t"
            "lqc2 $vf2, %4\n\t"
            "sqc2 $vf2, %0\n\t"
            "lqc2 $vf2, %2\n\t"
            "vsub.xyz $vf2, $vf1, $vf2\n\t"
            "sqc2 $vf2, %1"
            : "=m"(origin_copy), "=m"(aim_direction)
            : "m"(origin), "m"(target), "m"(shot->position)
            : "vf1", "vf2");
        __asm__(
            "lqc2 $vf1, %0\n\t"
            "lqc2 $vf2, %4\n\t"
            "vsub.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0\n\t"
            "lqc2 $vf1, %5\n\t"
            "sqc2 $vf1, %1\n\t"
            "lqc2 $vf2, %0\n\t"
            "sqc2 $vf2, %2"
            : "=m"(hero_direction), "=m"(delta), "=m"(gravity)
            : "m"(hero_direction), "m"(origin_copy), "m"(aim_direction)
            : "vf1", "vf2");
        if (vec3_dot(&delta, &gravity) < 0.3f) {
            target = hero_003DC780.body_center;
        }
    } else {
        state = (u8 *)moby_damage_record_003DC780(locked_target);
        if (state && *(f32 *)state <= 0.0f) {
            vars->target = 0;
            return;
        }
        if (vars->target == 0 || vars->target[0x20] == 0xFE || vars->target[0x20] == 0xFD) {
            vars->target = 0;
            return;
        }
        *(vu0_q *)&target = ((Vars_003DC780Target *)vars->target)->unk_10;
        if (state) {
            target.z += state->scale;
        }
        qzero(&gravity);
        gravity.z = -0.120000005f;
        {
            f32 distance = vec_distance(&target, &shot->position);
            vec_scale(&delta, &gravity, distance / vars->speed);
        }
        vec_add_ab(&target, &target, &delta);
    }
    vec_sub_ab(&delta, &target, &shot->position);
    if (((struct Moby *)vars->target)->position.z - 10.0f < shot->position.z) {
        if (vars->ticks > homing_shot_near_life_max) {
            vars->ticks = rand_int(homing_shot_near_life_min, homing_shot_near_life_max);
        }
    } else if (target.z < shot->position.z) {
        vars->target = 0;
    }
    copy = target;
    if (vars->target == (u8 *)hero_003DC780.body_moby) {
        turn_rate = homing_shot_turn_rate_hero;
    } else {
        turn_rate = homing_shot_turn_rate;
    }
    turn_toward_point(shot, vars, (vu0_q *)&copy, turn_rate);
}
/* localdecomp:end func_L01_003DC780 */

/* localdecomp:start func_L01_003DCAA0 */
typedef struct {
    f32 pos[3];
    u8 *owner;
    vu0_q trail[4];
    vu0_q sun_point;
    u8 *target;
    f32 aim_height;
    f32 speed, turn, spin_rate;
    u16 timer;
    u8 unk_76, unk_77;
    f32 spin;
    u8 unk_7C[4];
    vu0_q basis;
    vu0_q dir;
    s32 sound;
    s32 handle;
    s32 life1, life2;
    u8 unk_B0[0x0C];
    s32 sun_pending;
} RynoMissileV2SpawnVars;


#include "structs/weapon.h"

extern struct Hero hero_003DCAA0;
extern struct CameraPosition camera_position_003DCAA0;
extern vu0_v4 coll_hit_point_l01;
extern s16 projectile_moby_list[] __attribute__((section(".sdata")));
extern struct WeaponRow weapon_table_l01_003DCAA0[];
extern void vec3_cross(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} GravityTurnsCheckOrigin;


/*
 * Spawns the RY3NO's V2 missile (class 0x1DCE) at the given origin and returns it, or 0. The
 * launch orientation depends on how the hero is aiming and whether there is a target; the missile
 * starts after a short random delay. aim_height is added to the target's height, and sun_point is
 * stored as the sun point used from weapon level 5 (row level 4). The camera position and axes
 * have the same layout as in `ryno_missile_spawn`.
 */
struct Moby *ryno_missile_v2_spawn(struct RynoMissileV2Owner *owner, GravityTurnsCheckOrigin *origin, u8 *target, u8 *dir, u8 *sun_point, s32 spawn_sun, f32 aim_height) {
    extern struct Moby *moby_spawn(s32, s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_angle(void);
    extern f32 rand_range_signed(f32, f32);
    extern void target_mark_draw(void *, void *, s32);
    extern void moby_update_bounds(struct Moby *);
    extern void append_unique_moby_index(struct Moby *, void *, s32);
    extern s32 projectile_curve_acquire(struct Moby *, s32, f32, f32, f32);
    extern void moby_sounds_stop(struct Moby *, s32);
    vu0_v4 target_pos;
    vu0_v4 start;
    vu0_v4 up_offset;
    vu0_v4 right_offset;
    vu0_v4 trace_end;
    vu0_v4 direction_to_end;
    struct Moby *missile;
    RynoMissileV2SpawnVars *vars;
    s32 random_frames;
    s32 i;
    f32 *src;
    u8 *right;
    u8 *up;
    u8 *forward;

    missile = moby_spawn(0x1DCE, 0xC0);
    if (missile != 0) {
        vars = missile->pvar;
        *(vu0_q *)&missile->position = *(vu0_q *)origin;
        missile->update_dist = 0xFF;
        missile->draw_dist = 0xFF;
        missile->in_view = 1;
        missile->mode_flags |= 0x100;
        missile->state = 0;
        vars->sound = -1;
        random_frames = rand_int(0, 30);
        vars->life1 = (random_frames * 5 + 2) / 6;
        random_frames = rand_int(10, 60);
        vars->sun_pending = spawn_sun;
        vars->life2 = (random_frames * 5 + 2) / 6;
        if (target != 0) {
            target_mark_draw(&target_pos, target, 0);
            vars->target = target;
        } else {
            qzero(&target_pos);
        }
        vars->sun_point = *(vu0_q *)sun_point;
        if (hero_003DCAA0.state == 0x1D) {
            right = missile->matrix;
            up = &missile->matrix[1];
            forward = &missile->matrix[2];
            *(vu0_q *)right = *(vu0_q *)&camera_position_003DCAA0.right;
            *(vu0_q *)up = *(vu0_q *)&camera_position_003DCAA0.unk_30;
            *(vu0_q *)forward = *(vu0_q *)&camera_position_003DCAA0.forward;
            missile->position = camera_position_003DCAA0.pos;
            vec_scale(&start, &camera_position_003DCAA0.forward, -0.2f);
            vec_add_ba(&missile->position, &missile->position, &start);
            vec_scale(&up_offset, &camera_position_003DCAA0.unk_30, -0.25f);
            vec_add_ba(&missile->position, &missile->position, &up_offset);
            vec_scale(&right_offset, &camera_position_003DCAA0.right, 0.0f);
            vec_add_ab(&missile->position, &missile->position, &right_offset);
            if (target) {
                vec_sub_ab(right, &target_pos, &missile->position);
                vec_set_length(right, right, 1.0f);
                vec3_cross(up, right, &hero_003DCAA0.body_moby->matrix[2]);
                vec_set_length(up, up, 1.0f);
                vec3_cross(forward, up, right);
            } else {
                vec_scale(&trace_end, &camera_position_003DCAA0.right, 30.0f);
                vec_add_ab(&trace_end, &camera_position_003DCAA0.pos, &trace_end);
                if (coll_line(&camera_position_003DCAA0.pos, &trace_end, 0, hero_003DCAA0.body_moby, 0)) {
                    trace_end = coll_hit_point_l01;
                }
                vec_sub_ab(&direction_to_end, &trace_end, &missile->position);
                vec_set_length(right, &direction_to_end, 1.0f);
                vec3_cross(up, right, &hero_003DCAA0.body_moby->matrix[2]);
                vec_set_length(up, up, 1.0f);
                vec3_cross(forward, up, right);
            }
        } else if (hero_003DCAA0.gun_points_up == 1) {
            vec_set_length(missile->matrix, &owner->unk_D0, -1.0f);
            vec_scale(&missile->matrix[1], &owner->unk_C0, -1.0f);
            missile->matrix[2] = owner->unk_E0;
        } else if (hero_003DCAA0.look_cam_mode == 1 && target == 0) {
            *(vu0_q *)&missile->matrix[0] = *(vu0_q *)&camera_position_003DCAA0.right;
            *(vu0_q *)&missile->matrix[1] = *(vu0_q *)&camera_position_003DCAA0.unk_30;
            missile->matrix[2] = camera_position_003DCAA0.forward;
        } else if (target != 0) {
            u8 *x = missile->matrix;
            u8 *y = &missile->matrix[1];
            vec_sub_ab(x, &target_pos, &missile->position);
            vec_set_length(x, x, 1.0f);
            vec3_cross(y, x, &hero_003DCAA0.body_moby->matrix[2]);
            vec_set_length(y, y, 1.0f);
            vec3_cross(&missile->matrix[2], y, x);
        } else {
            missile->matrix[0] = hero_003DCAA0.aim_matrix[3];
            vec3_cross(&missile->matrix[1], missile->matrix, &hero_003DCAA0.aim_matrix[2]);
            vec_set_length(&missile->matrix[1], &missile->matrix[1], 1.0f);
            vec3_cross(&missile->matrix[2], &missile->matrix[1], missile->matrix);
        }
        missile->matrix[0].w = missile->matrix[1].w = missile->matrix[2].w = 0.0f;

        vars->owner = owner;
        vars->turn = rand_range(4.0f, 10.0f);
        vars->timer = 0xFA;
        if (weapon_table_l01_003DCAA0[item_weapon_rows[0x97]].level >= 4) {
            vars->timer = 100;
            vars->turn = rand_range(50.0f, 70.0f);
        }
        vars->spin_rate = rand_range_signed(6.0f, 10.0f);
        vars->speed = weapon_table_l01_003DCAA0[item_weapon_rows[0x97]].shot_speed * 0.020000001f * 0.8f;
        vars->spin = rand_angle();
        vars->unk_77 = 1;
        vars->unk_76 = 1;
        vars->basis = *(vu0_q *)&missile->matrix[0];
        vars->dir = *(vu0_q *)dir;
        for (i = 0; i < 4; i++) {
            vars->trail[i] = *(vu0_q *)&missile->position;
        }
        if (target != 0) {
            src = (f32 *)(target + 0x10);
            vars->pos[0] = src[0];
            vars->pos[1] = src[1];
            vars->pos[2] = src[2] + aim_height;
            vars->aim_height = aim_height;
        }
        start = owner->unk_10;
        start.z = origin->unk_08;
        if (coll_line(&start, origin, 0, (u8 *)hero_003DCAA0.body_moby, 0) != 0) {
            missile->class_byte = 1;
            missile->position = coll_hit_point_l01;
        }
        moby_update_bounds(missile);
        append_unique_moby_index(missile, projectile_moby_list, 0x1F);
        vars->handle = projectile_curve_acquire(missile, 0, 1.0f, 1.0f, 1.0f);
        missile->scale = missile->scale * 2.5f;
        missile->collision = 0;
        missile->mode_flags = (missile->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(missile, 1);
    }
    return missile;
}
/* localdecomp:end func_L01_003DCAA0 */

LINKER_REMNANT("asm/levels", func_L01_003DD0F0);

/* localdecomp:start func_L01_003DD0F8 */
#include "structs/weapon.h"
typedef vu0_v4 V_003DD0F8;
typedef struct {
    u8 pad_0[0x10];
    V_003DD0F8 pos;
    u8 state;
    u8 pad_21[0x31 - 0x21];
    u8 unk_31;
    u8 pad_32[0x34 - 0x32];
    u16 flags;
} Tg_003DD0F8;
typedef struct {
    f32 aim_x, aim_y, aim_z;
    struct Moby *owner;   /* 0x0C */
    vu0_q hist[4];      /* 0x10 */
    V_003DD0F8 sun;          /* 0x50 */
    Tg_003DD0F8 *target;     /* 0x60 */
    u8 pad_64[4];
    f32 speed;               /* 0x68 */
    f32 turn;                /* 0x6C */
    f32 spin_rate;           /* 0x70 */
    s16 timer;               /* 0x74 */
    u8 pad_76;
    u8 trail;                /* 0x77 */
    f32 spin;                /* 0x78 */
    u8 pad_7C[4];
    vu0_q dir;          /* 0x80 */
    u8 pad_90[0x10];
    s32 sound;               /* 0xA0 */
    s32 shadow;              /* 0xA4 */
    s16 life;                /* 0xA8 */
    u8 pad_AA[0xBC - 0xAA];
    s32 sun_pending;         /* 0xBC */
} RynoMissileV2Vars;
typedef struct {
    V_003DD0F8 dir;
    s32 moby;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    s16 oclass;
    f32 damage;
    s32 unk_20;
    u8 pad_24[0xC];
} Dmg;
typedef struct {
    u8 pad_0[0x18];
    void *moby;
    s32 unk_1C;
    vu0_q pos;
    u8 pad_30[0x10];
    V_003DD0F8 normal;
} Hit;
extern Hit coll_result;
extern V_003DD0F8 camera_position_003DD0F8;
extern struct Hero hero_003DD0F8;
extern Snd80 sound_slots_base_003DD0F8[];
extern struct WeaponRow weapon_table_l01_003DD0F8[];

/* Copies one 16-byte vector from s to d. */
static __inline__ void qcopy_003DD0F8(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/*
 * The v1 missile's update (`ryno_missile_update`) with the trail history, the sun spawn and the
 * seeker blast.
 */
void ryno_missile_v2_update(struct Moby *m) {
    extern void gravity_direction(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    
    extern void vec3_lerp(void *, void *, void *, f32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern f32 angle_add(f32, f32);
    extern f32 vec_distance(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern void ryno_sun_spawn(void *);
    extern void RemoveMobyFromIndexList(void *, s16 *);
    extern void moby_tail_point();
    extern void ryno_missile_v2_draw();
    extern void draw_callback_add(void *, void *);
    extern void ryno_missile_v2_puffs();
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 vec3_dot(void *, void *);
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern void ryno_seeker_blast();
    extern void projectile_curve_release(s32);
    extern void moby_remove(void *);
    extern s32 timer_tick_short(s16 *);
    extern f32 vec_distance_xy(void *, void *);
    extern void sound_stop(s32);
    V_003DD0F8 start;
    V_003DD0F8 out[2];
    V_003DD0F8 q;
    V_003DD0F8 d;
    V_003DD0F8 e;
    V_003DD0F8 f;
    Dmg dmg;
    V_003DD0F8 dir;
    V_003DD0F8 n;
    V_003DD0F8 v;
    void *skip;
    RynoMissileV2Vars *w;
    Tg_003DD0F8 *t;
    struct DamageRecord *info;
    s32 ok;
    s32 i;

    w = *(RynoMissileV2Vars **)&m->pvar;
    t = w->target;
    *(vu0_q *)&start = *(vu0_q *)&m->position;
    skip = 0;
    gravity_direction(&*(vu0_q *)&m->position, out, 1);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position);
    }
    if (timer_tick(&w->life) == 0) {
        *(vu0_q *)&m->position = *(vu0_q *)&w->owner->position;
        return;
    }
    for (i = 3; i > 0; i--) {
        vec3_lerp(&w->hist[i], &w->hist[i], &w->hist[i - 1], 0.2f);
    }
    w->hist[0] = *(vu0_q *)&m->position;
    if (t != 0) {
        info = moby_damage_record(t);
        if ((t->flags & 2) || t->state == 0xFE || t->state == 0xFD || t->unk_31 == 0 || (info != 0 && info->health <= 0.0f)) {
            w->target = 0;
            t = 0;
        }
    }
    projectile_curve_update(w->shadow, &w->dir, 0);
    qcopy_003DD0F8(&m->matrix[0], &w->dir);
    vec3_cross(&m->matrix[1], &m->matrix[0], out);
    vec_set_length(&m->matrix[1], &m->matrix[1], 1.0f);
    vec3_cross(&m->matrix[2], &m->matrix[1], &m->matrix[0]);
    if (t != 0) {
        w->aim_x = out[1].x;
        w->aim_y = out[1].y;
        w->aim_z = out[1].z;
    }
    if (fabs_asm(w->turn) > 0.0031f) {
        q = m->matrix[0];
        quaternion_from_axis_angle(&d, &m->matrix[1], w->turn * DEG_TO_RAD(1.0f));
        quat_rotate_vec(&m->matrix[0], &m->matrix[0], &d);
        quat_rotate_vec(&m->matrix[2], &m->matrix[2], &d);
        quaternion_from_axis_angle(&d, &q, w->spin);
        quat_rotate_vec(&m->matrix[0], &m->matrix[0], &d);
        quat_rotate_vec(&m->matrix[1], &m->matrix[1], &d);
        quat_rotate_vec(&m->matrix[2], &m->matrix[2], &d);
        quaternion_from_axis_angle(&d, &m->matrix[0], w->spin);
        quat_rotate_vec(&m->matrix[1], &m->matrix[1], &d);
        quat_rotate_vec(&m->matrix[2], &m->matrix[2], &d);
        w->spin = angle_add(w->spin, w->spin_rate * DEG_TO_RAD(1.0f));
    }
    m->matrix[0].w = m->matrix[1].w = m->matrix[2].w = 0.0f;
    if (t != 0) {
        vec_scale(&q, &m->matrix[0], w->speed);
        vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &q);
        if (vec_distance(&t->pos, &*(vu0_q *)&m->position) < 5.0f) {
            target_mark_draw(&e, t, 0);
            vec_sub_ab(&d, &e, &*(vu0_q *)&m->position);
            vec_set_length(&q, &d, w->speed);
            vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &q);
            vec_copy_unless_flag(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position);
        }
    } else if ((weapon_table_l01_003DD0F8 + item_weapon_rows[0x97])->level >= 4) {
        vec_scale(&q, &m->matrix[0], w->speed);
        vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &q);
        vec_sub_ab(&d, &w->sun, &*(vu0_q *)&m->position);
        vec_set_length(&q, &d, w->speed);
        vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &q);
        vec_copy_unless_flag(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position);
        if (w->sun_pending != 0) {
            w->sun_pending = 0;
            ryno_sun_spawn(&w->sun);
        }
    } else {
        vec_scale(&q, &m->matrix[0], w->speed);
        vec_add_ab(&*(vu0_q *)&m->position, &*(vu0_q *)&m->position, &q);
    }
    if (((vu0_v4 *) &*(vu0_q *)&m->position)->x < 2.0f || ((vu0_v4 *) &*(vu0_q *)&m->position)->x > 1021.0f || ((vu0_v4 *) &*(vu0_q *)&m->position)->y < 2.0f
        || ((vu0_v4 *) &*(vu0_q *)&m->position)->y > 1021.0f || ((vu0_v4 *) &*(vu0_q *)&m->position)->z < 2.0f || ((vu0_v4 *) &*(vu0_q *)&m->position)->z > 1021.0f) {
        RemoveMobyFromIndexList(m, projectile_moby_list);
        moby_remove(m);
        return;
    }
    moby_tail_point(m, &d);
    if (++w->trail >= 4) {
        draw_callback_add(ryno_missile_v2_draw, m);
    }
    if ((weapon_table_l01_003DD0F8 + item_weapon_rows[0x97])->level >= 2) {
        ryno_missile_v2_puffs(m, &start);
    }
    *(vu0_q *)&e = *(vu0_q *)&m->position;
    vec_scale(&f, out, -0.3f);
    vec_add_ab(&f, &*(vu0_q *)&m->position, &f);
    if (coll_line(&e, &f, 2, 0, 0) != 0) {
        vec_scale(&e, out, 0.3f);
        vec_add_ab(&*(vu0_q *)&m->position, &coll_result.pos, &e);
    }
    dmg.moby = (s32)m;
    dmg.flags = 0x1030000;
    dmg.unk_20 = 1;
    dmg.damage = (weapon_table_l01_003DD0F8 + item_weapon_rows[0x97])->damage;
    if (m->mode_flags & 0x100) {
        dir = q;
    } else {
        dir.x = fast_cos(m->rotation.z);
        dir.y = fast_sin(m->rotation.z);
        dir.z = 0.0f;
    }
    dir.w = 5627.925f;
    dir.z = 1.5f;
    dmg.dir = dir;
    vec_set_length(&dmg.dir, &dmg.dir, 1.0f);
    dmg.dir.w = 5627.925f;
    dmg.unk_18 = 3;
    dmg.oclass = m->oclass;
    dmg.unk_19 = 1;
    if (coll_line(&start, &*(vu0_q *)&m->position, 0, (void *)hero_003DD0F8.body_moby, 0) != 0) {
        if (coll_result.moby != 0) {
            if (coll_result.moby != (void *)hero_003DD0F8.body_moby && coll_result.moby != w->owner) {
                skip = m;
                m->class_byte = 2;
                *(vu0_q *)&m->position = coll_result.pos;
            }
        } else if (coll_result.unk_1C > 0) {
            m->class_byte = 1;
            *(vu0_q *)&m->position = coll_result.pos;
        }
    }
    if (m->class_byte != 0) {
        ok = 1;
        qcopy_003DD0F8(&*(vu0_q *)&m->position, &coll_result.pos);
        gravity_direction(&*(vu0_q *)&m->position, &n, 1);
        if (coll_result.moby != 0 && coll_result.unk_1C <= 0) {
            vec_sub_ab(&v, &camera_position_003DD0F8, &*(vu0_q *)&m->position);
            vec_set_length(&v, &v, 1.0f);
        } else {
            vec_set_length(&v, &coll_result.normal, 1.0f);
            if (fabs_asm(vec3_dot(&v, &n)) >= 0.1f) {
                ok = 0;
            }
        }
        if (ok) {
            raycast_down_height_front(&*(vu0_q *)&m->position, 0, 0, 0.5f);
        }
        ryno_seeker_blast(m, &n, skip);
        RemoveMobyFromIndexList(m, projectile_moby_list);
        projectile_curve_release(w->shadow);
        moby_remove(m);
        return;
    }
    if (timer_tick_short(&w->timer) != 0 || vec_distance_xy(&*(vu0_q *)&m->position, hero_position) > 60.0f) {
        if (w->sound != -1) {
            Snd80 *s = &sound_slots_base_003DD0F8[w->sound];
            if (*(void **)&s->b[0xDC] == m && s->b[0xD0] != 0) {
                sound_stop(w->sound);
            }
        }
        w->sound = -1;
        RemoveMobyFromIndexList(m, projectile_moby_list);
        projectile_curve_release(w->shadow);
        moby_remove(m);
    }
}
/* localdecomp:end func_L01_003DD0F8 */

/* localdecomp:start func_L01_003DD9C8 */
#include "vu0.h"
extern u8 ryno_weapon_row_index[];
extern Row weapon_table_l01[];
extern f32 zero_vector;
/* The RY3NO missile's blast at center: damages a 1.25-unit radius with the current weapon row's
   damage and spawns sparks and five rings. */
void ryno_missile_v2_burst(u8 *missile, f32 *center) {
    extern f32 fast_atan2(f32, f32);
    extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void particle_spawn_burst(void *, s32, s32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 delta;
    f32 velocity[4], point[4];
    f32 heading, speed, pitch, angle;
    Row *row;
    f32 *v, *p;
    s32 spin, i;
    vec_sub_ab(&delta, &camera_position, center);
    heading = fast_atan2(delta.x, delta.y);
    /* `ryno_weapon_row_index` is entry 0x97 of the item weapon rows: the RY3NO's current row. */
    row = &weapon_table_l01[ryno_weapon_row_index[0]];
    ball_damage_pushed(missile, center, 0x08110000, 1.25f, row->scale, 1.0f, 0, 1, 0);
    p = point;
    v = velocity;
    for (i = 0; i < 4; i++) {
        speed = rand_range(0.5f, 1.0f);
        spin = (s32)rand_range_signed(1.0f, 2.0f);
        rand_range(0.05f, 0.2f);
        {
            f32 units = 210000.0f;
            pitch = rand_range(0.0f, 1.3962633609771729f);
            angle = angle_add(heading, rand_range_signed(0.0f, 1.3962633609771729f));
            dir_from_angles(v, speed * 0.020000001f, angle, pitch);
            point[0] = center[0] + rand_range_signed(0.0f, 0.1f);
            point[1] = center[1] + rand_range_signed(0.0f, 0.1f);
            point[2] = center[2] + rand_range_signed(0.0f, 0.1f);
            particle_spawn_ember(p, v, 25, 127, 0x20207F, spin, rand_range(0.05f, 0.2f) * units, 500.0f, 1.0f, 0.0f, 1.0f);
        }
    }
    particle_spawn_burst(center, 66, 0x64A0A0FF, 2, 4, &zero_vector, 0, 1, 6, 1, 0.1f, 1.05f);
    particle_spawn_burst(center, 50, 0x3C0A32F7, 2, 0, &zero_vector, 0, 0, 6, 1, 0.4f, 2.05f);
    particle_spawn_burst(center, 66, 0x320A32F7, 0, 2, &zero_vector, 0, 4, 6, 1, 0.15f, 1.65f);
    particle_spawn_burst(center, 44, 0x3C0014F7, 2, 0, &zero_vector, 3, 0, 6, 1, 0.5f, 2.35f);
    particle_spawn_burst(center, 44, 0x1E0014F7, 1, -2, &zero_vector, 3, 4, 6, 1, 0.3f, 1.75f);
}
/* localdecomp:end func_L01_003DD9C8 */

/* localdecomp:start func_L01_003DDDA8 */
extern struct Hero hero_003DDDA8;
extern struct ItemXp item_xp_003DDDA8;
extern s32 player_bolts[];
extern s32 level_current;
extern u8 moby_kill_counts[];
extern u8 kill_bolt_pct_table_flagged[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table[] __attribute__((section(".sdata")));
extern u8 story_flags[];
extern f32 challenge_mode_bolt_scale_alt;
extern f32 challenge_mode_bolt_scale_by_level[];
extern s32 ball_damage(void *, s32, f32, void *, s32);
extern s32 moby_bolt_pct(u8 *, s32, s32);
extern s32 challenge_mode_active(void);
extern void death_list_add(void *, s32, void *);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern void damage_record_state_set(void);
extern struct DamageRecord *moby_damage_record(void);

/* Returns the weapon table row for the current level of weapon item 0x97. */
static __inline__ Row *row_003DDDA8(void) {
    return &weapon_table_l01[item_weapon_rows[0x97]];
}

/* Multiplies a bolt reward by the multiplier for the current planet, or by `challenge_mode_bolt_scale_alt` on
   planet 7 when the byte at `story_flags`+0x7B is set. */
static __inline__ s32 scale_003DDDA8(s32 n) {
    return (f32)n * ((level_current == 7 && story_flags[0x7B]) ? challenge_mode_bolt_scale_alt : challenge_mode_bolt_scale_by_level[level_current]);
}

/* Handles the RY3NO missile hitting something: damages mobys within 4 units (1 unit when byte 1
   of the weapon row is 4 or more). An enemy that the damage would kill pays out its bolts and is
   marked instead; anything that is not an enemy, or an empty hit, gets the blast effect. */
void ryno_seeker_blast(struct Moby *missile, vu0_q *direction) {
    struct {
        vu0_q impulse;
        RynoSunUpdateDamage damage;
    } work;
    u8 *missile_pos;
    s32 count;
    s32 i;
    f32 radius;

    vec_scale(&work.impulse, direction, -3.0f);
    radius = 4.0f;
    if (row_003DDDA8()->pad[1] >= 4) {
        radius = 1.0f;
    }
    missile_pos = &missile->position;
    count = ball_damage(missile_pos, 16, radius, missile, 0);
    if (count != 0) {
        for (i = 0; i < count; i++) {
            u8 *enemy_data;

            if (ball_touched_mobys[i] == (u8 *)hero_003DDDA8.body_moby || missile->oclass == 0x1A90) {
                continue;
            }
            enemy_data = ((u8 *(*)(void *))moby_damage_record)(ball_touched_mobys[i]);
            if (ball_touched_mobys[i] != 0 && ((struct Moby *)ball_touched_mobys[i])->pclass != 0
                && (*(u8 **)&((struct Moby *)ball_touched_mobys[i])->pclass)[0x46] == 5 && enemy_data != 0 && enemy_data[0xE] != 3) {
                if (*(f32 *)enemy_data > row_003DDDA8()->scale) {
                    work.damage.flags = 1;
                    vec_scale(&work.damage.velocity, &missile->matrix[1], -1.0f);
                    ((vu0_v4 *) &work.damage.velocity)->w = 5627.925f;
                    damage_info_fill_unpushed(&work.damage, ball_touched_mobys[i], 0x110000, row_003DDDA8()->scale);
                    damage_queue(ball_touched_mobys[i], &work.damage);
                } else {
                    s32 bonus = (player_bolts[14] + 49) / 50;
                    u16 id = ((struct Moby *)ball_touched_mobys[i])->uid;
                    s32 bits = moby_kill_counts[((s16)id >> 1) + (level_current << 10)];
                    s32 reward;

                    if (((id & 1) ? bits >> 4 : bits) & 8) {
                        reward = moby_bolt_pct(kill_bolt_pct_table_flagged, ((struct Moby *)ball_touched_mobys[i])->xp, *(s16 *)&((struct Moby *)ball_touched_mobys[i])->uid);
                    } else {
                        reward = moby_bolt_pct(kill_bolt_pct_table, ((struct Moby *)ball_touched_mobys[i])->xp, *(s16 *)&((struct Moby *)ball_touched_mobys[i])->uid);
                    }
                    reward <<= hero_003DDDA8.bolt_mult_exp;
                    if (challenge_mode_active()) {
                        reward = scale_003DDDA8(reward);
                    }
                    item_xp_003DDDA8.bolts += reward + bonus;
                    death_list_add(ball_touched_mobys[i], 2, damage_record_state_set);
                }
            } else if (ball_touched_mobys[i] != 0 && ((struct Moby *)ball_touched_mobys[i])->pclass != 0
                       && (*(u8 **)&((struct Moby *)ball_touched_mobys[i])->pclass)[0x46] == 5 && enemy_data != 0 && enemy_data[0xE] == 3) {
                work.damage.flags = 1;
                vec_scale(&work.damage.velocity, &missile->matrix[1], -1.0f);
                ((vu0_v4 *) &work.damage.velocity)->w = 5627.925f;
                damage_info_fill_unpushed(&work.damage, ball_touched_mobys[i], 0x110000, row_003DDDA8()->scale);
                damage_queue(ball_touched_mobys[i], &work.damage);
            } else {
                ryno_missile_v2_burst(missile, (f32 *)&missile->position);
            }
        }
    } else {
        ryno_missile_v2_burst(missile, (f32 *)missile_pos);
    }
}
/* localdecomp:end func_L01_003DDDA8 */

/* localdecomp:start func_L01_003DE198 */

/* Changes the enemy data byte from 1 or 2 to 2. */
void damage_record_state_set(void) {
    struct DamageRecord *enemy_data = moby_damage_record();
    if (enemy_data != 0 && (u8)(enemy_data->life_state - 1) < 2) {
        enemy_data->life_state = 2;
    }
}
/* localdecomp:end func_L01_003DE198 */

/* localdecomp:start func_L01_003DE1D8 */
#include "vu0.h"
extern s32 D_L01_001DF540;
extern u8 *D_L01_001DF544;
__asm__(".extern D_L01_001DF540, 4");
__asm__(".extern D_L01_001DF544, 4");
/* Draws the missile's exhaust sparks: a string of them from previous_position to its current
   one, more the faster it flies. */
void ryno_missile_v2_puffs(struct Moby *missile, vu0_q *previous_position) {
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 random_next(void);
    extern struct Particle *particle_spawn_ember_003DE1D8(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 start;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 step;
    f32 speed;
    struct RynoMissileV2Vars *vars;
    s32 count, i;
    *(vu0_q *)&start = *previous_position;
    vars = missile->pvar;
    speed = vars->speed;
    position = start;
    vec_sub_ab(&step, &missile->position, &start);
    count = (s32)(speed / 0.1f) / 4;
    vec_set_length(&step, &step, speed / count);
    for (i = 0; i < count; i++) {
        s32 kind = (s32)rand_range_signed(1.0f, 3.0f);
        s32 life;
        s32 texture;
        f32 size;
        u32 color;
        struct Particle *particle;
        f32 r = rand_range(0.2f, 1.0f);
        vec_scale(&velocity, &hero_gravity_down, -(r * 0.020000001415610313f));
        life = rand_int(20, 40);
        size = rand_range(200.0f, 1000.0f);
        if (random_next() & 2) { texture = 80; color = 0x204080; }
        else { texture = 80; color = 0x4080FF; }
        particle = particle_spawn_ember_003DE1D8(&position, &velocity, (life * 5 + 2) / 6, texture, color, kind, 21000.0f, size, 1.0f, 0.0f, 1.0f);
        vec_add_ab(&position, &position, &step);
        if (particle) {
            particle->texture = *(u8 *)((s32)particle_type_textures[D_L01_001DF540] + (s32)D_L01_001DF544);
            particle->blend = texture == 64 ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L01_003DE1D8 */

/* localdecomp:start func_L01_003DE418 */
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Writes to point_out the point 0.1 units behind the moby along its own x axis. */
void moby_tail_point(struct Moby *moby, vu0_q *point_out) {
    vu0_v4 offset;

    *(vu0_q *)&offset = 0;
    offset.x = -0.1f;
    offset.w = 1.0f;
    vec_rotate_by_matrix(&offset, &offset, moby->matrix);
    vec_add_ba(point_out, &offset, &moby->position);
}
/* localdecomp:end func_L01_003DE418 */

/* localdecomp:start func_L01_003DE488 */

extern void moby_tail_point(struct Moby *, vu0_q *);
extern void ryno_tail_draw(vu0_q *, u8 *, s32, s32, f32, f32, f32);
extern void fx_glow_random_roll(vu0_q *, s32, s32);

/* Draw callback of the missile: draws a ribbon through its recent positions and a glow just
   behind it. */
void ryno_missile_v2_draw(struct Moby *missile) {
    vu0_q tail;
    vu0_q position;
    struct RynoMissileV2Vars *vars;

    vars = missile->pvar;
    if (vars != 0) {
        moby_tail_point(missile, &tail);
        position = *(vu0_q *)&missile->position;
        ryno_tail_draw(&position, vars->points, 0x1030FF, 4, 0.0f, 0.85f, 0.25f);
        fx_glow_random_roll(&tail, 0x2040FF, 0);
    }
}
/* localdecomp:end func_L01_003DE488 */

/* localdecomp:start func_L01_003DE510 */
typedef union {
    vu0_q q;
    f32 f[4];
} V_3DE510;
typedef struct {
    V_3DE510 pos[4];
    u32 color[4];
    f32 uv[4][2];
    u8 tail[0x20];
} Poly;
/* Draws a camera-facing ribbon from start through the count points, as two layers (a narrow one
   and one twice as wide) that narrow toward the tail. u_offset shifts the texture along it and
   u_step is the texture length per segment. */
void ryno_tail_draw(vu0_q *start_ptr, u8 *points_ptr, s32 color, s32 count, f32 u_offset, f32 width, f32 u_step)
{
    V_3DE510 *start = (V_3DE510 *)start_ptr;
    V_3DE510 *points = (V_3DE510 *)points_ptr;
    extern void fx_quad_setup(void *,s32,s32,s32);
    extern s32 random_next(void);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern void vec4_transform(void *,void *,void *);
    extern void fx_quad_draw(void *,s32,s32);
    V_3DE510 origin;
    Poly outer,inner;
    V_3DE510 matrix[4];
    V_3DE510 offset,offset2;
    s32 i,next;
    s32 bytes;
    f32 u,v,u2,v2;
    origin.q=start->q;
    start=&origin;
    fx_quad_setup(&outer,43,1,128);
    fx_quad_setup(&inner,43,1,128);
    offset2.q=offset.q=0;
    width*=0.25f;
    outer.color[0]=outer.color[1]=color;
    inner.color[0]=inner.color[1]=color;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    offset.f[3]=1.0f;
    offset2.f[3]=1.0f;
    offset.f[2]=width;
    offset2.f[2]=width+width;
    if ((random_next()&1)==0) {
        outer.uv[0][0]=u_offset+0.0f;
        outer.uv[0][1]=0.0f;
        outer.uv[1][0]=u_offset+0.0f;
        outer.uv[1][1]=1.0f;
        outer.uv[2][0]=u_step+u_offset;
        outer.uv[2][1]=0.0f;
        outer.uv[3][0]=u_step+u_offset;
        outer.uv[3][1]=1.0f;
        inner.uv[0][0]=u_offset+0.0f;
        inner.uv[0][1]=0.0f;
        inner.uv[1][0]=u_offset+0.0f;
        inner.uv[1][1]=1.0f;
        inner.uv[2][0]=u_step+u_offset;
        inner.uv[2][1]=0.0f;
        inner.uv[3][0]=u_step+u_offset;
        inner.uv[3][1]=1.0f;
    } else {
        outer.uv[0][0]=u_offset+0.0f;
        outer.uv[0][1]=1.0f;
        outer.uv[1][0]=u_offset+0.0f;
        outer.uv[1][1]=0.0f;
        outer.uv[2][0]=u_step+u_offset;
        outer.uv[2][1]=1.0f;
        outer.uv[3][0]=u_step+u_offset;
        outer.uv[3][1]=0.0f;
        inner.uv[0][0]=u_offset+0.0f;
        inner.uv[0][1]=1.0f;
        inner.uv[1][0]=u_offset+0.0f;
        inner.uv[1][1]=0.0f;
        inner.uv[2][0]=u_step+u_offset;
        inner.uv[2][1]=1.0f;
        inner.uv[3][0]=u_step+u_offset;
        inner.uv[3][1]=0.0f;
    }
    vec_sub_ba(&matrix[0],points,start);
    vec_set_length(&matrix[0],&matrix[0],1.0f);
    vec_sub_ba(&matrix[1],&camera_position,start);
    vec3_cross(&matrix[2],&matrix[1],&matrix[0]);
    i=0;
    bytes=count<<4;
    vec_set_length(&matrix[2],&matrix[2],1.0f);
    vec3_cross(&matrix[1],&matrix[0],&matrix[2]);
    matrix[3].q=start->q;
    outer.pos[0].q=offset.q;
    inner.pos[0].q=offset2.q;
    vec_scale(outer.pos[1].f,outer.pos[0].f,-1.0f);
    vec_scale(inner.pos[1].f,inner.pos[0].f,-1.0f);
    vec4_transform(&outer.pos[0],&outer.pos[0],matrix);
    vec4_transform(&outer.pos[1],&outer.pos[1],matrix);
    vec4_transform(&inner.pos[0],&inner.pos[0],matrix);
    vec4_transform(&inner.pos[1],&inner.pos[1],matrix);
    while (i<count-1) {
        next=i+1;
        vec_sub_ab(&matrix[0],points+i+1,points+i);
        vec_set_length(&matrix[0],&matrix[0],1.0f);
        vec_sub_ab(&matrix[1],&camera_position,points+i);
        vec3_cross(&matrix[2],&matrix[1],&matrix[0]);
        vec_set_length(&matrix[2],&matrix[2],1.0f);
        vec3_cross(&matrix[1],&matrix[0],&matrix[2]);
        offset.f[2]*=0.7f;
        matrix[3].q=points[i].q;
        offset2.f[2]=offset.f[2]+offset.f[2];
        outer.pos[2].q=offset.q;
        inner.pos[2].q=offset2.q;
        vec_scale(outer.pos[3].f,outer.pos[2].f,-1.0f);
        vec_scale(inner.pos[3].f,inner.pos[2].f,-1.0f);
        vec4_transform(&outer.pos[2],&outer.pos[2],matrix);
        vec4_transform(&outer.pos[3],&outer.pos[3],matrix);
        vec4_transform(&inner.pos[2],&inner.pos[2],matrix);
        vec4_transform(&inner.pos[3],&inner.pos[3],matrix);
        u=u_step*(f32)next; v=u+u_step;
        if (u>=1.0f) {u-=1.0f;v-=1.0f;}
                outer.uv[0][0]=u+u_offset;outer.uv[1][0]=u+u_offset;
        outer.uv[2][0]=v+u_offset;outer.uv[3][0]=v+u_offset;
        inner.uv[0][0]=u+u_offset;inner.uv[1][0]=u+u_offset;
        inner.uv[2][0]=v+u_offset;inner.uv[3][0]=v+u_offset;
        fx_quad_draw(&outer,0,0);
        fx_quad_draw(&inner,0,0);
        if (i!=0) {
            outer.color[0]=outer.color[1]=color|0x7F000000;
            inner.color[0]=inner.color[1]=color|0x3F000000;
        }
        i=next;
        outer.pos[0].q=outer.pos[2].q;
        outer.pos[1].q=outer.pos[3].q;
        inner.pos[0].q=inner.pos[2].q;
        inner.pos[1].q=inner.pos[3].q;
        outer.color[2]=outer.color[3]=color|0x7F000000;
        inner.color[2]=inner.color[3]=color|0x3F000000;
    }
    matrix[3].q=((V_3DE510 *)(bytes+(s32)points))[-1].q;
    offset.f[2]*=0.7f;
    offset2.f[2]=offset.f[2]+offset.f[2];
    inner.pos[2].q=offset2.q;
    outer.pos[2].q=offset.q;
    vec_scale(outer.pos[3].f,outer.pos[2].f,-1.0f);
    vec_scale(inner.pos[3].f,inner.pos[2].f,-1.0f);
    vec4_transform(&outer.pos[2],&outer.pos[2],matrix);
    vec4_transform(&outer.pos[3],&outer.pos[3],matrix);
    vec4_transform(&inner.pos[2],&inner.pos[2],matrix);
    vec4_transform(&inner.pos[3],&inner.pos[3],matrix);
    u2=u_step*(f32)(i+1);v2=u2+u_step;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    if (u2>=1.0f) {u2-=1.0f;v2-=1.0f;}
    outer.uv[0][0]=u2+u_offset;outer.uv[1][0]=u2+u_offset;
    outer.uv[2][0]=v2+u_offset;outer.uv[3][0]=v2+u_offset;
    inner.uv[0][0]=u2+u_offset;inner.uv[1][0]=u2+u_offset;
    inner.uv[2][0]=v2+u_offset;inner.uv[3][0]=v2+u_offset;
    fx_quad_draw(&outer,0,0);
    fx_quad_draw(&inner,0,0);
}
/* localdecomp:end func_L01_003DE510 */

/* localdecomp:start func_L01_003DEB40 */
/* Sets up the pvars of the pickup-style glow: four random phases, their rates, timers and sizes. */
void glow_sprites_init(struct Moby *moby) {
    extern s32 rand_below(s32);
    struct GlowSpritesVars *vars = moby->pvar;
    s32 i;
    for (i = 0; i < 4; i++) ((f32 *)vars)[i] = rand_below(255);
    vars->step = -1.0f;
    vars->unk_14 = -2.25f;
    vars->unk_18 = 1.25f;
    vars->unk_1C = 2.5f;
     { s32 j; for (j = 1; j <= 4; j++) ((s32 *)vars->unk_20)[j-1] = (j * 320 - 3) / 6; }
    vars->unk_3C = vars->size = 2.5f;
    vars->unk_38 = vars->unk_34 = 3.0f;
}
/* localdecomp:end func_L01_003DEB40 */

/* localdecomp:start func_L01_003DEC20 */
#include "vu0.h"
/* Draws the four glow sprites just in front of the moby, on the side of the camera, advancing
   each one's phase and color cycle. */
void glow_sprites_draw(struct Moby *moby) {
    extern void vec_set_length(void *, void *, f32);
    extern s32 timer_tick(void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);
    vu0_v4 pos, step;
    GravityTurnsCheckGlowSpritesVars *vars = moby->pvar;
    s32 i;
    s32 color;
    vec_sub_ab(&pos,&camera_position,&moby->position);
    vec_set_length(&pos,&pos,-0.3f);
    vec_set_length(&step,&pos,0.1f);
    vec_add_ba(&pos,&pos,&moby->position);
    for (i = 0; i < 4; i++) {
        vars->phase[i] += vars->step[i];
        if (vars->phase[i] >= 255.0f) vars->phase[i] -= 255.0f;
        else if (vars->phase[i] <= 0.0f) vars->phase[i] += 255.0f;
        if (timer_tick(&vars->timer[i])) vars->timer[i] = 212;
        color = colour_lerp(0x4040FFFF, 0x1040FFFF, fabs_asm(0.5f - (f32)(212 - vars->timer[i]) / 212.0f));
        particle_spawn_still(&pos, color, ((s32)vars->phase[i]) & 255, 53, 1, 2, 0, 0, vars->size[i]);
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L01_003DEC20 */

/* localdecomp:start func_L01_003DEDF8 */
#include "vu0.h"
extern u8 hero_has_nanopak[];
extern u8 nanopak_is_new[];
extern f32 nanopak_pickup_radius;
__asm__(".extern D_L01_001DF548, 4");
/* Update of a collectible: state 0 sets up its glow, removing it if already collected; state 1
   draws it and, when the hero is within `nanopak_pickup_radius`, records it as collected, saves and hides
   it; state 2 waits for the message to close before removing it. */
void glow_collectible_update(struct Moby *moby) {
    extern void glow_sprites_init(struct Moby *);
    extern void moby_remove(struct Moby *);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern void glow_sprites_draw_003DEDF8(struct Moby *);
    extern f32 dist2_xy(void *, void *);
    extern void message_show(s32, s32, s32);
    extern s32 objectives_refresh_all(void);
    extern s32 hud_label_active(s32);
    extern s32 help_show(s32, s32);
    s32 state = moby->state;
    switch (state) {
    case 0:
        glow_sprites_init(moby);
        if (hero_has_nanopak[0]) {
            moby_remove(moby);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        glow_sprites_draw_003DEDF8(moby);
        if (dist2_xy(&moby->position, hero_position) < nanopak_pickup_radius * nanopak_pickup_radius) {
            if (fabs_asm(moby->position.z - hero_position[2]) < nanopak_pickup_radius) {
                message_show(0xAF7, -1, 0);
                hero_has_nanopak[0] = state;
                nanopak_is_new[0] = state;
                objectives_refresh_all();
                moby->in_view = 0;
                moby->mode_flags |= 1;
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (!hud_label_active(0) && help_show(0x1627, 0x138)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L01_003DEDF8 */

/* localdecomp:start func_L01_003DEF68 */
extern struct Hero hero;
extern s32 game_mode_current;
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern void game_mode_push(s32, s32, s32, s32, s32);

/* Moby update: on a button press (the mask at hero+0x1210) while no other game mode is up and
   hero+0x1220 is at least 19, pushes game mode 5. */
void action_button_open_mode_5(struct Moby *moby) {
    if (moby->state == 0) {
        moby->state = 1;
    }
    if (game_mode_current == 0) {
        struct Pad *input = hero_pad;
        if ((input->pressed & hero.item_slots[0].fire_button) != 0) {
            if (hero.item_slots[0].ticks >= 0x13) {
                game_mode_push(5, 1, 4, 0, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_003DEF68 */

/* localdecomp:start func_L01_003DEFE8 */
extern s32 ryno_sun_ray_texture;
__asm__(".extern D_L01_001DF550, 4");
/* Spawns the RY3NO's V5 sun (class 0x1DF6) at position, turned toward the camera, and creates
   its 24 rays. Returns the sun, or 0. */
struct Moby *ryno_sun_spawn(vu0_q *position) {
    extern struct Moby *moby_spawn(s32,s32);
    extern void vec_set_length(void *,void *,f32);
    extern void gravity_direction(void *,void *,s32);
    extern void vec3_cross(void *,void *,void *);
    extern void ryno_sun_ray_init(void *,void *,f32,f32,f32,s32,u32,u32,f32,s32,s32);
    vu0_v4 direction;
    vu0_v4 normal;
    struct Moby *sun=(struct Moby *)moby_spawn(0x1df6,128);
    struct RynoSunVars *vars;
    s32 i;
    if(sun) {
        sun->update_dist=255;
        sun->draw_dist=255;
        sun->state=0;
        *(vu0_q *)&sun->position=*position;
        vars=sun->pvar;
        sun->position.w=1.0f;
        vec_sub_ba(&direction,&camera_position,&sun->position);
        vec_set_length(&direction,&direction,1.0f);
        gravity_direction(&sun->position,&normal,1);
        sun->matrix[0]=direction;
        vec3_cross(&sun->matrix[1],sun->matrix,&normal);
        vec_set_length(&sun->matrix[1],&sun->matrix[1],1.0f);
        vec3_cross(&sun->matrix[2],&sun->matrix[1],sun->matrix);
        sun->matrix[0].w=sun->matrix[1].w=sun->matrix[2].w=0.0f;
        vars->timer_8=53;
        vars->timer_10=25;
        vars->unk_0C=-1;
        vars->unk_14=0;
        sun->state=1;
        vars->unk_18=-1;
        vars->unk_28=0;
        for(i=0;i<24;i++) {
            ryno_sun_ray_init(sun,&sun->position,0.03490658476948738f,0.3f,1.1f,ryno_sun_ray_texture,0x204080ff,0x204080ff,4.0f,255,255);
        }
    }
    return sun;
}
/* localdecomp:end func_L01_003DEFE8 */

/* localdecomp:start func_L01_003DF1B0 */
extern vu0_v4 camera_forward;
extern s32 D_L01_001DF54C;
__asm__(".extern D_L01_001DF54C, 4");
extern u8 ryno_sun_rays[];
extern struct Hero hero_003DF1B0;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ u8 *unk_24;
} GravityTurnsCheckObjects;

/* Returns the weapon table row for the current level of weapon item 0x97. */
static __inline__ Row *row_003DF1B0(void) {
    return &weapon_table_l01[item_weapon_rows[0x97]];
}
/* Update of the RY3NO's sun: draws its rays, flashes the screen, then damages every enemy it can
   find within 60 units (those it would kill are marked rather than damaged), frees the rays and
   removes itself. */
void ryno_sun_update(struct Moby *sun) {
    extern void draw_callback2_add(void (*)(u8 *), void *);
    extern void ryno_sun_rays_draw(struct Moby *);
    extern s32 timer_tick(void *);
    extern void draw_callback_add_003DF1B0(void (*)(u8 *), void *);
    extern void ryno_sun_flash_draw(struct Moby *);
    extern void zero_qwords(void *, s32);
    extern void ReleaseDeadOrExpiredSlots(void *);
    extern u8 *gun_aim_target(void *, void *, s32 *, f32, f32, f32, f32, void *, s32, s32, f32, s32, void *, s32, s32, s32);
    extern struct DamageRecord *moby_damage_record(void);
    extern void vec_scale(void *, void *, f32);
    extern void damage_info_fill_unpushed(void *, void *, s32, f32);
    extern void damage_queue(void *, void *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void death_list_add(void *, s32, void *);
    extern void damage_record_state_set(void);
    extern void moby_remove(struct Moby *);
    struct RynoSunVars *vars = sun->pvar;
    vu0_v4 direction;
    u8 *objects[32];
    RynoSunUpdateDamage damage;
    s32 count;
    s32 i;
    s32 start;
    start = 0;
    if (sun->state != 1) draw_callback2_add(ryno_sun_rays_draw, sun);
    if (sun->state == 1) {
        if (timer_tick(&vars->timer_10)) {
            sun->state = 5;
            vars->unk_04 = (D_L01_001DF54C * 5 + 2) / 6;
        }
    } else if (sun->state == 5) {
        if (timer_tick(&vars->timer_8)) {
            sun->state = 3;
            vars->timer_8 = 53;
        } else draw_callback_add_003DF1B0(ryno_sun_flash_draw, sun);
    } else if (sun->state == 3) {
        {
            vu0_v4 *d = &direction;
            *d = camera_forward;
        }
        zero_qwords(objects, 128);
        ReleaseDeadOrExpiredSlots(sun);
        gun_aim_target(&sun->position, &direction, &count, 4.71238899230957f, 1.3962633609771729f, 60.0f, 0.0f, objects, 32, 0, 0.0f, 0, 0, 1, -1, 0);
        for (i = 0; i < count; i++) {
            u8 *enemy_data = ((u8 *(*)(void *))moby_damage_record)(objects[i]);
            if (objects[i] != 0 && ((GravityTurnsCheckObjects *)objects[i])->unk_24 != 0
                && (((GravityTurnsCheckObjects *)objects[i])->unk_24)[0x46] == 5 && enemy_data != 0 && enemy_data[0xE] != 3) {
                if (*(f32 *)enemy_data > row_003DF1B0()->scale) {
                    damage.flags = 1;
                    vec_scale(&damage.velocity, &sun->matrix[1], -1.0f);
                    ((vu0_v4 *) &damage.velocity)->w = 5627.925f;
                    damage_info_fill_unpushed(&damage, objects[i], 0x110000, row_003DF1B0()->scale);
                    damage_queue(objects[i], &damage);
                } else {
                    class_sound_play(2, 0, (u8 *)hero_003DF1B0.body_moby, 500);
                    death_list_add(objects[i], 4, damage_record_state_set);
                }
            } else if (objects[i] != 0 && ((GravityTurnsCheckObjects *)objects[i])->unk_24 != 0
                       && (((GravityTurnsCheckObjects *)objects[i])->unk_24)[0x46] == 5 && enemy_data != 0 && enemy_data[0xE] == 3) {
                damage.flags = 1;
                vec_scale(&damage.velocity, &sun->matrix[1], -1.0f);
                ((vu0_v4 *) &damage.velocity)->w = 5627.925f;
                damage_info_fill_unpushed(&damage, objects[i], 0x110000, row_003DF1B0()->scale);
                damage_queue(objects[i], &damage);
            }
        }
        {
            s32 n;
            for (n = start; n < 24; n++) {
                ((Spark *)ryno_sun_rays)[n].owner = 0;
            }
        }
        moby_remove(sun);
    }
}
/* localdecomp:end func_L01_003DF1B0 */

/* localdecomp:start func_L01_003DF558 */
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s16 screen_state[];

/* Draw callback of the sun: flashes a full-screen overlay four times, its strength falling as
   the frame count in pvars+8 rises. */
void ryno_sun_flash_draw(struct Moby *sun)
{
    struct RynoSunVars *vars = sun->pvar;
    s32 level;
    s32 rgba;

    level = 0x80 - vars->timer_8 * 2;
    rgba = level << 24 | level << 16 | level << 8 | level;
    packet_set_gs_register(0x42, 0x48);
    fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], rgba);
    fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], rgba);
    fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], rgba);
    fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], rgba);
}
/* localdecomp:end func_L01_003DF558 */

/* localdecomp:start func_L01_003DF620 */
typedef struct {
    /* 0x00 */ u8 p[0x20];
    /* 0x20 */ f32 angle;
    /* 0x24 */ s32 timer;
} RynoSunVars;
typedef struct {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ void *owner;
    /* 0x14 */ u8 p24[4];
    /* 0x18 */ f32 scale;
    /* 0x1C */ u8 p2C[4];
    /* 0x20 */ s32 a, b, c, d;
    /* 0x30 */ f32 width;
    /* 0x34 */ f32 ratio;
    /* 0x38 */ f32 phase;
    /* 0x3C */ u8 unk_3C[0x14];
} RynoSunRay;
__asm__(".extern D_L01_001DF550, 4");
/* Draws the sun's rays: turns each one this sun owns, lengthens it, and shows more of them as
   the timer runs down. */
void ryno_sun_rays_draw(struct Moby *sun) {
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void fx_beam(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, f32);
    vu0_v4 out;
    vu0_v4 origin;
    RynoSunVars *vars;
    RynoSunRay *ray;
    u8 *axis;
    s32 i, count;
    vars = sun->pvar;
    if (vars != 0) {
        count = 0;
        for (i = 0; i < 24; i++) {
            axis = ryno_sun_rays + i * 0x50;
            ray = (RynoSunRay *)(axis + 0x10);
            if (ray->owner != sun) goto next;
            if (count < (120 - vars->timer) / 5) {
                vec_rotate_axis(&ray->position, &ray->position, axis, ray->scale);
                count++;
                ray->phase += 0.06f;
                vec_set_length(&ray->position, &ray->position, ray->phase);
                vec_add_ab(&out, &ray->position, &sun->position);
                origin = sun->position;
                fx_beam(&origin, &out, ryno_sun_ray_texture, 1, ray->width, ray->ratio, ray->a, ray->b, ray->c, ray->d, vars->angle);
            }
        next:;
        }
        vars->angle -= 0.018f;
        if (vars->angle <= -8.0f) vars->angle += 8.0f;
    }
}
/* localdecomp:end func_L01_003DF620 */

/* localdecomp:start func_L01_003DF7A8 */
#include "vu0.h"
/* Claims the first free of 24 ray slots for owner: records its turn angle per frame, sizes,
   colors and length growth, picks a random axis and sets its starting direction across the view.
   Does nothing if all are taken. */
void ryno_sun_ray_init(void *owner, void *origin, f32 turn_step, f32 e, f32 f, s32 mode, u32 a, u32 b, f32 length, s32 c, s32 d) {
    extern void rand_direction(void *, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    vu0_v4 view;
    u8 *axis;
    s32 n;
    RynoSunRay *ray;
    for (n = 0; n < 24; n++) {
        axis = ryno_sun_rays + n * 0x50;
        ray=(RynoSunRay *)(axis+0x10);
        if (!ray->owner) {
            ray->owner=owner;
            ray->scale=turn_step;
            ray->a=a; ray->b=b; ray->c=c; ray->d=d;
            ray->width=e; ray->ratio=f; ray->phase=length;
            *(s32 *)ray->p2C=mode;
            rand_direction(axis,1.0f,1.0f);
            vec_sub_ab(&view,&camera_position,origin);
            vec_set_length(&view,&view,1.0f);
            vec3_cross(ray,axis,&view);
            vec_set_length(ray,ray,length);
            break;
        }
    }
}
/* localdecomp:end func_L01_003DF7A8 */

/* localdecomp:start func_L01_003DF8B8 */
/* Empty draw callback. */
void burst_effect_draw_empty(void) {

}
/* localdecomp:end func_L01_003DF8B8 */

/* localdecomp:start func_L01_003DF8C0 */
extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern struct CameraTransform camera_transform[];
extern vu0_v4 coll_hit_normal;
extern void burst_effect_draw_empty(void);

/* Update of a timed burst effect. While the countdown at pvars+0x10 runs, particular values of
   it (58, 56, 55 and 54) emit different rings, sprays and fans of sparks; then the moby is
   removed. */
void burst_effect_update(struct Moby *effect) {
    extern void moby_carry_pose(u8 *, s32, u8 *, u8 *, u8 *, u8 *);
    extern void moby_carry_delta(u8 *, s32, u8 *, void *);
    extern s32 timer_tick_short(void *);
    extern void moby_remove(struct Moby *);
    extern void rand_direction(void *, f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_angle(void);
    extern f32 rand_range_signed(f32, f32);
    extern s32 particle_spawn_glare(u8 *, void *, s32, f32);
    extern s32 debris_piece_spawn(u8 *, void *, s32, s32, s32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 angle_add(f32, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern s32 coll_sphere_push(void *, f32, s32, s32);
    extern void draw_callback_add(void (*)(void), void *);
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    vu0_v4 zero;
    vu0_v4 p;
    vu0_v4 q20;
    vu0_v4 q30;
    vu0_v4 q40;
    vu0_v4 v50;
    struct BurstEffectRecord *vars = effect->pvar;
    f32 y;
    f32 angle;
    struct Particle *part;
    vu0_v4 *e;

    if (vars->platform != 0) {
        moby_carry_pose(effect, vars->platform, &effect->position, &effect->rotation, &effect->position, &effect->rotation);
    }
    if (timer_tick_short(&vars->timer) == 0) {
    qzero(&zero);
    if (vars->platform != 0) {
        moby_carry_delta(effect, vars->platform, &effect->position, &zero);
    }
    if (vars->timer == 0x3A) {
        for (k = 0; k < vars->unk_32; k++) {
            rand_direction(&p, vars->unk_0C * 0.30000001f, vars->unk_0C * 0.40000004f);
            vec_add_ab(&p, &p, &zero);
            particle_spawn_glare(&effect->position, &p, (rand_int(25, 40) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (vars->timer == 0x38) {
        for (j = 0; j < vars->unk_30; j++) {
            angle = rand_range(0.43633232f, 0.78539819f);
            y = rand_angle();
            dir_from_angles(&p, rand_range(10.0f, 20.0f) * 0.020000001f * vars->unk_0C, y, angle);
            vec_add_ab(&p, &p, &zero);
            debris_piece_spawn(&effect->position, &p, rand_int(100, 125), 2, 0, 1);
        }
    }
    if (vars->timer == 0x37 && vars->unk_3C != 0) {
        angle = rand_angle();
        rand_direction(&p, 1.0f, 1.0f);
        vec_sub_ba(&q20, &camera_transform[current_view_index].pos, &effect->position);
        vec3_cross(&q30, &q20, &p);
        vec_set_length(&q30, &q30, 1.0f);
        for (n = 0; n < 100; n++) {
            s32 a = (s32)rand_range_signed(2.0f, 5.0f);
            vec_rotate_axis(&q40, &q30, &p, angle);
            vec_set_length(&q40, &q40, vars->unk_0C * 0.30000001f);
            part = particle_spawn_sprite(&effect->position, &q40, (rand_int(20, 27) * 5 + 2) / 6, vars->color, a, 0x4F, 0, vars->unk_0C * 231000.0f,
                                     vars->unk_0C * 252000.02f, 0.0f, 1);
            if (part != 0) {
                part->texture = particle_type_textures[0x5C][0];
            }
            angle = angle_add(angle, 0.063466519f);
        }
    }
    if (vars->timer == 0x36 && vars->unk_16 != 0) {
        angle = rand_angle();
        if (coll_sphere_push(&effect->position, 1.0f, 20, hero_moby[0]) != 0) {
            e = &coll_hit_normal;
            p = e[0];
            q20 = e[-2];
        } else {
            rand_direction(&p, 1.0f, 1.0f);
            q20 = effect->position;
        }
        vec_set_length(&p, &p, 0.05f);
        vec_add_ba(&q20, &q20, &p);
        vec_set_length(&p, &p, 1.0f);
        vec_sub_ba(&q30, &camera_transform[current_view_index].pos, &effect->position);
        vec3_cross(&q40, &q30, &p);
        vec_set_length(&q40, &q40, 1.0f);
        if (vars->unk_36 != 0) {
            for (i = 0; i < 100; i++) {
                s32 a = (s32)rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&v50, &q40, &p, angle);
                vec_set_length(&v50, &v50, rand_range(5.0f, 9.0f) * 0.020000001f * vars->unk_0C);
                if (i % 3 == 0) {
                    part = particle_spawn_sprite(&q20, &v50, (rand_int(20, 27) * 5 + 2) / 6, vars->color, a, 0x4F, 0, vars->unk_0C * 231000.0f,
                                             vars->unk_0C * 252000.02f, 0.0f, 1);
                    if (part != 0) {
                        part->texture = particle_type_textures[0x5C][0];
                    }
                }
                angle = angle_add(angle, 0.063466519f);
            }
        } else {
            for (n = 0; n < 100; n++) {
                s32 a = (s32)rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&v50, &q40, &p, angle);
                vec_set_length(&v50, &v50, vars->unk_0C * 0.30000001f);
                part = particle_spawn_sprite(&q20, &v50, (rand_int(20, 27) * 5 + 2) / 6, vars->color, a, 0x4F, 0, vars->unk_0C * 231000.0f,
                                         vars->unk_0C * 252000.02f, 0.0f, 1);
                if (part != 0) {
                    part->texture = particle_type_textures[0x5C][0];
                }
                angle = angle_add(angle, 0.063466519f);
            }
        }
    }
    timer_tick_short(vars->unk_14);
    draw_callback_add(burst_effect_draw_empty, effect);
    } else {
        moby_remove(effect);
    }
}
/* localdecomp:end func_L01_003DF8C0 */

/* localdecomp:start func_L01_003E0058 */
/* Spawns the Infector's blob (class 0x1E05) at position with velocity direction, random rotation
   and a 300-500 tick life (converted to frames). Returns the blob, or 0. */
HomingShotMoby *infector_blob_spawn(vu0_q *position, vu0_q *velocity) {
    extern struct Moby *moby_spawn(s32, s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_angle(void);
    extern void mat3_from_euler_vu0(void *, void *);
    extern f32 rand_range(f32, f32);
    extern void quaternion_from_axis_angle(f32, void *, void *);
    extern s32 projectile_curve_acquire(void *, s32, f32, f32, f32);
    extern void moby_update_bounds(void *);
    struct Moby *blob = moby_spawn(0x1E05, 0x80);
    struct InfectorBlobVars *vars;
    if (blob != 0) {
        blob->state = 0;
        blob->update_dist = blob->draw_dist = 255;
        vars = (struct InfectorBlobVars *)blob->pvar;
        *(vu0_q *)&blob->position = *position;
        *(vu0_q *)&vars->velocity = *velocity;
        vars->timer_20 = (rand_int(300, 500) * 5 + 2) / 6;
        blob->mode_flags |= 0x100;
        blob->rotation.x = rand_angle();
        blob->rotation.y = rand_angle();
        blob->rotation.z = rand_angle();
        blob->opacity = 64;
        mat3_from_euler_vu0((u8 *)blob + 0xC0, (u8 *)blob + 0xF0);
        quaternion_from_axis_angle(rand_range(0.05235988f, 0.10471976f), vars->axis, (u8 *)blob + 0xD0);
        blob->scale = ((struct MobyClass *)blob->pclass)->scale * rand_range(0.25f, 0.3f);
        vars->curve = projectile_curve_acquire(blob, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(blob);
    }
    return blob;
}
/* localdecomp:end func_L01_003E0058 */

/* localdecomp:start func_L01_003E01B8 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;
    u8 *owner;
    s32 flags;
    u8 b8;
    u8 b9;
    u16 type;
    f32 scale;
    s32 i10;
} Hit_003E01B8;
extern Vec3f D_L01_001DF580;
extern f32 infector_blob_radius;
__asm__(".extern D_L01_001DF564, 4");
extern f32 infector_blob_bounce;
__asm__(".extern D_L01_001DF558, 4");
extern f32 D_L01_001DF568;
__asm__(".extern D_L01_001DF568, 4");
extern s32 infector_infected_count;
extern s32 challenge_current_index;
extern u8 kill_bolt_pct_table[];
extern u8 kill_bolt_pct_table_flagged[];
extern GravityTurnsCheckHelp help_slots;
extern u8 item_xp[];

extern struct Hero hero_003E01B8;

/* Multiplies a bolt reward by the planet's multiplier, or by `challenge_mode_bolt_scale_alt` on planet 7 when the
   byte at `story_flags`+0x7B is set. */
static __inline__ s32 scale_003E01B8(s32 n) {
    return (f32)n * ((level_current == 7 && story_flags[0x7B]) ? challenge_mode_bolt_scale_alt : challenge_mode_bolt_scale_by_level[level_current]);
}

/* Stores in q+0x38 the row damage of weapon w divided by the enemy's health (q+0), times t. */
static __inline__ void timer_003E01B8(struct InfectorBlobRecord *q, s32 w, f32 t) {
    Row *row = &weapon_table_l01[item_weapon_rows[w]];
    q->unk_38 = (s32)(row->scale / q->health * t);
}

/* Marks an enemy as infected (q+0x2F), counts it, shows help message 0x1518 once six are
   counted, and sets its timer. */
static __inline__ void mark_003E01B8(struct InfectorBlobRecord *q, s32 w) {
    extern void help_show(s32, s32);

    q->infected = 1;
    infector_infected_count++;
    if (help_slots.active == 0 && infector_infected_count >= 6) {
        help_show(0x1518, 0x123);
    }
    timer_003E01B8(q, w, 600.0f);
}

/* Same as scale_003E01B8, with the flag byte read through a pointer. */
static __inline__ s32 scaleh_003E01B8(s32 n) {
    return (f32)n * ((level_current == 7 && *(story_flags + 0x7B)) ? challenge_mode_bolt_scale_alt : challenge_mode_bolt_scale_by_level[level_current]);
}


/* Adds to the counter word w at `item_xp` the bolts for enemy o, using the larger table when
   its bit in the planet's kill record is set, times the hero's shift and the planet multiplier. */
static __inline__ void boltsh_003E01B8(struct Boltsh003E01B8Record *o, s32 w) {
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    s32 bolts;
    s32 bonus = (player_bolts[14] + 49) / 50;
    s32 bits = moby_kill_counts[(o->uid >> 1) + (level_current << 10)];

    if ((((u16)o->uid & 1) ? bits >> 4 : bits) & 8) {
        bolts = moby_bolt_pct(kill_bolt_pct_table_flagged, o->unk_B6, o->uid);
    } else {
        bolts = moby_bolt_pct(kill_bolt_pct_table, o->unk_B6, o->uid);
    }
    bolts <<= hero_003E01B8.bolt_mult_exp;
    if (challenge_mode_active() != 0) {
        bolts = scaleh_003E01B8(bolts);
    }
    ((s32 *)item_xp)[w] += bolts + bonus;
}

/* Adds to the counter word w at `item_xp` the bolts for enemy o, scaled by the hero's shift and
   the planet multiplier. */
static __inline__ void bolts_003E01B8(struct Bolts003E01B8Record *o, s32 w) {
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    s32 bolts;
    s32 bonus = (player_bolts[14] + 49) / 50;
    u16 id = (u16)o->uid;
    s32 bits = moby_kill_counts[((s16)id >> 1) + (level_current << 10)];

    if (((id & 1) ? bits >> 4 : bits) & 8) {
        bolts = moby_bolt_pct(kill_bolt_pct_table_flagged, o->unk_B6, o->uid);
    } else {
        bolts = moby_bolt_pct(kill_bolt_pct_table, o->unk_B6, o->uid);
    }
    bolts <<= hero_003E01B8.bolt_mult_exp;
    if (challenge_mode_active() != 0) {
        bolts = scale_003E01B8(bolts);
    }
    ((s32 *)item_xp)[w] += bolts + bonus;
}

/* Pays the reward for infecting enemy o, unless q+0x35 is set or its class is on the exclusion
   list: in the modes below 41 (except 9) it adds `challenge_kill_bolts`'s amount, otherwise the
   enemy's bolts. */
static __inline__ void reward_003E01B8(struct InfectorBlobRecord *q, struct Moby *o, s32 w) {
    extern s32 challenge_kill_bolts(void);
    s32 mode;

    if (q->unk_35 != 0) {
        return;
    }
    if (o->oclass == 0x19DF || o->oclass == 0x19F1 || o->oclass == 0x1BC5 ||
        o->oclass == 0x1A18 || o->oclass == 0x1A1C || o->oclass == 0x1A1F ||
        o->oclass == 0x1A13 || o->oclass == 0x1666 || o->oclass == 0x1AFD ||
        o->oclass == 0x1A0A || o->oclass == 0x16CB || o->oclass == 0x1BD9) {
        return;
    }
    mode = challenge_current_index;
    if ((u32)mode < 41) {
        if (mode != 9) {
            ((s32 *)item_xp)[w] += challenge_kill_bolts();
        }
        return;
    }
    if (mode == 9) {
        return;
    }
    boltsh_003E01B8(o, w);
}

/* Same as reward_003E01B8, for the enemy at index i of the damage list. */
static __inline__ void rewardk_003E01B8(struct InfectorBlobRecord *q, struct Moby *o, s32 i, s32 w) {
    extern s32 challenge_kill_bolts(void);
    s32 mode;

    if (q->unk_35 != 0) {
        return;
    }
    if (o->oclass == 0x19DF || o->oclass == 0x19F1 || o->oclass == 0x1BC5 ||
        o->oclass == 0x1A18 || o->oclass == 0x1A1C || o->oclass == 0x1A1F ||
        o->oclass == 0x1A13 || o->oclass == 0x1666 || o->oclass == 0x1AFD ||
        o->oclass == 0x1A0A || o->oclass == 0x16CB || o->oclass == 0x1BD9) {
        return;
    }
    mode = challenge_current_index;
    if ((u32)mode < 41) {
        if (mode != 9) {
            ((s32 *)item_xp)[w] += challenge_kill_bolts();
        }
        return;
    }
    if (mode == 9) {
        return;
    }
    bolts_003E01B8(ball_touched_mobys[i], w);
}

/* factor = 1.5f is set before the radius test as in `bouncer_bomblet_update` (L01_0031E788.c): the constant
 * pseudo set in another block is moved next to its use by local-alloc and takes $f0 first. The timer reads
 * the weapon row through a pointer, as the file's `ryno_missile_v2_burst` family does. `ball_damage_pushed` returns
 * s32 (its last call's result); the file declares it void, so it is called through an alias here. */
void infector_blob_update(struct Moby *blob) {
    extern void gravity_direction(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick(void *);
    extern s32 timer_tick_short(void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_curve_release(s32);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec3_cross(void *, void *, void *);
    extern f32 vec_distance(void *, void *);
    extern void quat_rotate_vec(void *, void *, void *);
    extern void projectile_gravity(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 shot_bounce_resolve(void *, s32);
    extern s32 material_class(s32);
    extern s32 ball_damage(void *, s32, f32, void *, s32);
    extern s32 moby_is_class_500_to_540(void *);
    extern f32 rand_range_signed(f32, f32);
    extern void quaternion_from_axis_angle(f32, void *, void *);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern void rand_direction(void *, f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern s32 ball_damage_pushed_003E01B8(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern struct Particle *particle_spawn_bubble(void *, void *, s32, f32, f32);
    extern void particle_spawn_spark(void *, void *, s32, f32, f32);
    extern void moby_remove(void *);
    extern void blob_shadow_add(void *, f32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void infector_blob_particles(void *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void infector_blob_gas(void *);
    vu0_v4 up;
    vu0_v4 old;
    Vec3f ext;
    InfectorBlobSweep sweep;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    struct InfectorBlobVars *vars = blob->pvar;
    s32 hits, kind, i, kill;
    f32 radius, factor;
    struct Particle *p;

    gravity_direction(&blob->position, &up, 1);
    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(&blob->position, &blob->position);
    }
    timer_tick(&vars->timer_2C);
    if (blob->state == 0) {
        old = blob->position;
        vec_add_ab(&blob->position, &blob->position, vars);
        projectile_curve_update(vars->curve, vars, 0);
        vec_set_length(vars, vars, vec_length(vars) * 0.995f);
        projectile_gravity(&blob->position, vars, 0.00584f);
        ext = D_L01_001DF580;
        factor = 1.5f;
        radius = infector_blob_radius;
        if (level_current == 19) {
            radius *= 3.5f;
        }
        sweep.from = old;
        sweep.position = blob->position;
        sweep.vel = vars->velocity;
        sweep.ext = &ext;
        sweep.n = 3;
        sweep.radius = radius;
        sweep.bounce = (infector_blob_bounce - 1.0f) * 1.2f + 1.0f;
        sweep.factor = factor;
        sweep.f8C = 0.09f;
        sweep.owner = blob;
        sweep.i78 = 0;
        sweep.i7C = 0;
        sweep.i88 = 1;
        sweep.i80 = 1;
        hits = shot_bounce_resolve(&sweep, -1);
        kind = material_class(sweep.result);
        blob->position = sweep.position;
        vars->velocity = sweep.vel;
        quat_rotate_vec(blob->matrix, blob->matrix, vars->axis);
        quat_rotate_vec(&blob->matrix[1], &blob->matrix[1], vars->axis);
        quat_rotate_vec(&blob->matrix[2], &blob->matrix[2], vars->axis);
        if (hits > 0) {
            s32 n, i, best;
            f32 d, dist, bestd, len;
            struct Moby *o;
            struct InfectorBlobRecord *q;
            n = ball_damage(&blob->position, 1, 5.0f, (u8 *)hero_003E01B8.body_moby, 0);
            if (n != 0) {
                best = -1;
                bestd = 10000.0f;
                for (i = 0; i < n; i++) {
                    o = ball_touched_mobys[i];
                    if (o->in_view == 0) continue;
                    if (moby_is_class_500_to_540(o) != 0) continue;
                    q = moby_damage_record_003D9548(o);
                    if (q == 0) continue;
                    if (q->health <= 0.0f) continue;
                    if (o == 0) continue;
                    if ((u8 *)o->pclass == 0) continue;
                    if (o->pclass->kind != 5) continue;
                    if (q->infected == 1) continue;
                    dist = vec_distance(&o->position, &blob->position);
                    if (dist < bestd) {
                        bestd = dist;
                        best = i;
                    }
                }
                if (best >= 0) {
                    struct Moby *target = ball_touched_mobys[best];
                    GravityTurnsCheckState *state = moby_damage_record_003D9548(target);
                    v90 = target->position;
                    if (level_custom_gravity != 0) {
                        vec_scale(&vA0, &target->matrix[2], state->scale);
                        vec_add_ab(&v90, &v90, &vA0);
                    } else {
                        v90.z += state->scale;
                    }
                    vec_scale(&vA0, &up, vec3_dot(&up, vars));
                    vec_sub_ab(&vB0, vars, &vA0);
                    len = vec_length(&vB0);
                    if (len != 0.0f) {
                        f32 dot;
                        vec_sub_ba(&vC0, &v90, &blob->position);
                        dot = vec3_dot(&vC0, &up);
                        vec_scale(&vD0, &up, dot);
                        vec_sub_ab(&vE0, &vC0, &vD0);
                        if (len < 0.080000006f) {
                            len = 0.080000006f;
                        }
                        vec_set_length(&vE0, &vE0, len);
                        vec_add_ab(vars, &vE0, &vA0);
                    }
                }
            }
            v90 = vars->velocity;
            v90.z = 0.0f;
            vec3_cross(&v90, &v90, &up);
            vec_set_length(&v90, &v90, 1.0f);
            d = rand_range_signed(0.0f, 0.5235988f);
            if (fabs_asm(d) < 1e-05f) {
                quaternion_from_axis_angle(d, &vA0, &up);
                quat_rotate_vec(&v90, &v90, &vA0);
            }
            {
                f32 spin = ((f32)vars->timer_20 + 1.0f) * 0.017453292f * 0.020000001f;
                quaternion_from_axis_angle(rand_range(spin, spin), vars->axis, &v90);
            }
            if (vars->timer_2C <= 0) {
                moby_play_sound(0, 0, blob);
                vars->timer_2C = 6;
            }
            if (vec_length(vars) <= 0.010000001f) {
                vars->timer_20 = 0;
            }
        }
        {
            s32 n, i;
            struct Moby *o;
            struct InfectorBlobRecord *q;
            ((Hit_003E01B8 *)&v90)->owner = blob;
            ((Hit_003E01B8 *)&v90)->flags = 0x1030000;
            ((Hit_003E01B8 *)&v90)->scale = 1.0f;
            ((Hit_003E01B8 *)&v90)->i10 = 1;
            ((Hit_003E01B8 *)&v90)->pos = vars->velocity;
            kill = 0;
            vec_set_length(&((Hit_003E01B8 *)&v90)->pos, &((Hit_003E01B8 *)&v90)->pos, 1.0f);
            ((Hit_003E01B8 *)&v90)->pos.w = 5627.925f;
            ((Hit_003E01B8 *)&v90)->b8 = 3;
            ((Hit_003E01B8 *)&v90)->b9 = 1;
            ((Hit_003E01B8 *)&v90)->type = (u16)blob->oclass;
            n = ball_damage(&blob->position, 1, 1.0f, (u8 *)hero_003E01B8.body_moby, 0);
            for (i = 0; i < n; i++) {
                o = ball_touched_mobys[i];
                q = moby_damage_record_003D9548(o);
                if (moby_is_class_500_to_540(o) == 0) {
                    if (q == 0) continue;
                    if (!(0.0f < q->health)) continue;
                    if (q->hit_delay != 0) continue;
                }
                if (o->oclass == 0x189B || o->oclass == 0x1BC3) continue;
                if (o->oclass == 0x1D86) continue;
                if (q->health <= 2.0f && q->infected == 0 && ball_touched_mobys[i] != 0 &&
                    ((struct Moby *)ball_touched_mobys[i])->pclass != 0 && (*(u8 **)&((struct Moby *)ball_touched_mobys[i])->pclass)[0x46] == 5 &&
                    moby_is_class_500_to_540(ball_touched_mobys[i]) == 0) {
                    mark_003E01B8(q, 0x37);
                    kill = 0;
                    reward_003E01B8(q, o, 0x37);
                } else {
                    kill = 1;
                }
                break;
            }
        }
        if (timer_tick_short(&vars->timer_20) != 0 || (hits > 0 && (kind == 1 || kind == 2))) {
            kill = 1;
        }
        if (kill != 0) {
            s32 n, i, j, k;
            struct Moby *o;
            struct InfectorBlobRecord *q;
            struct Particle *p;
            moby_play_sound(1, 0, blob);
            n = ball_damage(&blob->position, 0, 1.0f, blob, 0);
            for (i = 0; i < n; i++) {
                q = moby_damage_record_003D9548(ball_touched_mobys[i]);
                if (q == 0) continue;
                if (q->infected != 0) continue;
                if (ball_touched_mobys[i] == 0) continue;
                if (((struct Moby *)ball_touched_mobys[i])->pclass == 0) continue;
                if ((*(u8 **)&((struct Moby *)ball_touched_mobys[i])->pclass)[0x46] != 5) continue;
                if (ball_touched_mobys[i] == (u8 *)hero_003E01B8.body_moby) continue;
                if (((struct Moby *)ball_touched_mobys[i])->oclass == 0x188A) continue;
                if (((struct Moby *)ball_touched_mobys[i])->oclass == 0x1886) continue;
                if (moby_is_class_500_to_540(ball_touched_mobys[i]) != 0) continue;
                o = ball_touched_mobys[i];
                mark_003E01B8(q, 0x37);
                rewardk_003E01B8(q, o, i, 0x37);
            }
            ball_damage_pushed_003E01B8(blob, &blob->position, 0x8000000, 1.5f, 1.0f, 1.0f, 0, 1, 0);
            if (level_custom_gravity == 0 && hero_ground_carry_check() == 0) {
                for (j = 0; j < 2; j++) {
                    f32 a = rand_angle();
                    f32 r = rand_range(0.0f, 0.6f);
                    f32 b = rand_range(0.0f, 1.5f);
                    f32 c = rand_range(1.5f, 5.5f);
                    s32 life = rand_int(100, 160);
                    vC0.x = fast_cos(a) * r;
                    vC0.y = fast_sin(a) * r;
                    vC0.z = 0.0f;
                    vec_add_ba(&vC0, &vC0, &blob->position);
                    particle_spawn_gas_cloud(&vC0, 0x30305020, 0x182810, b, c, life);
                }
            }
            p = fx_ring_spawn_level(&blob->position, 5, rand_range(2.0f, 2.5f), 1.04f);
            if (p != 0) {
                moby_set_colour(p, 0x52, 0xD1, 5);
            }
            for (k = 0; k < 1; k++) {
                struct Particle *p;
                gravity_up(&blob->position, &vC0);
                vec_set_length(&vC0, &vC0, -1.0f);
                vec_add_ba(&vC0, &blob->position, &vC0);
                *(vu0_q *)&vE0 = 0;
                vE0.x = rand_range(-1.0f, 1.0f);
                vE0.y = rand_range(-1.0f, 1.0f);
                vE0.z = rand_range(0.5f, 1.0f);
                vD0 = vE0;
                vec_set_length(&vD0, &vD0, rand_range(0.0040000002f, 0.012000001f));
                p = particle_spawn_bubble(&vC0, &vD0, 0x8810D162, rand_range(0.05f, 0.15f) * 210000.0f,
                                      hero_003E01B8.pos.z + 1.0f);
                if (p != 0) {
                    p->blend = 0x44;
                }
            }
            if (rand_below(3) == 0) {
                rand_direction(&vC0, 0.01f, 0.03f);
                vec_scale(&vC0, &vC0, 4.0f);
                particle_spawn_spark(&blob->position, &vC0, 0x4005A182, -1.0f, -0.012f);
            }
            if (level_custom_gravity == 0 && hero_ground_carry_check() == 0) {
                for (j = 0; j < 1; j++) {
                    struct Particle *p;
                    f32 a = rand_angle();
                    f32 r = rand_range(0.0f, 2.5f);
                    f32 b = rand_range(0.0f, 1.5f);
                    f32 c = rand_range(3.0f, 5.0f);
                    s32 life = rand_int(100, 160);
                    vC0.x = fast_cos(a) * r;
                    vC0.y = fast_sin(a) * r;
                    vC0.z = 0.0f;
                    vec_add_ba(&vC0, &vC0, &blob->position);
                    p = particle_spawn_gas_cloud(&vC0, 0x5005D152, 0x5D152, b, c, life);
                    if (p != 0) {
                        p->blend = rand_below(3) != 0 ? 0x48 : 0x44;
                    }
                }
            }
            projectile_curve_release(vars->curve);
            moby_remove(blob);
            return;
        }
    }
    {
        f32 scale = D_L01_001DF568;
        if (level_custom_gravity == 0 && gravity_cylinder_mode == 0) {
            blob_shadow_add(blob, scale);
        }
    }
    for (i = 0; i < 1; i++) {
        old = blob->position;
        old.x += rand_range(-0.1f, 0.1f);
        old.y += rand_range(-0.1f, 0.1f);
        old.z += rand_range(-0.1f, 0.1f);
        gravity_up(&blob->position, &ext);
        vec_scale(&ext, &ext, rand_range(0.4f, 1.0f) * 0.020000001f);
        p = particle_spawn_sprite(&old, &ext, (rand_int(10, 15) * 5 + 2) / 6, 0x5A182, 1, 0x4F, 0, 0,
                              58800.0f, 27299.998f, 0.0f);
        if (p != 0) {
            p->blend = rand_below(2) != 0 ? 0x44 : 0x48;
            p->texture = *particle_type_textures[0x1A4 / 4];
        }
    }
    old = blob->position;
    old.w = 0.5f;
    if (sphere_frustum_classify(&old, 96.0f) > 0) {
        infector_blob_particles(blob);
        if (level_custom_gravity == 0 && hero_ground_carry_check() == 0 && rand_below(3) == 0) {
            gravity_up(&blob->position, &ext);
            vec_set_length(&ext, &ext, -5.0f);
            vec_add_ab(&ext, &blob->position, &ext);
            if (coll_line(&blob->position, &ext, 6, (u8 *)hero_moby[0], 0) != 0) {
                infector_blob_gas(&coll_hit_point_l01);
            }
        }
    }
}
/* localdecomp:end func_L01_003E01B8 */
