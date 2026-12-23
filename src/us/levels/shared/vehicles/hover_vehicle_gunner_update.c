#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00545B20 (src/levels/shared/L39_00545B20.c) */
extern f32 func_003887A0(void *);
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L39_00545290 */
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
    s32 f3AC;
    f32 f3B0;
    f32 f3B4;
    s32 f3B8;
    u8 pad3BC[0x3DC - 0x3BC];
    s32 f3DC;
    s32 f3E0;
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

extern T_00545B20 mp_player_settings_us;
extern s32 net_camera_invert_y_us[][8];
extern s32 net_camera_invert_x_us[][8];
extern H_00545B20 coll_hit_point_mp_us;
extern vu0_v4 coll_hit_position_mp_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002417C0, 16");
extern u8 *mp_match_settings_ptr_us;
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

extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void func_00388830(void *, void *, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern f32 func_003887A0(void *);
extern f32 func_00388960(f32);
extern void func_003888C8(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 rumble_start_id(s32, s32);
extern s32 func_00388398(void *);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern void hover_vehicle_drop_bomb(u8 *, u8 *, u32);

void hover_vehicle_gunner_update(u8 *a0) {
    HoverGunnerMoby *o = (HoverGunnerMoby *)a0;
    HoverGunnerVars *ex = o->ex;
    HoverGunnerPlayer *pl = ex->f384->f2DC;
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

    if (pl->b1A14 != 0 && 0.0f < ex->f384->f308) {
        if (ex->f3AC == -1) {
            ex->f3B8 = 0x2D;
            ex->f3B0 = 0.5f;
            ex->f3B4 = 0.5f;
            ex->f3AC = pl->b24C9;
            o->b23 = D_L39_0024B088_00545290;
            o->h34 |= 0x800;
            camera_scripted_set_mp(pl->b24C9, pl->f2530, &pl->f2530->pad0[0x10], 3, 0x3C, 0);
            local_hero_vehicle_view_mode_us = 2;
        } else {
            yaw = func_00389380(pl->f2530->f18, 3.1415927f);
            pitch = *(f32 *)&pl->f2530->pad0[0x14];
            i = ex->f384->f2DC->f2544;
            b = mp_player_settings_us.fA4[i];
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
            f = pl->f2534->f100 * hover_gunner_yaw_speed_us * sx;
            if (pl->h320 > 0) {
                f = 0.0f;
            }
            yaw = func_00389380(yaw, f);
            f = pl->f2534->f104 * hover_gunner_pitch_speed_us * sy;
            if (pl->h320 > 0) {
                f = 0.0f;
            }
            pitch = func_00389380(pitch, f);
            if (hover_gunner_pitch_max_degrees_us * 0.017453292f < pitch) {
                pitch = hover_gunner_pitch_max_degrees_us * 0.017453292f;
            }
            if (pitch < D_L39_0024B03C_00545290 * 0.017453292f) {
                pitch = D_L39_0024B03C_00545290 * 0.017453292f;
            }
            func_0037E4B8(&v, D_L39_0024B038_00545290, yaw, pitch);
            vec_add_ab(&v, &v, &o->pos);
            if (func_003CE740(&o->pos, &v, 4, o, 0) != 0) {
                v = coll_hit_point_mp_us.p;
                func_00388830(&w, &coll_hit_point_mp_us.n, 0.02f);
                vec_add_ab(&v, &v, &w);
            }
            if (coll_sphere_push(&v, 4, a0, 0.4f) != 0) {
                v = coll_hit_position_mp_us;
            }
            camera_scripted_set_position(ex->f3AC, &v);
            v.x = 0.0f;
            v.y = pitch;
            v.z = func_00389380(yaw, 3.1415927f);
            camera_scripted_set_angles(ex->f3AC, &v);

            f = pl->f110 * hover_gunner_reticle_speed_us;
            if (pl->h320 > 0) {
                f = 0.0f;
            }
            f *= fabs_asm(f);
            ex->f3B0 += f;
            if (hover_gunner_reticle_max_x_us < ex->f3B0) {
                ex->f3B0 = hover_gunner_reticle_max_x_us;
            }
            if (ex->f3B0 < hover_gunner_reticle_min_x_us) {
                ex->f3B0 = hover_gunner_reticle_min_x_us;
            }
            f = -pl->f114 * hover_gunner_reticle_speed_us;
            if (pl->h320 > 0) {
                f = 0.0f;
            }
            f *= fabs_asm(f);
            ex->f3B4 += f;
            if (hover_gunner_reticle_max_y_us < ex->f3B4) {
                ex->f3B4 = hover_gunner_reticle_max_y_us;
            }
            if (ex->f3B4 < hover_gunner_reticle_min_y_us) {
                ex->f3B4 = hover_gunner_reticle_min_y_us;
            }

            v.x = ex->f3B0 - 0.5f;
            v.y = ex->f3B4 - 0.5f;
            v.z = 0.0f;
            v.w = 0.0f;
            f = func_003887A0(&v);
            if (hover_gunner_reticle_max_radius_us < f) {
                f = hover_gunner_reticle_max_radius_us / f;
                ex->f3B0 = v.x * f + 0.5f;
                ex->f3B4 = v.y * f + 0.5f;
            }
            yaw = func_00388960(pl->f2530->f428 * 0.5f);
            f = -(ex->f3B0 - 0.5f);
            cx = f * yaw * (*mp_local_player_count_us < 3 ? hover_gunner_aim_scale_x_us : hover_gunner_aim_scale_x_split_us);
            f = -(ex->f3B4 - 0.5f);
            m = *mp_local_player_count_us;
            cy = f * yaw * (m == 2 ? hover_gunner_aim_scale_y_two_views_us : (m == 1 ? hover_gunner_aim_scale_y_one_view_us : hover_gunner_aim_scale_y_more_views_us));
            func_0037E4B8(&v, 1.0f, cx, cy);
            func_003888C8(&s, &v, pl->f2530->m380);
            func_003886E8(&t, &s, hover_gunner_aim_ray_length_us);
            vec_add_ab(&s, &t, pl->f2530);
            if (s.z < 0.0f) {
                func_003886E8(&t, &t, s.z / (hover_gunner_aim_ray_length_us * 0.67f) + 1.0f);
                vec_add_ab(&s, &t, pl->f2530);
            }
            col = 0x800000FF;
            sel = hover_gunner_reticle_texture_blocked_us;
            if (func_003CE740(pl->f2530, &s, 2, o, 0) != 0) {
                if (coll_hit_point_mp_us.p.z < o->pos.z - 0.5f) {
                    col = 0x8000FF00;
                    sel = hover_gunner_reticle_texture_ready_us;
                }
            }
            reticle_marker_add(pl->b24C9, o, col, 0, sel, -1, 4, hover_gunner_reticle_scale_us, 0.0f, 90.0f,
                              ex->f3B0, ex->f3B4, 40.0f, 40.0f);
            if (ex->f3DC > 0) {
                ex->f3E8++;
                if (ex->f3E4 > 10) {
                    ex->f3E4 = 10;
                }
            } else {
                ex->f3E8 = 0;
            }
            if (sel == hover_gunner_reticle_texture_ready_us && pl->h320 == 0 && (pl->f2534->f1A4 & 0x28) &&
                ex->f3B8 <= 0 && ex->f3DC > 0 && ex->f3E8 >= 3) {
                if (*(s8 *)(mp_match_settings_ptr_us + 0x19B) == 0) {
                    ex->f3DC--;
                }
                rumble_start_id(hover_gunner_bomb_rumble_us, (s32)pl->f2534);
                hover_vehicle_drop_bomb(a0, (u8 *)&coll_hit_point_mp_us, 0xFFFFFFFF);
                ex->f3E0 = 60;
            }
            ex->f3E0--;
            if (ex->f3E0 <= 0 && ex->f3DC < 5) {
                ex->f3DC++;
                ex->f3E0 = 60;
            }
        }
    }
    func_00388398(&ex->f3B8);
}
/* localdecomp:end func_L39_00545290 */
