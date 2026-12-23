#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/levels/single/d_l01_0021f6c0.h"

/* localdecomp:start func_L01_0032ADF0 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0xF]; u8 b30; u8 p31; s16 h32; u8 p34[0x34]; u8 *p68;
    u8 p6C[0x29]; u8 b95; u16 h96; u8 p98[0x28]; u8 mC0[0x30]; f32 fF0; f32 fF4; f32 fF8; f32 fFC;
} ShipFlightMoby;
typedef struct { void *w0; s32 w4; ShipFlightMoby *child; f32 fC; s32 w10; f32 f14; f32 f18; } ShipFlightVars;
typedef struct { s32 n; u8 p4[0xC]; vu0_v4 pts[1]; } ShipFlightSpline;
typedef struct { u8 p0[0x34]; u16 h34; } Q_32ADF0;
extern u8 veldin_ship_flight_running;
__asm__(".extern D_L01_001DCE20, 1");
extern struct { f32 x, y; } D_L01_001E0E70;
__asm__(".extern D_L01_001E0E70, 16");
extern f32 D_L01_001E0E78[1];
extern s32 game_mode_current;
extern f32 screen_fade_level;
extern u8 *D_L01_001EA954[];
extern Q_32ADF0 *D_0016C580;
extern ShipFlightSpline *map_path_table[];
extern void moby_remove(void *);
extern void *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void create_ship_parts(void *);
extern f32 fast_atan2(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void init_particle_pool(void *);
extern s32 moby_state_entered(void *);
extern void music_Pause(s32);
extern void moby_play_sound(s32, s32, void *);
extern void camera_flythrough_start(void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void draw_callback2_add(void *, void *);
extern void ship_sequence_ship_draw(void);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void angle_approach(void *, void *, f32, f32, f32, f32, s32);
extern f32 vec_length_xy(void *);
extern void moby_update_bounds(void *);
extern void ship_parts_follow(u8 *);
extern s32 camera_flythrough_finished(void *);
extern void class_sounds_stop(s32, void *);
extern void ship_parts_remove_front(void);
extern void game_mode_push(s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
/* Update for a moby that runs a ship flying along a spline during a camera flythrough: spawns
   the ship moby and its parts, steers it from point to point while easing yaw and pitch, then
   ends the sequence, changes screen and removes itself. Only one instance survives
   (`veldin_ship_flight_running`). */
