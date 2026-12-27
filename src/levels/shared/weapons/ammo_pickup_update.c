#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

/* declared by functions of L40_003D61D8.c, which this file was cut from */

/* localdecomp:start func_L40_003D6248 */
#include "vu0.h"
extern struct CollResult coll_result;
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L40_00246984, 4");
extern f32 pickup_collect_range_sq_l40;
extern s32 pickup_spawn_allowed(struct Moby *);
extern void moby_remove(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_make_guber(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 angle_add(f32, f32);
extern void quaternion_from_axis_angle(f32 *out, u8 *axis, f32 angle);
extern void quat_rotate_vec(void *out, void *a, void *b);
extern void matrix_to_angles(void *, void *);
extern struct MpHero *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(struct MpHero *, struct Moby *);
extern void ammo_pickup_draw_sparkles(struct Moby *);

/* ammo_pickup_update: the ammo pickup's moby update: state 0 drops it to the ground, scales it and copies the row of the pickup table (`mp_class_table_find`),
 * then makes its guber; state 1 floats and spins it, and in range of a local player that can take it (`pickup_player_can_take`) hides it and goes to
 * state 2; state 2 waits 0x4C frames then shows it again; state 3 waits for the animation.
 * @param moby the pickup moby */
void ammo_pickup_update_mp(struct Moby *moby) {
    struct AmmoPickup2Vars *vars = moby->pvar;
    vu0_v4 ray_start;
    vu0_v4 ray_end;
    AmmoPickupRow *pickup_row;
    s32 i;
    struct MpHero *ratchet;

    switch (moby->state) {
    case 0:
        if (pickup_spawn_allowed(moby) == 0) {
            moby_remove(moby);
            break;
        }
        vec_set_length(&ray_start, &moby->matrix[2], 0.5f);
        vec_add_ba(&ray_start, &ray_start, &moby->position);
        vec_set_length(&ray_end, &moby->matrix[2], -20.0f);
        vec_add_ab(&ray_end, &ray_end, &moby->position);
        if (coll_line(&ray_start, &ray_end, 2, 0, 0) != 0 && coll_result.moby == 0) {
            vec_set_length(&moby->position, &moby->matrix[2], 0.75f);
            vec_add_ba(&moby->position, &moby->position, &coll_result.pos);
        }
        moby->scale = moby->pclass->scale * 1.5f;
        vars->unk_18 = 0;
        vars->unk_14 *= 1000;
        pickup_row = mp_class_table_find(moby->oclass);
        vars->weapon_id = pickup_row->pad[0];
        vars->unk_20 = pickup_row->pad[1];
        vars->unk_24 = pickup_row->pad[2];
        vars->unk_28 = pickup_row->pad[3];
        vars->unk_2C = pickup_row->pad[4];
        moby_make_guber(moby, -1, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->mode_flags &= ~0x41;
        }
        if (moby->rotation.x == 0.0f && moby->rotation.y == 0.0f) {
            moby->rotation.z = angle_add(moby->rotation.z, 0.0942477882f);
        } else {
            quaternion_from_axis_angle((f32 *)&ray_start, &moby->matrix[2], 0.0942477882f);
            quat_rotate_vec(moby->matrix, moby->matrix, &ray_start);
            quat_rotate_vec(&moby->matrix[1], &moby->matrix[1], &ray_start);
            matrix_to_angles(moby->matrix, &moby->rotation);
        }
        if (moby->in_view != 0) {
            ammo_pickup_draw_sparkles(moby);
        }
        for (i = 0; i < *mp_local_player_count; i++) {
            ratchet = hero_local_get(i);
            if (ratchet == 0) {
                continue;
            }
            if (vec_distance_squared(&ratchet->position, &moby->position) < pickup_collect_range_sq_l40 && pickup_player_can_take(ratchet, moby) != 0) {
                moby->mode_flags |= 0x41;
                moby_set_state(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (++moby->state_time >= 0x4C) {
            moby->mode_flags &= ~0x41;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            moby->mode_flags |= 0x41;
        }
        break;
    }
}
/* localdecomp:end func_L40_003D6248 */

/* localdecomp:start func_L40_003D65A8 */
/*
 * As there: fabs_asm keeps abs.s out of the jal delay slot, the callee returns s32 (unused), and
 * the $gp floats carry .extern size hints.
 */
#include "vu0.h"
extern u32 frame_counter;
extern f32 ammo_sparkle_base_size;
__asm__(".extern D_L40_00246988, 4");
extern f32 ammo_sparkle_size_step;
__asm__(".extern D_L40_0024698C, 4");
extern s32 ammo_sparkle_normal_blend;
__asm__(".extern D_L40_00246990, 4");
extern s32 ammo_sparkle_texture_index;
__asm__(".extern D_L40_00246994, 4");
extern void vec_scale(f32 *, f32 *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_still_mp(f32 *, s32, u8, s32, s32, s32, s32, s32, f32);

/*
 * Draws four rotating sparkles around a pickup (same code as `pickup_glow_draw`, but with the two
 * colours read from the pVar +0x28/+0x2C).
 * @param moby the pickup moby.
 */
void ammo_pickup_draw_sparkles(struct Moby *moby) {
    f32 position[4];
    s32 i;
    s32 t;
    s32 color;
    s32 angle;
    struct AmmoPickup2Vars *vars = moby->pvar;

    vec_scale(position, (f32 *)moby, 0.0009765625f);
    for (i = 0; i < 4; i++) {
        t = ((s32)((frame_counter + i * 20) & 0xFF) * 5 + 2) / 6;
        color = colour_lerp(vars->unk_28, vars->unk_2C, fabs_asm(0.5f - (f32)(212 - t) / 212.0f));
        angle = *(u8 *)&frame_counter;
        if (i & 2) {
            angle = angle * 2;
        }
        if (i & 1) {
            angle = 255 - angle;
        }
        particle_spawn_still_mp(position, color, angle, ammo_sparkle_texture_index, ammo_sparkle_normal_blend, 2, 0, 0,
                          (ammo_sparkle_base_size + (f32)i * ammo_sparkle_size_step) * (moby->scale / moby->pclass->scale));
    }
}
/* localdecomp:end func_L40_003D65A8 */
