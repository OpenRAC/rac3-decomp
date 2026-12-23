#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_vehicle_gunner_update.h"

/* declared by functions of L39_00545498.c, which this file was cut from */
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);

/* localdecomp:start func_L39_00545B20 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x1A4 - 0x108];
    s32 f1A4;
} HoverGunnerPad;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x380 - 0x1C];
    u8 m380[0x40];
    u8 pad3C0[0x428 - 0x3C0];
    f32 f428;
} HoverGunnerCamera;

typedef struct {
    u8 pad0[0x110];
    f32 f110;
    f32 f114;
    u8 pad118[0x320 - 0x118];
    s16 h320;
    u8 pad322[0x1A14 - 0x322];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x2530 - 0x24CA];
    HoverGunnerCamera *f2530;
    HoverGunnerPad *f2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 f2544;
} HoverGunnerPlayer;

typedef struct {
    u8 pad0[0x2DC];
    HoverGunnerPlayer *f2DC;
    u8 pad2E0[0x308 - 0x2E0];
    f32 f308;
} HoverGunnerVehicle;

typedef struct {
    u8 pad0[0x384];
    HoverGunnerVehicle *f384;
    u8 pad388[0x3AC - 0x388];
    s32 camera_index;
    f32 reticle_x;
    f32 reticle_y;
    s32 cooldown;
    u8 pad3BC[0x3DC - 0x3BC];
    s32 ammo;
    s32 reload_timer;
    s32 f3E4;
    s32 f3E8;
} HoverGunnerVars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x23 - 0x20];
    u8 b23;
    u8 pad24[0x34 - 0x24];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    HoverGunnerVars *ex;
} HoverGunnerMoby;

typedef struct { u8 pad[0xA4]; u8 fA4[4]; } T_00545B20;
typedef struct { vu0_v4 p; vu0_v4 q; vu0_v4 n; } H_00545B20;

extern T_00545B20 mp_player_settings;
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern H_00545B20 coll_hit_point_mp;
extern vu0_v4 coll_hit_position;
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241640, 16");
extern u8 *mp_match_settings_ptr;
__asm__(".extern D_L39_0024BB90, 4");
extern s32 local_hero_vehicle_view_mode;
extern s32 local_hero_vehicle_view_mode_00545B20; /* the same variable; no .extern size, so the assembler reaches it through lui $at */
__asm__(".extern D_L39_0024AEB8, 4");
extern s32 hover_gunner_bomb_rumble;
__asm__(".extern D_L39_0024AF28, 4");
extern f32 hover_gunner_camera_distance;
__asm__(".extern D_L39_0024AF2C, 4");
extern f32 hover_gunner_pitch_min_degrees;
__asm__(".extern D_L39_0024AF30, 4");
extern f32 hover_gunner_pitch_max_degrees;
__asm__(".extern D_L39_0024AF34, 4");
extern f32 hover_gunner_yaw_speed;
__asm__(".extern D_L39_0024AF38, 4");
extern f32 hover_gunner_pitch_speed;
__asm__(".extern D_L39_0024AF3C, 4");
extern f32 hover_gunner_reticle_speed;
__asm__(".extern D_L39_0024AF40, 4");
extern f32 hover_gunner_reticle_min_x;
__asm__(".extern D_L39_0024AF44, 4");
extern f32 hover_gunner_reticle_max_x;
__asm__(".extern D_L39_0024AF48, 4");
extern f32 hover_gunner_reticle_min_y;
__asm__(".extern D_L39_0024AF4C, 4");
extern f32 hover_gunner_reticle_max_y;
__asm__(".extern D_L39_0024AF50, 4");
extern f32 hover_gunner_reticle_max_radius;
__asm__(".extern D_L39_0024AF54, 4");
extern s32 hover_gunner_reticle_texture_blocked;
__asm__(".extern D_L39_0024AF58, 4");
extern s32 hover_gunner_reticle_texture_ready;
__asm__(".extern D_L39_0024AF5C, 4");
extern f32 hover_gunner_reticle_scale;
__asm__(".extern D_L39_0024AF60, 4");
extern f32 hover_gunner_aim_scale_x;
__asm__(".extern D_L39_0024AF64, 4");
extern f32 hover_gunner_aim_scale_x_split;
__asm__(".extern D_L39_0024AF68, 4");
extern f32 hover_gunner_aim_scale_y_one_view;
__asm__(".extern D_L39_0024AF6C, 4");
extern f32 hover_gunner_aim_scale_y_two_views;
__asm__(".extern D_L39_0024AF70, 4");
extern f32 hover_gunner_aim_scale_y_more_views;
__asm__(".extern D_L39_0024AF74, 4");
extern f32 hover_gunner_aim_ray_length;
__asm__(".extern D_L39_0024AF78, 1");
extern u8 D_L39_0024AF78;

extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_cos(f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 rumble_start_id(s32, s32);
extern s32 timer_tick(void *);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void hover_vehicle_drop_bomb(u8 *, u8 *, u32);

/* Gunner's update of a vehicle for a local player: sets up the scripted camera on the first
   frame, then orbits it with the stick, moves the bombing reticle, marks whether the point under
   it can be bombed, and drops bombs (up to 5, one reloaded every 50 frames). */
void hover_vehicle_gunner_update(u8 *moby) {
    HoverGunnerMoby *o = (HoverGunnerMoby *)moby;
    HoverGunnerVars *pvars = o->ex;
    HoverGunnerPlayer *gunner = pvars->f384->f2DC;
    vu0_v4 point;
    vu0_v4 s;
    vu0_v4 t;
    vu0_v4 w;
    f32 yaw;
    f32 pitch;
    f32 turn_sign;
    f32 look_sign;
    f32 f;
    f32 aim_yaw;
    f32 aim_pitch;
    s32 b;
    s32 i;
    s32 m;
    u32 color;
    s32 reticle;

    if (gunner->b1A14 != 0 && 0.0f < pvars->f384->f308) {
        if (pvars->camera_index == -1) {
            pvars->cooldown = 0x2D;
            pvars->reticle_x = 0.5f;
            pvars->reticle_y = 0.5f;
            pvars->camera_index = gunner->b24C9;
            o->b23 = D_L39_0024AF78;
            o->h34 |= 0x800;
            camera_scripted_set_mp(gunner->b24C9, gunner->f2530, &gunner->f2530->pad0[0x10], 3, 0x3C, 0);
            local_hero_vehicle_view_mode = 2;
        } else {
            yaw = angle_add(gunner->f2530->f18, 3.1415927f);
            pitch = *(f32 *)&gunner->f2530->pad0[0x14];
            i = pvars->f384->f2DC->f2544;
            b = mp_player_settings.fA4[i];
            turn_sign = 1.0f;
            if (net_camera_invert_x[b][i] != 0) {
                turn_sign = -1.0f;
            }
            look_sign = 1.0f;
            if (net_camera_invert_y[b][i] != 0) {
                look_sign = -1.0f;
            }
            if (b == 0) {
                look_sign = -look_sign;
                turn_sign = 1.0f;
            }
            local_hero_vehicle_view_mode_00545B20 = 2;
            f = gunner->f2534->f100 * hover_gunner_yaw_speed * turn_sign;
            if (gunner->h320 > 0) {
                f = 0.0f;
            }
            yaw = angle_add(yaw, f);
            f = gunner->f2534->f104 * hover_gunner_pitch_speed * look_sign;
            if (gunner->h320 > 0) {
                f = 0.0f;
            }
            pitch = angle_add(pitch, f);
            if (hover_gunner_pitch_max_degrees * 0.017453292f < pitch) {
                pitch = hover_gunner_pitch_max_degrees * 0.017453292f;
            }
            if (pitch < hover_gunner_pitch_min_degrees * 0.017453292f) {
                pitch = hover_gunner_pitch_min_degrees * 0.017453292f;
            }
            dir_from_angles(&point, hover_gunner_camera_distance, yaw, pitch);
            vec_add_ab(&point, &point, &o->pos);
            if (coll_line(&o->pos, &point, 4, o, 0) != 0) {
                point = coll_hit_point_mp.p;
                vec_set_length(&w, &coll_hit_point_mp.n, 0.02f);
                vec_add_ab(&point, &point, &w);
            }
            if (coll_sphere_push(&point, 4, moby, 0.4f) != 0) {
                point = coll_hit_position;
            }
            camera_scripted_set_position(pvars->camera_index, &point);
            point.x = 0.0f;
            point.y = pitch;
            point.z = angle_add(yaw, 3.1415927f);
            camera_scripted_set_angles(pvars->camera_index, &point);

            f = gunner->f110 * hover_gunner_reticle_speed;
            if (gunner->h320 > 0) {
                f = 0.0f;
            }
            f *= fabs_asm(f);
            pvars->reticle_x += f;
            if (hover_gunner_reticle_max_x < pvars->reticle_x) {
                pvars->reticle_x = hover_gunner_reticle_max_x;
            }
            if (pvars->reticle_x < hover_gunner_reticle_min_x) {
                pvars->reticle_x = hover_gunner_reticle_min_x;
            }
            f = -gunner->f114 * hover_gunner_reticle_speed;
            if (gunner->h320 > 0) {
                f = 0.0f;
            }
            f *= fabs_asm(f);
            pvars->reticle_y += f;
            if (hover_gunner_reticle_max_y < pvars->reticle_y) {
                pvars->reticle_y = hover_gunner_reticle_max_y;
            }
            if (pvars->reticle_y < hover_gunner_reticle_min_y) {
                pvars->reticle_y = hover_gunner_reticle_min_y;
            }

            point.x = pvars->reticle_x - 0.5f;
            point.y = pvars->reticle_y - 0.5f;
            point.z = 0.0f;
            point.w = 0.0f;
            f = vec_length_xy(&point);
            if (hover_gunner_reticle_max_radius < f) {
                f = hover_gunner_reticle_max_radius / f;
                pvars->reticle_x = point.x * f + 0.5f;
                pvars->reticle_y = point.y * f + 0.5f;
            }
            yaw = fast_cos(gunner->f2530->f428 * 0.5f);
            f = -(pvars->reticle_x - 0.5f);
            aim_yaw = f * yaw * (*mp_local_player_count < 3 ? hover_gunner_aim_scale_x : hover_gunner_aim_scale_x_split);
            f = -(pvars->reticle_y - 0.5f);
            m = *mp_local_player_count;
            aim_pitch = f * yaw * (m == 2 ? hover_gunner_aim_scale_y_two_views : (m == 1 ? hover_gunner_aim_scale_y_one_view : hover_gunner_aim_scale_y_more_views));
            dir_from_angles(&point, 1.0f, aim_yaw, aim_pitch);
            vec_rotate_by_matrix(&s, &point, gunner->f2530->m380);
            vec_scale(&t, &s, hover_gunner_aim_ray_length);
            vec_add_ab(&s, &t, gunner->f2530);
            if (s.z < 0.0f) {
                vec_scale(&t, &t, s.z / (hover_gunner_aim_ray_length * 0.67f) + 1.0f);
                vec_add_ab(&s, &t, gunner->f2530);
            }
            color = 0x800000FF;
            reticle = hover_gunner_reticle_texture_blocked;
            if (coll_line(gunner->f2530, &s, 2, o, 0) != 0) {
                if (coll_hit_point_mp.p.z < o->pos.z - 0.5f) {
                    color = 0x8000FF00;
                    reticle = hover_gunner_reticle_texture_ready;
                }
            }
            reticle_marker_add(gunner->b24C9, o, color, 0, reticle, -1, 4, hover_gunner_reticle_scale, 0.0f, 90.0f,
                              pvars->reticle_x, pvars->reticle_y, 40.0f, 40.0f);
            if (pvars->ammo > 0) {
                pvars->f3E8++;
                if (pvars->f3E4 > 10) {
                    pvars->f3E4 = 10;
                }
            } else {
                pvars->f3E8 = 0;
            }
            if (reticle == hover_gunner_reticle_texture_ready && gunner->h320 == 0 && (gunner->f2534->f1A4 & 0x28) &&
                pvars->cooldown <= 0 && pvars->ammo > 0 && pvars->f3E8 >= 3) {
                if (*(s8 *)(mp_match_settings_ptr + 0x19B) == 0) {
                    pvars->ammo--;
                }
                rumble_start_id(hover_gunner_bomb_rumble, (s32)gunner->f2534);
                hover_vehicle_drop_bomb(moby, (u8 *)&coll_hit_point_mp, 0xFFFFFFFF);
                pvars->reload_timer = 50;
            }
            pvars->reload_timer--;
            if (pvars->reload_timer <= 0 && pvars->ammo < 5) {
                pvars->ammo++;
                pvars->reload_timer = 50;
            }
        }
    }
    timer_tick(&pvars->cooldown);
}
/* localdecomp:end func_L39_00545B20 */
