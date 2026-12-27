#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/camera_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_0056B080 */


extern CameraPlaceBehindHeroView mp_game_cameras[];
extern s32 camera_line_coll_flags_mp[] __attribute__((section(".sdata")));
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");
extern f32 D_L39_00242388[] __attribute__((section(".sdata")));
extern s32 coll_query_moby_list[];
extern f32 D_L39_0024B690;
extern s32 D_L39_0024B6AC;
__asm__(".extern D_L39_0024B690, 4");
__asm__(".extern D_L39_0024B6AC, 4");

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
extern s32 ball_damage(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(s16 *count);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern struct DamageRecord *moby_damage_record(s32);

/* Returns the state byte of a moby. */
static __inline__ u8 state_0056B080(struct Moby *moby)
{
    return moby->state;
}

/* Adjusts the camera's height, distance, springs and steering each frame to suit the player's
   current state, and notes whether a damageable enemy is within 15 units. */
void camera_follow_settings_mp(MpFollowCameraObject *camera)
{
    s32 keep_height = 0;
    s32 player = camera->player;
    CameraPlaceBehindHeroView *entry = &mp_game_cameras[player];
    MpCameraHeroState *st = &entry->st;
    CameraFollowSettingsView *p60 = (CameraFollowSettingsView *)(camera->cam->unk_60);
    P210 *p210 = (P210 *)((u8 *)camera->cam + 0x210);
    P260 *p260 = (P260 *)((u8 *)camera->cam + 0x260);
    s32 camvol;
    s32 i;
    f32 t;
    f32 v[4];
    f32 sum;
    f32 gain;
    void *pos;
    s32 count;
    s32 k;
    CameraPlaceBehindHeroView *e;
    CameraPlaceBehindHeroView *e2;

    camvol = camera_volumes_update(player);
    if (st->unk_100 == 0x7E || st->unk_100 == 0x7A || st->unk_100 == 0x90) {
        p210->unk_4E = 1;
    }
    if (st->unk_11C == 0 || p60->unk_114 != 0) {
        t = p60->unk_110;
        if (t > 2.0f) {
            t = 2.0f;
        }
        p60->unk_104 = (D_L39_0024B690 - 0.002f) * (t * 0.5f) + 0.002f;
        if (st->unk_11C != 0) {
            timer_tick(&p60->unk_114);
        } else {
            p60->unk_114 = 12;
        }
    }
    if (st->unk_104 == 0x1E) {
        camera->cam->unk_130 = 0.75f;
        camera_look_springs_v(player, 0.04f, 0.2f);
    }
    if (st->unk_FC == 0xD && st->unk_144 != 0) {
        f32 ang = angle_add(st->angle, 3.1415927f);
        v[0] = fast_cos(ang);
        v[1] = fast_sin(ang);
        v[2] = 0.0f;
        camera_steer_at(player, v, 0.20943952f, v[2]);
        camera_look_blend_on(player);
    }
    if (st->unk_104 == 0x11) {
        p60->unk_D0 = 0.25f;
        camera_set_height(player, 0.5f, 0.003f);
        camera_line_coll_flags_mp[player] = 0xB4;
    } else {
        camera_set_collision_mask(player, 0x14);
        camera_line_coll_flags_mp[player] = 0x94;
    }
    if (st->unk_104 == 5 && non_flat_gravity_mp == 0) {
        camera->cam->unk_130 = 0.25f;
        keep_height = 1;
        camera_set_height(player, 2.5f, 0.003f);
    }
    if (st->unk_104 == 0x10) {
        p60->unk_D0 = 0.25f;
    }
    if (st->unk_12C != 0 && st->unk_133 != 0 && p260->unk_00 == 0 && camvol == -1) {
        gain = 0.003f;
        camera_set_distance(player, 1, 6.75f, gain);
        if (keep_height == 0) {
            p60->unk_D0 = 2.0f;
            camera_set_height(player, 2.75f, gain);
        }
    }
    if (entry->fn400 != 0) {
        entry->fn400(player);
    }
    e = &mp_game_cameras[player];
    if (e->unk_144.w144 != 0) {
        if (p260->unk_10 < 2) {
            if (state_0056B080(e->unk_144.w144) == 0xFE || state_0056B080(e->unk_144.w144) == 0xFD) {
                e->unk_144.w144 = 0;
            } else {
                if (__builtin_fabsf(st->unk_134->rx) >= 0.3f || __builtin_fabsf(st->unk_134->ry) >= 0.3f) {
                    e->unk_144.w148 = 0x215;
                }
                e2 = &mp_game_cameras[player];
                if (e2->unk_144.w148 >= 0x14E) {
                    timer_tick(&mp_game_cameras[player].unk_144.w148);
                    if (e2->unk_144.w148 < 0x14E) {
                        e2->unk_144.w148 = 0;
                    }
                } else {
                    e2->unk_144.w148 = e2->unk_144.w148 + 1;
                    if (e2->unk_144.w148 >= 0x14E) {
                        e2->unk_144.w148 = 0x14D;
                    }
                    camera_lock_on_turn(player, e2->unk_144.w144 + 0x10, (f32)e2->unk_144.w148 / 333.0f * 1.5707964f, 0.0f);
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
        camera_steer_at(player, st->unk_F0 + 0xC0, 0.7853982f, 0.017453292f);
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
            MpFollowCameraVars *c = camera->cam;
            c->unk_16 = 0;
            c->unk_12 = 0;
            c->unk_14 = 0;
        }
    } else {
    pos = st->pos;
    if (D_L39_0024B6AC != 0) {
        MpFollowCameraVars *c = camera->cam;
        f32 t;
        sum = 0.0f;
        for (i = 0; i < 4; i++) {
            v[i] = angle_between(entry->unk_108[i + 1], entry->unk_108[i + 2]);
            sum += v[i];
        }
        sum *= 0.25f;
        t = sum * 5.0f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        t = 1.0f - t;
        if (t < 0.3f) {
            c->unk_12 = 0x1B;
        }
        if (c->unk_12 != 0) {
            if (timer_tick_short(&c->unk_12)) {
                c->unk_14 = 0x25;
            }
            camera_look_blend_on(player);
            c->unk_16 = c->unk_16 + 1;
            if (c->unk_16 >= 0x1A) {
                c->unk_16 = 0x19;
            }
            camera_look_springs_h(player, (f32)c->unk_16 / 25.0f * (0.04f - 0.015f) + 0.015f, 0.2f);
            D_L39_00242388[player] = 0.0f;
        } else if (c->unk_14 != 0) {
            timer_tick_short(&c->unk_14);
            D_L39_00242388[player] = (f32)c->unk_14 / 37.0f * -0.85f + 0.85f;
            c->unk_16 = 0;
        } else {
            c->unk_16 = 0;
            D_L39_00242388[player] = 0.85f;
        }
    }
    }
    p260->unk_10 = 0;
    count = ball_damage(pos, 15.0f, 1, st->unk_F0, 0);
    if (count > 0) {
        for (k = 0; k < count; k++) {
            struct DamageRecord *o = moby_damage_record(coll_query_moby_list[k]);
            if (o != 0 && (f32)o->unk_0B[2] != 0.0f) {
                p260->unk_10 = 1;
                break;
            }
        }
    }
}
/* localdecomp:end func_L39_0056B080 */
