#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_005611A0 */
#include "vu0.h"
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern f32 weapon_pickup_radius;
__asm__(".extern D_L39_0024B40C, 4");
extern void vec_set_length(void *, void *, f32);
extern s32 moby_make_guber(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(struct Moby *);
extern f32 angle_add(f32, f32);
extern void quaternion_from_axis_angle(f32 *q, void *axis, f32 angle);
extern void quat_rotate_vec(void *out, void *a, void *b);
extern void matrix_to_angles(void *, void *);
extern void pickup_glow_draw(struct Moby *);
extern struct MpHero *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 weapon_pickup_player_can_collect(struct MpHero *, struct Moby *, s32);
extern s32 pickup_offers_new_weapon(struct MpHero *, struct Moby *);

/* Update function of a respawning pickup. It rises off its base, turns in place while waiting,
   and when a local player in range can use it, goes on cooldown for 76 frames before returning. */
void weapon_pickup_respawner_update(struct Moby *moby) {
    vu0_v4 tmp;
    s32 i;
    struct MpHero *player;

    switch (moby->state) {
    case 0:
        vec_set_length(&tmp, &moby->matrix[2], 0.75f);
        vec_add_ab(&moby->position, &moby->position, &tmp);
        moby_make_guber(moby, -1, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->mode_flags &= ~0x41;
        }
        if (moby->rotation.x == 0.0f && moby->rotation.y == 0.0f) {
            moby->rotation.z = angle_add(moby->rotation.z, 0.09424779f);
        } else {
            quaternion_from_axis_angle((f32 *)&tmp, &moby->matrix[2], 0.09424779f);
            quat_rotate_vec(moby->matrix, moby->matrix, &tmp);
            quat_rotate_vec(&moby->matrix[1], &moby->matrix[1], &tmp);
            matrix_to_angles(moby->matrix, &moby->rotation);
        }
        if (moby->in_view != 0) {
            pickup_glow_draw(moby);
        }
        for (i = 0; i < *local_player_count_ptr; i++) {
            player = hero_local_get(i);
            if (player == 0) continue;
            if (vec_distance_squared(&player->position, &moby->position) < weapon_pickup_radius) {
                if (weapon_pickup_player_can_collect(player, moby, 1) != 0) {
                    moby->mode_flags |= 0x41;
                    moby_set_state(moby, 2, -1);
                    break;
                }
                if (pickup_offers_new_weapon(player, moby) != 0) {
                    moby_set_state(moby, 2, -1);
                    break;
                }
            }
        }
        break;
    case 2:
        moby->state_time += 1;
        if (moby->in_view != 0) {
            pickup_glow_draw(moby);
            if (moby->rotation.x == 0.0f && moby->rotation.y == 0.0f) {
                moby->rotation.z = angle_add(moby->rotation.z, 0.09424779f);
            } else {
                quaternion_from_axis_angle((f32 *)&tmp, &moby->matrix[2], 0.09424779f);
                quat_rotate_vec(moby->matrix, moby->matrix, &tmp);
                quat_rotate_vec(&moby->matrix[1], &moby->matrix[1], &tmp);
                matrix_to_angles(moby->matrix, &moby->rotation);
            }
        }
        if (moby->state_time >= 0x4C) {
            moby->mode_flags &= ~0x41;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (moby->in_view != 0) {
            pickup_glow_draw(moby);
        }
        break;
    }
}
/* localdecomp:end func_L39_005611A0 */

/* localdecomp:start func_L39_005614B0 */
#include "vu0.h"
extern u32 frame_count_mp;
extern f32 pickup_glow_base_size;
__asm__(".extern D_L39_0024B42C, 4");
extern f32 pickup_glow_size_step;
__asm__(".extern D_L39_0024B430, 4");
extern s32 D_L39_0024B434;
__asm__(".extern D_L39_0024B434, 4");
extern s32 D_L39_0024B438;
__asm__(".extern D_L39_0024B438, 4");
extern void vec_scale(f32 *, f32 *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 particle_spawn_still_mp(f32 *, s32, u8, s32, s32, s32, s32, s32, f32);

/*
 * Draws four layered, pulsing glow sprites around the moby, sized by its scale relative to the
 * class scale. The word/byte views of `frame_count_mp`: lw for the loop value, lbu for the colour
 * byte.
 */
void pickup_glow_draw(struct Moby *moby) {
    f32 glow_pos[4];
    s32 i;
    s32 t;
    s32 color;
    s32 alpha;

    vec_scale(glow_pos, (f32 *)moby, 0.0009765625f);
    for (i = 0; i < 4; i++) {
        t = ((s32)((frame_count_mp + i * 20) & 0xFF) * 5 + 2) / 6;
        color = colour_lerp(0x200AD7EC, 0x5AE9F8, fabs_asm(0.5f - (f32)(212 - t) / 212.0f));
        alpha = *(u8 *)&frame_count_mp;
        if (i & 2) {
            alpha = alpha * 2;
        }
        if (i & 1) {
            alpha = 255 - alpha;
        }
        particle_spawn_still_mp(glow_pos, color, alpha, D_L39_0024B438, D_L39_0024B434, 2, 0, 0,
                          (pickup_glow_base_size + (f32)i * pickup_glow_size_step) * (moby->scale / moby->pclass->scale));
    }
}
/* localdecomp:end func_L39_005614B0 */
