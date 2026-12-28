#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/moby.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0056A3A8 */


extern CameraPlaceBehindHeroView mp_game_cameras_us[];
extern s32 camera_line_coll_flags_mp_us[] __attribute__((section(".sdata")));
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");
extern f32 D_L39_00242508_0056A3A8[] __attribute__((section(".sdata")));
extern s32 coll_query_moby_list_us[];
extern f32 D_L39_0024B7A0_0056A3A8;
extern s32 D_L39_0024B7BC;
__asm__(".extern D_L39_0024B7A0_0056A3A8, 4");
__asm__(".extern D_L39_0024B7BC, 4");

extern s32 camera_volumes_update(s32 player);
extern void camera_set_distance(s32 player, s32 both, f32 distance, f32 gain);
extern void camera_set_height(s32 player, f32 height, f32 gain);
extern void camera_set_arm_drag(s32 player, s32 a);
extern void camera_look_springs_h(s32 player, f32 spring, f32 damping);
extern void camera_look_springs_v(s32 player, f32 spring, f32 damping);
extern void camera_no_push_back(s32 player);
extern void camera_look_blend_on(s32 player);
extern void camera_set_collision_mask(s32 player, s32 a);
extern void camera_set_arm_sweep(s32 player, f32 x, f32 y, f32 z);
extern void camera_steer_at(s32 player, void *direction, f32 speed, f32 a);
extern void camera_lock_on_turn(s32 player, void *direction, f32 speed, f32 a);
extern s32 ball_damage_us(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(s16 *count);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern struct DamageRecord *moby_damage_record_us(s32);

static __inline__ u8 state_0056B080(struct Moby *m)
{
    return m->state;
}

/* Adjusts the camera's height, distance, springs and steering each frame to suit the player's
   current state, and notes whether a damageable enemy is within 15 units. */
void camera_follow_settings_mp_us(MpFollowCameraObject *a)
{
    s32 flag = 0;
    s32 player = a->player;
    CameraPlaceBehindHeroView *ent = &mp_game_cameras_us[player];
    MpCameraHeroState *st = &ent->st;
    CameraFollowSettingsView *p60 = (CameraFollowSettingsView *)(a->cam->unk_60);
    P210 *p210 = (P210 *)((u8 *)a->cam + 0x210);
    P260 *p260 = (P260 *)((u8 *)a->cam + 0x260);
    s32 camvol;
    s32 i;
    f32 t;
    f32 v[4];
    f32 sum;
    f32 gain;
    void *pos;
    s32 n;
    s32 k;
    CameraPlaceBehindHeroView *e;
    CameraPlaceBehindHeroView *e2;

    camvol = camera_volumes_update(player);
    if (st->unk_100 == 0x7E || st->unk_100 == 0x7A || st->unk_100 == 0x90) {
        p210->unk_4E = 1;
    }
    if (st->unk_11C == 0 || p60->timer != 0) {
        t = p60->unk_110;
        if (t > 2.0f) {
            t = 2.0f;
        }
#ifdef VERSION_KR
        {
            f32 half = t * 0.5f;
            p60->unk_104 = (D_L39_0024B7A0_0056A3A8 - 0.002f) * half + 0.002f;
        }
#else
        p60->unk_104 = (D_L39_0024B7A0_0056A3A8 - 0.002f) * (t * 0.5f) + 0.002f;
#endif
        if (st->unk_11C != 0) {
            timer_tick_us(&p60->timer);
        } else {
            p60->timer = 15;
        }
    }
    if (st->unk_104 == 0x1E) {
        a->cam->unk_130 = 0.75f;
        camera_look_springs_v(player, 0.04f, 0.2f);
    }
    if (st->unk_FC == 0xD && st->unk_144 != 0) {
        f32 ang = angle_add_us(st->angle, DEG_TO_RAD(180.0f));
        v[0] = fast_cos_us(ang);
        v[1] = fast_sin_us(ang);
        v[2] = 0.0f;
        camera_steer_at(player, v, DEG_TO_RAD(12.0f), v[2]);
        camera_look_blend_on(player);
    }
    if (st->unk_104 == 0x11) {
        p60->unk_D0 = 0.25f;
        camera_set_height(player, 0.5f, 0.003f);
        camera_line_coll_flags_mp_us[player] = 0xB4;
    } else {
        camera_set_collision_mask(player, 0x14);
        camera_line_coll_flags_mp_us[player] = 0x94;
    }
    if (st->unk_104 == 5 && non_flat_gravity_mp_us == 0) {
        a->cam->unk_130 = 0.25f;
        flag = 1;
        camera_set_height(player, 2.5f, 0.003f);
    }
    if (st->unk_104 == 0x10) {
        p60->unk_D0 = 0.25f;
    }
    if (st->unk_12C != 0 && st->unk_133 != 0 && p260->unk_00 == 0 && camvol == -1) {
        gain = 0.003f;
        camera_set_distance(player, 1, 6.75f, gain);
        if (flag == 0) {
            p60->unk_D0 = 2.0f;
            camera_set_height(player, 2.75f, gain);
        }
    }
    if (ent->fn400 != 0) {
        ent->fn400(player);
    }
    e = &mp_game_cameras_us[player];
    if (e->unk_144.w144 != 0) {
        if (p260->unk_10 < 2) {
            if (state_0056B080(e->unk_144.w144) == 0xFE || state_0056B080(e->unk_144.w144) == 0xFD) {
                e->unk_144.w144 = 0;
            } else {
                if (__builtin_fabsf(st->unk_134->rx) >= 0.3f || __builtin_fabsf(st->unk_134->ry) >= 0.3f) {
                    e->unk_144.w148 = 0x280;
                }
                e2 = &mp_game_cameras_us[player];
                if (e2->unk_144.w148 >= 0x191) {
                    timer_tick_us(&mp_game_cameras_us[player].unk_144.w148);
                    if (e2->unk_144.w148 < 0x191) {
                        e2->unk_144.w148 = 0;
                    }
                } else {
                    e2->unk_144.w148 = e2->unk_144.w148 + 1;
                    if (e2->unk_144.w148 >= 0x191) {
                        e2->unk_144.w148 = 0x190;
                    }
                    {
                        f32 part = (f32)e2->unk_144.w148 / 400.0f;
                        camera_lock_on_turn(player, e2->unk_144.w144 + 0x10, part * DEG_TO_RAD(90.0f), 0.0f);
                    }
                    camera_look_blend_on(player);
                    camera_look_springs_h(player, 0.03f, 0.2f);
                }
            }
        }
    }
    if (st->unk_100 == 0x83) {
        camera_look_blend_on(player);
        camera_look_springs_h(player, 1.0f, 1.0f);
        camera_look_springs_v(player, 0.06f, 0.2f);
        camera_no_push_back(player);
    }
    if (st->unk_100 == 0x7D) {
        camera_look_springs_h(player, 0.04f, 0.2f);
        camera_steer_at(player, st->unk_F0 + 0xC0, DEG_TO_RAD(45.0f), DEG_TO_RAD(1.0f));
        camera_set_distance(player, 0, 3.0f, 0.003f);
        camera_set_arm_sweep(player, -1.0f, -1.0f, 0.18f);
        camera_no_push_back(player);
    }
    if (p260->unk_10 < 2 && st->unk_100 != 0x83 && st->unk_100 != 0x7D &&
        (st->unk_126 != 0 || ((st->unk_100 == 0x80 || st->unk_100 == 0x84) && (st->unk_134->held & 3) != 0))) {
        camera_set_arm_drag(player, 0);
        pos = st->pos;
        camera_look_blend_on(player);
        camera_look_springs_h(player, 0.04f, 0.2f);
        {
            MpFollowCameraVars *c = a->cam;
            c->unk_16 = 0;
            c->timer = 0;
            c->timer2 = 0;
        }
    } else {
    pos = st->pos;
    if (D_L39_0024B7BC != 0) {
        MpFollowCameraVars *c = a->cam;
        f32 t;
        sum = 0.0f;
        for (i = 0; i < 4; i++) {
            v[i] = angle_between_us(ent->unk_108[i + 1], ent->unk_108[i + 2]);
            sum += v[i];
        }
        sum *= 0.25f;
        t = sum * 5.0f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        t = 1.0f - t;
        if (t < 0.3f) {
            c->timer = 0x20;
        }
        if (c->timer != 0) {
            if (timer_tick_short_us(&c->timer)) {
                c->timer2 = 0x2D;
            }
            camera_look_blend_on(player);
            c->unk_16 = c->unk_16 + 1;
            if (c->unk_16 >= 0x1F) {
                c->unk_16 = 0x1E;
            }
            camera_look_springs_h(player, (f32)c->unk_16 / 30.0f * (0.04f - 0.015f) + 0.015f, 0.2f);
            D_L39_00242508_0056A3A8[player] = 0.0f;
        } else if (c->timer2 != 0) {
            timer_tick_short_us(&c->timer2);
            D_L39_00242508_0056A3A8[player] = (f32)c->timer2 / 45.0f * BY_VERSION(-0.85f, -0.7f, -0.85f) + BY_VERSION(0.85f, 0.7f, 0.85f);
            c->unk_16 = 0;
        } else {
            c->unk_16 = 0;
            D_L39_00242508_0056A3A8[player] = BY_VERSION(0.85f, 0.7f, 0.85f);
        }
    }
    }
    p260->unk_10 = 0;
    n = ball_damage_us(pos, 15.0f, 1, st->unk_F0, 0);
    if (n > 0) {
        for (k = 0; k < n; k++) {
            struct DamageRecord *o = moby_damage_record_us(coll_query_moby_list_us[k]);
            if (o != 0 && (f32)o->steers_camera != 0.0f) {
                p260->unk_10 = 1;
                break;
            }
        }
    }
}
/* localdecomp:end func_L39_0056A3A8 */