void veldin_ship_flight_update(ShipFlightMoby *moby) {
    ShipFlightVars *pvars = (ShipFlightVars *)moby->p68;
    switch (moby->b20) {
    case 0:
    case 1: {
        ShipFlightSpline *path;
        moby->b30 = 0xFF;
        if (veldin_ship_flight_running != 0) {
            moby_remove(moby);
            return;
        }
        veldin_ship_flight_running = 1;
        pvars->child = moby_spawn(0xD54, 0x80);
        moby_follow_parent(pvars->child, moby);
        create_ship_parts(pvars->child);
        pvars->child->h32 = 0x28F;
        path = map_path_table[pvars->w4];
        pvars->child->pos = path->pts[0];
        pvars->child->fF8 = fast_atan2(path->pts[1].x - moby->pos.x, path->pts[1].y - moby->pos.y);
        mat3_from_euler_vu0(pvars->child->mC0, &pvars->child->fF0);
        pvars->w10 = 1;
        init_particle_pool(D_L01_001EA954[0] + 0xF0000);
        moby_set_state(moby, 2, -1);
        break;
    }
    case 2: {
        ShipFlightSpline *path;
        f32 reverse_yaw, pitch, cos_pitch;
        vu0_v4 step;
        if (game_mode_current != 0) break;
        if (moby_state_entered(moby)) {
            music_Pause(0);
            moby_play_sound(0, 0x35, moby);
            moby_play_sound(1, 4, moby);
            camera_flythrough_start(pvars->w0);
            screen_fade_level = 1.5f;
        }
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (D_0016C580 != 0) D_0016C580->h34 |= 1;
        reverse_yaw = angle_add(pvars->child->fF8, 3.1415927f);
        pitch = pvars->child->fF4;
        cos_pitch = fast_cos(pitch);
        D_L01_001E0E70.x = fast_cos(reverse_yaw) * cos_pitch * 0.72f;
        D_L01_001E0E70.y = fast_sin(reverse_yaw) * cos_pitch * 0.72f;
        D_L01_001E0E78[0] = fast_sin(pitch) * 0.72f;
        pvars->child->b95 = 0xFF;
        draw_callback2_add(ship_sequence_ship_draw, pvars->child);
        path = map_path_table[pvars->w4];
        if (vec_distance_xy(&pvars->child->pos, &path->pts[pvars->w10]) < 0.75f) pvars->w10++;
        if (path->n - 1 < pvars->w10) pvars->w10 = path->n - 1;
        vec_sub_ba(&step, &path->pts[pvars->w10], &pvars->child->pos);
        vec_set_length(&step, &step, pvars->fC * 0.020000001f);
        vec_add_ba(&pvars->child->pos, &pvars->child->pos, &step);
        {
            f32 *r = &pvars->child->fF8;
            f32 t = fast_atan2(step.x, step.y);
            angle_approach(r, &pvars->f14, t, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        {
            f32 *r = &pvars->child->fF4;
            f32 t = -fast_atan2(vec_length_xy(&step), step.z);
            angle_approach(r, &pvars->f18, t, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        moby_update_bounds(pvars->child);
        ship_parts_follow((u8 *)pvars->child);
        if (++moby->h96 >= 0xB && camera_flythrough_finished(pvars->w0)) {
            class_sounds_stop(0, moby);
            class_sounds_stop(1, moby);
            moby_remove(pvars->child);
            pvars->child = 0;
            ship_parts_remove_front();
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3:
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (D_0016C580 != 0) D_0016C580->h34 &= ~1;
        screen_fade_level = 1.5f;
        game_mode_push(6, 1, 3, 0, 0);
        moby_set_state(moby, 4, -1);
        break;
    case 4:
        moby_remove(moby);
        break;
    }
    if (pvars->child != 0) moby->pos = pvars->child->pos;
}
/* localdecomp:end func_L01_0032ADF0 */

/* localdecomp:start func_L01_0032B2C8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0x10]; u8 q10[16]; u8 pad20[4]; u8 *p24; u8 pad28[0xc]; u16 h34; u8 pad36[0x62]; s32 f98; u8 pad9c[0x24]; f32 m[12]; } S_A;
extern S_A *ship_part_mobys_l01[];
extern void moby_joint_matrix(void *, s32, f32 *);
extern void matrix_to_angles(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
/* Moves every part moby in the list `ship_part_mobys_l01` onto the given ship: copies its position and
   joint 0's orientation, takes visibility and collision settings from each part's class, and
   refreshes angles and bounds. */
void ship_parts_follow(u8 *ship) {
    f32 joint_matrix[16];
    s32 i = 0;
    s32 j;
    f32 *row;
    if (ship_part_mobys_l01[0] != 0) {
        do {
            ship_part_mobys_l01[i]->h34 &= 0xffbe;
            ship_part_mobys_l01[i]->h34 |= *(u16 *)(ship_part_mobys_l01[i]->p24 + 0x44) & 0x1000;
            ship_part_mobys_l01[i]->f98 = *(s32 *)(ship_part_mobys_l01[i]->p24 + 0x10);
            *(u128_t *)ship_part_mobys_l01[i]->q10 = *(u128_t *)(ship + 0x10);
            moby_joint_matrix(ship, 0, joint_matrix);
            for (j = 0, row = joint_matrix; j < 3; j++) {
                *(f32 *)((u8 *)ship_part_mobys_l01[i] + (j << 4) + 0xc0) = row[0];
                *(f32 *)((u8 *)ship_part_mobys_l01[i] + (j << 4) + 0xc4) = row[1];
                *(f32 *)((u8 *)ship_part_mobys_l01[i] + (j << 4) + 0xc8) = row[2];
                row += 4;
            }
            matrix_to_angles(&ship_part_mobys_l01[i]->m[0], &ship_part_mobys_l01[i]->m[12]);
            refresh_moby_spatial_bounds_from_basis(ship_part_mobys_l01[i]);
            ship_part_mobys_l01[i]->f98 = 0;
            i++;
        } while (ship_part_mobys_l01[i] != 0);
    }
}
/* localdecomp:end func_L01_0032B2C8 */
