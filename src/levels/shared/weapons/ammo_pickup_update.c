#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* declared by functions of L40_003D61D8.c, which this file was cut from */
typedef struct { s32 id; s32 pad[5]; } AmmoPickupRow;

/* localdecomp:start func_L40_003D6248 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[4];
    vu0_v4 f20;
} AmmoPickupGroundHit;
extern AmmoPickupGroundHit coll_result;
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L40_00246984, 4");
extern f32 pickup_collect_range_sq_l40;
extern s32 pickup_spawn_allowed(u8 *);
extern void moby_remove(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_make_guber(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern f32 angle_add(f32, f32);
extern void quaternion_from_axis_angle(f32 *out, u8 *axis, f32 angle);
extern void quat_rotate_vec(void *out, void *a, void *b);
extern void matrix_to_angles(void *, void *);
extern u8 *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(u8 *, u8 *);
extern void ammo_pickup_draw_sparkles(u8 *);

/* ammo_pickup_update: the ammo pickup's moby update: state 0 drops it to the ground, scales it and copies the row of the pickup table (`mp_class_table_find`),
 * then makes its guber; state 1 floats and spins it, and in range of a local player that can take it (`pickup_player_can_take`) hides it and goes to
 * state 2; state 2 waits 0x4C frames then shows it again; state 3 waits for the animation.
 * @param moby the pickup moby */
void ammo_pickup_update_mp(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 ray_start;
    vu0_v4 ray_end;
    AmmoPickupRow *pickup_row;
    s32 i;
    u8 *ratchet;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        if (pickup_spawn_allowed(moby) == 0) {
            moby_remove(moby);
            break;
        }
        vec_set_length(&ray_start, moby + 0xE0, 0.5f);
        vec_add_ba(&ray_start, &ray_start, moby + 0x10);
        vec_set_length(&ray_end, moby + 0xE0, -20.0f);
        vec_add_ab(&ray_end, &ray_end, moby + 0x10);
        if (coll_line(&ray_start, &ray_end, 2, 0, 0) != 0 && coll_result.f18 == 0) {
            vec_set_length(moby + 0x10, moby + 0xE0, 0.75f);
            vec_add_ba(moby + 0x10, moby + 0x10, &coll_result.f20);
        }
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.5f;
        *(s32 *)(vars + 0x18) = 0;
        *(s32 *)(vars + 0x14) *= 1000;
        pickup_row = mp_class_table_find(*(s16 *)(moby + 0xAA));
        *(s32 *)(vars + 0x10) = pickup_row->pad[0];
        *(s32 *)(vars + 0x20) = pickup_row->pad[1];
        *(s32 *)(vars + 0x24) = pickup_row->pad[2];
        *(s32 *)(vars + 0x28) = pickup_row->pad[3];
        *(s32 *)(vars + 0x2C) = pickup_row->pad[4];
        moby_make_guber(moby, -1, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            *(u16 *)(moby + 0x34) &= ~0x41;
        }
        if (*(f32 *)(moby + 0xF0) == 0.0f && *(f32 *)(moby + 0xF4) == 0.0f) {
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.0942477882f);
        } else {
            quaternion_from_axis_angle((f32 *)&ray_start, moby + 0xE0, 0.0942477882f);
            quat_rotate_vec(moby + 0xC0, moby + 0xC0, &ray_start);
            quat_rotate_vec(moby + 0xD0, moby + 0xD0, &ray_start);
            matrix_to_angles(moby + 0xC0, moby + 0xF0);
        }
        if (*(u8 *)(moby + 0x31) != 0) {
            ammo_pickup_draw_sparkles(moby);
        }
        for (i = 0; i < *mp_local_player_count; i++) {
            ratchet = hero_local_get(i);
            if (ratchet == 0) {
                continue;
            }
            if (vec_distance_squared(ratchet + 0xA0, moby + 0x10) < pickup_collect_range_sq_l40 && pickup_player_can_take(ratchet, moby) != 0) {
                *(u16 *)(moby + 0x34) |= 0x41;
                moby_set_state(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (++*(u16 *)(moby + 0x96) >= 0x4C) {
            *(u16 *)(moby + 0x34) &= ~0x41;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            *(u16 *)(moby + 0x34) |= 0x41;
        }
        break;
    }
}
/* localdecomp:end func_L40_003D6248 */

/* localdecomp:start func_L40_003D65A8 */
/* The code of `pickup_glow_draw` with the two colours read from the moby's vars (+0x28, +0x2C)
 * instead of constants. As there: fabs_asm keeps abs.s out of the jal delay slot, the callee
 * returns s32 (unused), and the $gp floats carry .extern size hints. */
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

/* ammo_pickup_draw_sparkles: draws four rotating sparkles around a pickup (same code as `pickup_glow_draw`, but with the two colours read from the pVar +0x28/+0x2C).
 * @param moby the pickup moby */
void ammo_pickup_draw_sparkles(u8 *moby) {
    f32 position[4];
    s32 i;
    s32 t;
    s32 color;
    s32 angle;
    u8 *vars = *(u8 **)(moby + 0x68);

    vec_scale(position, (f32 *)moby, 0.0009765625f);
    for (i = 0; i < 4; i++) {
        t = ((s32)((frame_counter + i * 20) & 0xFF) * 5 + 2) / 6;
        color = colour_lerp(*(s32 *)(vars + 0x28), *(s32 *)(vars + 0x2C), fabs_asm(0.5f - (f32)(212 - t) / 212.0f));
        angle = *(u8 *)&frame_counter;
        if (i & 2) {
            angle = angle * 2;
        }
        if (i & 1) {
            angle = 255 - angle;
        }
        particle_spawn_still_mp(position, color, angle, ammo_sparkle_texture_index, ammo_sparkle_normal_blend, 2, 0, 0,
                          (ammo_sparkle_base_size + (f32)i * ammo_sparkle_size_step) * (*(f32 *)(moby + 0x2C) / ((f32 *)*(u8 **)(moby + 0x24))[9]));
    }
}
/* localdecomp:end func_L40_003D65A8 */
