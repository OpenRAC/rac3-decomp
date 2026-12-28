#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/globals_movie.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

extern f32 vec_length_xy_us(void *);
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L39_00545290 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x384];
    HoverGunnerVehicle *unk_384;
    u8 pad388[0x3AC - 0x388];
    s32 player;
    f32 reticle_x;
    f32 texture;
    s32 cooldown;
    u8 pad3BC[0x3DC - 0x3BC];
    s32 timer;
    s32 timer2;
    s32 unk_3E4;
    s32 counter;
} HoverGunnerVars;


extern struct MpPlayerSettings mp_player_settings_us;
extern s32 net_camera_invert_y_us[][8];
extern s32 net_camera_invert_x_us[][8];
extern HoverVehicleGunnerUpdateView coll_hit_point_mp_us;
extern vu0_v4 coll_hit_position_mp_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_0024BC90, 4");
extern s32 local_hero_vehicle_view_mode_us;
extern s32 D_L39_0024BC90_00545290; /* the same variable; no .extern size, so the assembler reaches it through lui $at */
__asm__(".extern D_L39_0024AFC8, 4");
extern s32 hover_gunner_bomb_rumble_us;
__asm__(".extern D_L39_0024B038_00545290, 4");
extern f32 D_L39_0024B038_00545290;
__asm__(".extern D_L39_0024B03C_00545290, 4");
extern f32 D_L39_0024B03C_00545290;
__asm__(".extern D_L39_0024B040, 4");
extern f32 hover_gunner_pitch_max_degrees_us;
__asm__(".extern D_L39_0024B044, 4");
extern f32 hover_gunner_yaw_speed_us;
__asm__(".extern D_L39_0024B048, 4");
extern f32 hover_gunner_pitch_speed_us;
__asm__(".extern D_L39_0024B04C, 4");
extern f32 hover_gunner_reticle_speed_us;
__asm__(".extern D_L39_0024B050, 4");
extern f32 hover_gunner_reticle_min_x_us;
__asm__(".extern D_L39_0024B054, 4");
extern f32 hover_gunner_reticle_max_x_us;
__asm__(".extern D_L39_0024B058, 4");
extern f32 hover_gunner_reticle_min_y_us;
__asm__(".extern D_L39_0024B05C, 4");
extern f32 hover_gunner_reticle_max_y_us;
__asm__(".extern D_L39_0024B060, 4");
extern f32 hover_gunner_reticle_max_radius_us;
__asm__(".extern D_L39_0024B064, 4");
extern s32 hover_gunner_reticle_texture_blocked_us;
__asm__(".extern D_L39_0024B068, 4");
extern s32 hover_gunner_reticle_texture_ready_us;
__asm__(".extern D_L39_0024B06C, 4");
extern f32 hover_gunner_reticle_scale_us;
__asm__(".extern D_L39_0024B070, 4");
extern f32 hover_gunner_aim_scale_x_us;
__asm__(".extern D_L39_0024B074, 4");
extern f32 hover_gunner_aim_scale_x_split_us;
__asm__(".extern D_L39_0024B078, 4");
extern f32 hover_gunner_aim_scale_y_one_view_us;
__asm__(".extern D_L39_0024B07C, 4");
extern f32 hover_gunner_aim_scale_y_two_views_us;
__asm__(".extern D_L39_0024B080, 4");
extern f32 hover_gunner_aim_scale_y_more_views_us;
__asm__(".extern D_L39_0024B084, 4");
extern f32 hover_gunner_aim_ray_length_us;
__asm__(".extern D_L39_0024B088_00545290, 1");
extern u8 D_L39_0024B088_00545290;

extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern f32 fast_cos_us(f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 rumble_start_id(s32, s32);
extern s32 timer_tick_us(void *);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void hover_vehicle_drop_bomb_us(u8 *, u8 *, u32);

/*
 * Gunner's update of a vehicle for a local player: sets up the scripted camera on the first frame,
 * then orbits it with the stick, moves the bombing reticle, marks whether the point under it can
 * be bombed, and drops bombs (up to 5, one reloaded every 60 frames).
 */
void hover_vehicle_gunner_update_us(struct Moby *a0) {
    struct Moby *o = a0;
    HoverGunnerVars *ex = o->pvar;
    HoverGunnerPlayer *pl = ex->unk_384->gunner;
    vu0_v4 v;
    vu0_v4 s;
    vu0_v4 t;
    vu0_v4 w;
    f32 yaw;
    f32 pitch;
    f32 sx;
    f32 sy;
    f32 f;
    f32 cx;
    f32 cy;
    s32 b;
    s32 i;
    s32 m;
    u32 col;
    s32 sel;

    if (pl->is_local != 0 && 0.0f < ex->unk_384->unk_308) {
        if (ex->player == -1) {
            ex->cooldown = 0x2D;
            ex->reticle_x = 0.5f;
            ex->texture = 0.5f;
            ex->player = pl->player;
            o->opacity = D_L39_0024B088_00545290;
            o->mode_flags |= 0x800;
            camera_scripted_set_mp(pl->player, pl->own_camera, &pl->own_camera->pad0[0x10], 3, 0x3C, 0);
            local_hero_vehicle_view_mode_us = 2;
        } else {
            yaw = angle_add_us(pl->own_camera->angle, 3.1415927f);
            pitch = *(f32 *)&pl->own_camera->pad0[0x14];
            i = ex->unk_384->gunner->player_index;
            b = mp_player_settings_us.time[i];
            sx = 1.0f;
            if (net_camera_invert_x_us[b][i] != 0) {
                sx = -1.0f;
            }
            sy = 1.0f;
            if (net_camera_invert_y_us[b][i] != 0) {
                sy = -1.0f;
            }
            if (b == 0) {
                sy = -sy;
                sx = 1.0f;
            }
            D_L39_0024BC90_00545290 = 2;
            f = pl->unk_2534->rx * hover_gunner_yaw_speed_us * sx;
            if (pl->timer > 0) {
                f = 0.0f;
            }
            yaw = angle_add_us(yaw, f);
            f = pl->unk_2534->ry * hover_gunner_pitch_speed_us * sy;
            if (pl->timer > 0) {
                f = 0.0f;
            }
            pitch = angle_add_us(pitch, f);
            if (hover_gunner_pitch_max_degrees_us * DEG_TO_RAD(1.0f) < pitch) {
                pitch = hover_gunner_pitch_max_degrees_us * DEG_TO_RAD(1.0f);
            }
            if (pitch < D_L39_0024B03C_00545290 * DEG_TO_RAD(1.0f)) {
                pitch = D_L39_0024B03C_00545290 * DEG_TO_RAD(1.0f);
            }
            dir_from_angles_us(&v, D_L39_0024B038_00545290, yaw, pitch);
            vec_add_ab(&v, &v, &o->position);
            if (coll_line_us(&o->position, &v, 4, o, 0) != 0) {
                v = coll_hit_point_mp_us.point;
                vec_set_length_us(&w, &coll_hit_point_mp_us.n, 0.02f);
                vec_add_ab(&v, &v, &w);
            }
            if (coll_sphere_push(&v, 4, (u8 *)a0, 0.4f) != 0) {
                v = coll_hit_position_mp_us;
            }
            camera_scripted_set_position(ex->player, &v);
            v.x = 0.0f;
            v.y = pitch;
            v.z = angle_add_us(yaw, 3.1415927f);
            camera_scripted_set_angles(ex->player, &v);

            f = pl->unk_110 * hover_gunner_reticle_speed_us;
            if (pl->timer > 0) {
                f = 0.0f;
            }
            f *= fabs_asm(f);
            ex->reticle_x += f;
            if (hover_gunner_reticle_max_x_us < ex->reticle_x) {
                ex->reticle_x = hover_gunner_reticle_max_x_us;
            }
            if (ex->reticle_x < hover_gunner_reticle_min_x_us) {
                ex->reticle_x = hover_gunner_reticle_min_x_us;
            }
            f = -pl->unk_114 * hover_gunner_reticle_speed_us;
            if (pl->timer > 0) {
                f = 0.0f;
            }
            f *= fabs_asm(f);
            ex->texture += f;
            if (hover_gunner_reticle_max_y_us < ex->texture) {
                ex->texture = hover_gunner_reticle_max_y_us;
            }
            if (ex->texture < hover_gunner_reticle_min_y_us) {
                ex->texture = hover_gunner_reticle_min_y_us;
            }

            v.x = ex->reticle_x - 0.5f;
            v.y = ex->texture - 0.5f;
            v.z = 0.0f;
            v.w = 0.0f;
            f = vec_length_xy_us(&v);
            if (hover_gunner_reticle_max_radius_us < f) {
                f = hover_gunner_reticle_max_radius_us / f;
                ex->reticle_x = v.x * f + 0.5f;
                ex->texture = v.y * f + 0.5f;
            }
            yaw = fast_cos_us(pl->own_camera->unk_428 * 0.5f);
            f = -(ex->reticle_x - 0.5f);
            cx = f * yaw * (*mp_local_player_count_us < 3 ? hover_gunner_aim_scale_x_us : hover_gunner_aim_scale_x_split_us);
            f = -(ex->texture - 0.5f);
            m = *mp_local_player_count_us;
            cy = f * yaw * (m == 2 ? hover_gunner_aim_scale_y_two_views_us : (m == 1 ? hover_gunner_aim_scale_y_one_view_us : hover_gunner_aim_scale_y_more_views_us));
            dir_from_angles_us(&v, 1.0f, cx, cy);
            vec_rotate_by_matrix_us(&s, &v, pl->own_camera->unk_380);
            vec_scale_us(&t, &s, hover_gunner_aim_ray_length_us);
            vec_add_ab(&s, &t, pl->own_camera);
            if (s.z < 0.0f) {
                vec_scale_us(&t, &t, s.z / (hover_gunner_aim_ray_length_us * 0.67f) + 1.0f);
                vec_add_ab(&s, &t, pl->own_camera);
            }
            col = 0x800000FF;
            sel = hover_gunner_reticle_texture_blocked_us;
            if (coll_line_us(pl->own_camera, &s, 2, o, 0) != 0) {
                if (coll_hit_point_mp_us.point.z < o->position.z - 0.5f) {
                    col = 0x8000FF00;
                    sel = hover_gunner_reticle_texture_ready_us;
                }
            }
            reticle_marker_add(pl->player, o, col, 0, sel, -1, 4, hover_gunner_reticle_scale_us, 0.0f, 90.0f,
                              ex->reticle_x, ex->texture, 40.0f, 40.0f);
            if (ex->timer > 0) {
                ex->counter++;
                if (ex->unk_3E4 > 10) {
                    ex->unk_3E4 = 10;
                }
            } else {
                ex->counter = 0;
            }
            if (sel == hover_gunner_reticle_texture_ready_us && pl->timer == 0 && (pl->unk_2534->pressed & 0x28) &&
                ex->cooldown <= 0 && ex->timer > 0 && ex->counter >= 3) {
                if (mp_match_settings_ptr_us->options.unlimited_ammo == 0) {
                    ex->timer--;
                }
                rumble_start_id(hover_gunner_bomb_rumble_us, (s32)pl->unk_2534);
                hover_vehicle_drop_bomb_us((u8 *)a0, (u8 *)&coll_hit_point_mp_us, 0xFFFFFFFF);
                ex->timer2 = 60;
            }
            ex->timer2--;
            if (ex->timer2 <= 0 && ex->timer < 5) {
                ex->timer++;
                ex->timer2 = 60;
            }
        }
    }
    timer_tick_us(&ex->cooldown);
}
/* localdecomp:end func_L39_00545290 */
