#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L18_00322F80 */
extern s32 sphere_in_view(void *, void *, f32);
extern void blast_pieces_spawn(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Explosion at a point (the moby's position when at is null): flying pieces, fewer the farther
   it is from view and none when off screen, plus the fireball itself. */
void vehicle_shot_l18_explode(struct Moby *moby, void *direction, void *at, f32 a, f32 b) {
    vu0_v4 *center = at;
    vu0_v4 sphere;
    f32 view_distance;
    s32 pieces_a, pieces_b, pieces_c;

    if (center == 0) {
        center = &moby->position;
    }
    sphere = *center;
    sphere.w = a;
    if (sphere_in_view(&sphere, &view_distance, 128.0f) >= 0) {
        pieces_a = 10;
        pieces_b = 3;
        pieces_c = 9;
        if (64.0f < view_distance) {
            pieces_a = 0;
            pieces_b = 1;
            pieces_c = 1;
        } else if (32.0f < view_distance) {
            pieces_a = 5;
            pieces_c = 1;
        }
        blast_pieces_spawn(moby, direction, center, a, b, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f, pieces_a, pieces_b, pieces_c, 0, 1, 1, -1, 0, 0x1010001);
    }
    explosion_spawn(center, 0, 3, 3, 6, 10, 3, 0, 1.5f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                      0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L18_00322F80 */

/* localdecomp:start func_L18_00323178 */
extern struct Moby *coll_hit_moby __attribute__((section(".data")));
extern void (**class_vtable_get(s32, s32, s32))(void);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Line collision test with the listed mobys included, run between the two hooks of class 0x1E6F.
   A hit on moby class 0x186D puts it in state 4. Returns what the line test returns. */
s32 vehicle_shot_l18_coll_line(s32 a0, void *a1, void *a2, s32 a3, void *a4, s32 a5) {
    void (**hooks)(void) = class_vtable_get(0x1E6F, 0, 0xC);
    s32 hit;
    if (hooks != 0) {
        hooks[1]();
    }
    moby_list_coll_on();
    hit = coll_line(a1, a2, a3, a4, a5);
    if (hit != 0) {
        struct Moby *hit_moby = coll_hit_moby;
        if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
            hit_moby->state = 4;
        }
    }
    moby_list_coll_off();
    if (hooks != 0) {
        hooks[2]();
    }
    return hit;
}
/* localdecomp:end func_L18_00323178 */

/* localdecomp:start func_L18_00323278 */
extern struct Hero hero;
extern struct CollisionResult collision_result;
extern VehicleShotMoby *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_update_bounds(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 vehicle_shot_l18_coll_line(s32, void *, void *, s32, void *, s32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void vec_reflect(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vehicle_shot_l18_explode(struct Moby *, void *, void *, f32, f32);
extern void moby_remove(void *);

/* Spawns the spiral shot (class 0x15A5) at position at, aimed at to, with random spin rates and
   phases. If something already stands between the hero and the muzzle it explodes at once and 0
   is returned; otherwise returns the moby. */
VehicleShotMoby *vehicle_shot_l18_spawn(u8 *owner, vu0_v4 *at, vu0_v4 *to, s32 extra_word, s32 extra_word2, f32 f12, f32 f13, f32 f14, f32 f15) {
    VehicleShotMoby *moby;
    VehicleShotVars *pvars;
    vu0_v4 from_hero;
    vu0_v4 forward;
    vu0_v4 bounce_dir;
    struct CollisionResult *collision;

    moby = moby_spawn(0x15A5, 0x80);
    if (moby == 0) {
        return 0;
    }
    moby->unk_30 = 0xFF;
    moby->yaw = f12;
    moby->unk_F4 = f13;
    moby->unk_32 = 0xFF;
    moby->unk_31 = 1;
    moby->unk_20 = 0;
    moby->unk_2C = moby->cls->unk_24 * 0.25f;
    pvars = moby->vars;
    pvars->owner = owner;
    pvars->extra_word2 = extra_word2;
    moby->pos = *at;
    pvars->unk_20 = *at;
    pvars->unk_10 = *to;
    pvars->unk_50 = rand_range(-0.007736f, 0.007736f);
    pvars->unk_54 = rand_range(-0.019248f, 0.019248f);
    pvars->length = f14;
    pvars->unk_5C = f15;
    pvars->unk_3C = 0;
    pvars->unk_40 = 0;
    pvars->unk_44 = 0;
    pvars->unk_48 = rand_range(-0.785398f, 0.785398f);
    pvars->unk_4C = rand_range(-0.785398f, 0.785398f);
    pvars->extra_word = extra_word;
    pvars->unk_34 = 0xD0;
    moby_update_bounds(moby);
    moby_play_sound(0, 0, moby);
    from_hero = *(vu0_v4 *)&hero.body_moby->position;
    from_hero.z = at->z;
    if (vehicle_shot_l18_coll_line(-1, &from_hero, at, 0, pvars->owner, 0) != 0) {
        collision = &collision_result;
        if (collision->hit == 0 || (collision->hit != hero.body_moby && collision->hit != (struct Moby *)pvars->owner)) {
            moby->pos = collision->pos;
            dir_from_angles(&forward, pvars->length, moby->yaw, -moby->unk_F4);
            vec_reflect(&bounce_dir, &forward, &collision->nrm);
            vec_set_length(&bounce_dir, &bounce_dir, 0.0400000028f);
            vehicle_shot_l18_explode(moby, &bounce_dir, 0, 0.0f, 0.0f);
            moby_remove(moby);
            return 0;
        }
    }
    return moby;
}
/* localdecomp:end func_L18_00323278 */

/* localdecomp:start func_L18_00323518 */
#include "vu0.h"
extern u8 *vehicle_shot_trail_texture __attribute__((section(".data")));
extern f32 rand_range_signed(f32, f32);
extern s32 random_next(void);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Emits one particle of the shot's trail somewhere along dir behind the moby, randomly either a
   dark large one or a lighter smaller one. */
void vehicle_shot_l18_emit_trail(struct Moby *moby, vu0_v4 *forward) {
    VehicleShotL18UpdateView *pvars = moby->pvar;
    vu0_v4 velocity;
    vu0_v4 pos;
    f32 size;
    s32 ember_arg;
    s32 alpha;
    s32 color;
    u8 *ember;

    size = rand_range(200.0f, 1000.0f);
    ember_arg = rand_range_signed(1.0f, 3.0f);
    pos = (vu0_v4){0};
    pos.x = rand_range(-1.0f, 1.0f);
    pos.y = rand_range(-1.0f, 1.0f);
    pos.z = rand_range(-1.0f, 1.0f);
    velocity = pos;
    vec_set_length(&velocity, &velocity, rand_range(0.1f, 0.2f) * 0.0200000014f);
    vec_set_length(&pos, forward, -rand_range(0.002f, 0.0200000014f));
    vec_add_ba(&velocity, &velocity, &pos);
    vec_set_length(&pos, forward, rand_range(0.0f, 1.0f) * pvars->unk_38);
    vec_add_ba(&pos, &pos, &moby->position);
    if (random_next() & 1) {
        alpha = 0x40;
        color = 0;
        size += size;
    } else {
        color = 0x406080;
        alpha = 0x7F;
    }
    ember = particle_spawn_ember(&pos, &velocity, (rand_int(0x1C, 0x28) * 5 + 2) / 6, alpha, color, ember_arg, 273000.0f, size, 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember[2] = *vehicle_shot_trail_texture;
        ember[3] = alpha == 0x7F ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L18_00323518 */

/* localdecomp:start func_L18_00323760 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} U_00323760;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ U_00323760 *pclass;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ f32 scale;
    /* 0x30 */ u8 pad30;
    /* 0x31 */ u8 in_view;
    /* 0x32 */ u8 pad32[0x68 - 0x32];
    /* 0x68 */ VehicleShotUpdateVars *pvars;
    /* 0x6C */ u8 pad6C[0xAA - 0x6C];
    /* 0xAA */ u16 oclass;
    /* 0xAC */ u8 padAC[0xF4 - 0xAC];
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
} VehicleShotUpdateMoby;
__asm__(".extern D_L18_001DC7A4, 4");
__asm__(".extern D_L18_001DC7A8, 4");
__asm__(".extern D_L18_001DC7AC, 4");
__asm__(".extern D_L18_001DC7B0, 4");
extern f32 vehicle_shot_speed;
extern f32 vehicle_shot_turn_damping;
extern f32 vehicle_shot_turn_accel;
extern f32 vehicle_shot_turn_max_speed;
extern void vehicle_shot_l18_draw_glow(u8 *);
extern void draw_callback_add(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_spring_step(f32, f32, f32, f32, f32, f32 *);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 timer_tick(void *);

/* Update of the spiral shot: turns towards its aim point, advances, and tests the path with a
   damaging line check. It explodes when it hits something and is removed when it leaves the
   world or its time runs out. */
void vehicle_shot_l18_update(VehicleShotUpdateMoby *moby) {
    VehicleShotUpdateVars *pvars;
    vu0_q segment[2];
    vu0_v4 to_aim;
    HomingShotDamageInfo damage_info;
    vu0_v4 bounce_dir;
    s32 hit;
    struct Moby *hit_moby;
    struct Moby *hit_moby2;
    vu0_q *hit_pos;
    vu0_v4 *bounce_ptr;
    vu0_q *pos;
    f32 blast_size;

    if (moby == 0 || (pvars = moby->pvars) == 0) {
        return;
    }
    moby->scale += (moby->pclass->unk_24 - moby->scale) * 0.0600000024f;
    pvars->length += (vehicle_shot_speed - pvars->length) * 0.120000005f * 1.44f;
    draw_callback_add(vehicle_shot_l18_draw_glow, moby);
    vec_sub_ba(&to_aim, &pvars->unk_10, &moby->pos);
    moby->unk_F8 = angle_spring_step(moby->unk_F8, fast_atan2(to_aim.x, to_aim.y),
                               vehicle_shot_turn_accel, vehicle_shot_turn_damping, vehicle_shot_turn_max_speed, &pvars->unk_3C);
    moby->unk_F4 = angle_spring_step(moby->unk_F4, -fast_atan2(vec_length_xy(&to_aim), to_aim.z),
                               vehicle_shot_turn_accel, vehicle_shot_turn_damping, vehicle_shot_turn_max_speed, &pvars->unk_40);
    vec_sub_ab(&to_aim, &pvars->unk_10, &pvars->pos);
    if (vec_length(&to_aim) < 6.0f) {
        pvars->unk_44 *= vec_length(&to_aim) / 6.0f;
    } else {
        pvars->unk_44 += 0.120000005f;
    }
    dir_from_angles(&segment[1], pvars->length, moby->unk_F8, -moby->unk_F4);
    if (moby->in_view != 0) {
        vehicle_shot_l18_emit_trail((struct Moby *)moby, (vu0_v4 *)&segment[1]);
    }
    pos = &moby->pos;
    segment[0] = moby->pos;
    vec_add_ab(&pvars->pos, &pvars->pos, &segment[1]);
    moby->pos = pvars->pos;
    if (((f32 *)&moby->pos)[0] < 0.0f || ((f32 *)&moby->pos)[1] < 0.0f || ((f32 *)&moby->pos)[2] < 0.0f) {
        moby_remove(moby);
        return;
    }
    damage_info.moby = moby;
    damage_info.unk_14 = 0x1030001;
    damage_info.damage = pvars->damage;
    damage_info.unk_20 = 1;
    damage_info.unk_00 = segment[1];
    set_vector_length_xy(&damage_info, &damage_info, 1.0f);
    ((f32 *)&damage_info.unk_00)[2] = 1.0f;
    ((f32 *)&damage_info.unk_00)[3] = 5627.9248f;
    damage_info.unk_18 = 3;
    damage_info.unk_19 = 3;
    damage_info.oclass = moby->oclass;
    damage_info.unk_28 = pvars->unk_60;
    hit = vehicle_shot_l18_coll_line(-1, segment, pos, 0, pvars->moby, (s32)&damage_info);
    if (hit != 0) {
        hit_moby = ((struct CollisionResult *)&collision_result)->hit;
        if ((hit_moby != 0 && hit_moby != pvars->moby && hit_moby->oclass != 0x15A5) || ((struct CollisionResult *)&collision_result)->count > 0) {
            hit_pos = &*(vu0_q *)&((struct CollisionResult *)&collision_result)->pos;
            moby->pos = *hit_pos;
            dir_from_angles(&segment[1], pvars->length, moby->unk_F8, -moby->unk_F4);
            bounce_ptr = &bounce_dir;
            vec_reflect(bounce_ptr, (f32 *)&segment[1], (f32 *)&*(vu0_q *)&((struct CollisionResult *)&collision_result)->nrm);
            vec_set_length(bounce_ptr, bounce_ptr, 0.0400000028f);
            blast_size = 1.5f;
            hit_moby2 = ((struct CollisionResult *)&collision_result)->hit;
            if (hit_moby2 != 0 && hit_moby2 != pvars->moby && hit_moby2->oclass != 0x15A5) {
                blast_size = 2.5f;
            }
            vehicle_shot_l18_explode((u8 *)pvars->moby, bounce_ptr, pos, blast_size, pvars->damage);
            moby_remove(moby);
            return;
        }
    }
    if (timer_tick(pvars->unk_34) != 0) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L18_00323760 */
