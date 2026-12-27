#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L01_0032ADF0 */
#include "vu0.h"
extern u8 veldin_ship_flight_running;
__asm__(".extern D_L01_001DCE20, 1");
extern struct { f32 x, y; } D_L01_001E0E70;
__asm__(".extern D_L01_001E0E70, 16");
extern f32 D_L01_001E0E78[1];
extern s32 game_mode_current;
extern f32 screen_fade_level;
extern u8 *D_L01_001EA954[];
extern VeldinShipFlightUpdateView *D_0016C580;
extern struct MapPathTable *map_path_table[];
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
extern void ship_parts_follow(struct Moby *);
extern s32 camera_flythrough_finished(void *);
extern void class_sounds_stop(s32, void *);
extern void ship_parts_remove_front(void);
extern void game_mode_push(s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
/* Update for a moby that runs a ship flying along a spline during a camera flythrough: spawns
   the ship moby and its parts, steers it from point to point while easing yaw and pitch, then
   ends the sequence, changes screen and removes itself. Only one instance survives
   (`veldin_ship_flight_running`). */
void veldin_ship_flight_update(struct Moby *moby) {
    ShipFlightVars *pvars = moby->pvar;
    switch (moby->state) {
    case 0:
    case 1: {
        struct MapPathTable *path;
        moby->update_dist = 0xFF;
        if (veldin_ship_flight_running != 0) {
            moby_remove(moby);
            return;
        }
        veldin_ship_flight_running = 1;
        pvars->child = moby_spawn(0xD54, 0x80);
        moby_follow_parent(pvars->child, moby);
        create_ship_parts(pvars->child);
        pvars->child->draw_dist = 0x28F;
        path = map_path_table[pvars->map_path_index];
        pvars->child->position = path->pts[0];
        pvars->child->rotation.z = fast_atan2(path->x.x - moby->position.x, path->x.y - moby->position.y);
        mat3_from_euler_vu0(pvars->child->matrix, &pvars->child->rotation.x);
        pvars->counter = 1;
        init_particle_pool(D_L01_001EA954[0] + 0xF0000);
        moby_set_state(moby, 2, -1);
        break;
    }
    case 2: {
        struct MapPathTable *path;
        f32 reverse_yaw, pitch, cos_pitch;
        vu0_v4 step;
        if (game_mode_current != 0) break;
        if (moby_state_entered(moby)) {
            music_Pause(0);
            moby_play_sound(0, 0x35, moby);
            moby_play_sound(1, 4, moby);
            camera_flythrough_start(pvars->unk_00);
            screen_fade_level = 1.5f;
        }
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (D_0016C580 != 0) D_0016C580->unk_34 |= 1;
        reverse_yaw = angle_add(pvars->child->rotation.z, 3.1415927f);
        pitch = pvars->child->rotation.y;
        cos_pitch = fast_cos(pitch);
        D_L01_001E0E70.x = fast_cos(reverse_yaw) * cos_pitch * 0.72f;
        D_L01_001E0E70.y = fast_sin(reverse_yaw) * cos_pitch * 0.72f;
        D_L01_001E0E78[0] = fast_sin(pitch) * 0.72f;
        pvars->child->behavior = 0xFF;
        draw_callback2_add(ship_sequence_ship_draw, pvars->child);
        path = map_path_table[pvars->map_path_index];
        if (vec_distance_xy(&pvars->child->position, &path->pts[pvars->counter]) < 0.75f) pvars->counter++;
        if (path->count - 1 < pvars->counter) pvars->counter = path->count - 1;
        vec_sub_ba(&step, &path->pts[pvars->counter], &pvars->child->position);
        vec_set_length(&step, &step, pvars->unk_0C * 0.020000001f);
        vec_add_ba(&pvars->child->position, &pvars->child->position, &step);
        {
            f32 *r = &pvars->child->rotation.z;
            f32 t = fast_atan2(step.x, step.y);
            angle_approach(r, &pvars->unk_14, t, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        {
            f32 *r = &pvars->child->rotation.y;
            f32 t = -fast_atan2(vec_length_xy(&step), step.z);
            angle_approach(r, &pvars->unk_18, t, 0.0050265486f, 0.0050265486f, 0.25132743f, 0);
        }
        moby_update_bounds(pvars->child);
        ship_parts_follow(pvars->child);
        if (++moby->state_time >= 0xB && camera_flythrough_finished(pvars->unk_00)) {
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
        if (D_0016C580 != 0) D_0016C580->unk_34 &= ~1;
        screen_fade_level = 1.5f;
        game_mode_push(6, 1, 3, 0, 0);
        moby_set_state(moby, 4, -1);
        break;
    case 4:
        moby_remove(moby);
        break;
    }
    if (pvars->child != 0) moby->position = pvars->child->position;
}
/* localdecomp:end func_L01_0032ADF0 */

/* localdecomp:start func_L01_0032B2C8 */
extern struct Moby *ship_part_mobys_l01[];
extern void moby_joint_matrix(void *, s32, f32 *);
extern void matrix_to_angles(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);


/* Moves every part moby in the list `ship_part_mobys_l01` onto the given ship: copies its position and
   joint 0's orientation, takes visibility and collision settings from each part's class, and
   refreshes angles and bounds. */
void ship_parts_follow(struct Moby *ship) {
    f32 joint_matrix[16];
    s32 i = 0;
    s32 j;
    f32 *row;
    if (ship_part_mobys_l01[0] != 0) {
        do {
            ship_part_mobys_l01[i]->mode_flags &= 0xffbe;
            ship_part_mobys_l01[i]->mode_flags |= *(u16 *)&((struct Moby *)ship_part_mobys_l01[i]->pclass)->anim_time & 0x1000;
            ship_part_mobys_l01[i]->collision = *(s32 *)&((struct Moby *)ship_part_mobys_l01[i]->pclass)->position.x;
            *(vu0_q *)(&ship_part_mobys_l01[i]->position) = *(vu0_q *)&ship->position;
            moby_joint_matrix(ship, 0, joint_matrix);
            for (j = 0, row = joint_matrix; j < 3; j++) {
                ((struct Moby *)((u8 *)ship_part_mobys_l01[i] + (j << 4)))->matrix[0].x = row[0];
                ((struct Moby *)((u8 *)ship_part_mobys_l01[i] + (j << 4)))->matrix[0].y = row[1];
                ((struct Moby *)((u8 *)ship_part_mobys_l01[i] + (j << 4)))->matrix[0].z = row[2];
                row += 4;
            }
            matrix_to_angles(&ship_part_mobys_l01[i]->matrix[0].x, &ship_part_mobys_l01[i]->rotation.x);
            refresh_moby_spatial_bounds_from_basis(ship_part_mobys_l01[i]);
            ship_part_mobys_l01[i]->collision = 0;
            i++;
        } while (ship_part_mobys_l01[i] != 0);
    }
}
/* localdecomp:end func_L01_0032B2C8 */
