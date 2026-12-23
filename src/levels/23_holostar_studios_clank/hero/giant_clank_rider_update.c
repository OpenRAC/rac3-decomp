#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_4C2CE8;
typedef struct { V4_4C2CE8 m[4]; } Mtx_4C2CE8;
typedef struct { u8 p0[0x10]; u8 b10; } RiderAnimSequence;
typedef struct { u8 p0[0x48]; RiderAnimSequence *a48[1]; } RiderAnimClass;
typedef struct {
    u8 p0[5];
    u8 b5;
    u8 p6[2];
    f32 f8;
    u8 pC[0x15];
    u8 b21;
    u8 p22[6];
    f32 f28;
} GiantClankArmLayer;
typedef struct {
    u8 p0[0x10];
    V4_4C2CE8 v10;
    u8 p20[4];
    RiderAnimClass *p24;
    u8 p28[0xC];
    u16 h34;
    u8 p36[0xA];
    u8 b40, b41, b42, b43;
    f32 f44, f48, f4C;
    u8 p50[8];
    s32 w58;
    s32 w5C;
    u8 p60[0xF];
    u8 b6F;
    u8 p70[0x50];
    u8 aC0[0x30];
    u8 aF0[0x10];
} GiantClankMoby;
typedef struct {
    V4_4C2CE8 v0;
    u8 p10[0x80 - 0x10];
    V4_4C2CE8 v80;
    V4_4C2CE8 v90;
    u8 pA0[0x1E0 - 0xA0];
    s16 h1E0;
    s16 h1E2;
    u8 p1E4[0x238 - 0x1E4];
    s32 w238;
    u8 p23C[0x35C - 0x23C];
    s32 w35C;
    u8 p360[0x500 - 0x360];
    V4_4C2CE8 v500;
    u8 p510[0xBF8 - 0x510];
    GiantClankMoby *wBF8;
    u8 pBFC[0x1420 - 0xBFC];
    V4_4C2CE8 v1420;
    u8 p1430[4];
    s16 h1434;
    u8 b1436;
    u8 p1437;
    f32 f1438;
    u8 p143C[0x16B0 - 0x143C];
    s32 w16B0;
    u8 p16B4[0x1A80 - 0x16B4];
    GiantClankArmLayer *w1A80;
    u8 p1A84[0x1A8C - 0x1A84];
    s32 w1A8C;
    s32 w1A90;
    s32 w1A94;
    s32 w1A98;
    u8 p1A9C[0x22C0 - 0x1A9C];
    V4_4C2CE8 v22C0;
    u8 p22D0[0x25C0 - 0x22D0];
    GiantClankMoby *w25C0;
    s32 w25C4;
    u8 p25C8[0x25E4 - 0x25C8];
    u8 b25E4;
    u8 p25E5[0x25F8 - 0x25E5];
    s32 w25F8;
    u8 p25FC[0x2838 - 0x25FC];
    f32 f2838;
    u8 p283C[0x286C - 0x283C];
    u8 *p286C;
    u8 p2870[0x2888 - 0x2870];
    s16 h2888;
    s16 h288A;
    s16 h288C;
    u8 p288E[0x28A8 - 0x288E];
    s16 h28A8;
    s16 h28AA;
} GiantClankHeroState;
typedef struct {
    u8 p0[0x12F8];
    f32 f12F8;
    u8 p12FC[0x1334 - 0x12FC];
    f32 f1334;
    f32 f1338;
    u8 p133C[0x1458 - 0x133C];
    f32 f1458;
    u8 p145C[0x1494 - 0x145C];
    f32 f1494;
    f32 f1498;
} S_4C3330;

/* localdecomp:start func_L23_004C2CE8 */
extern GiantClankHeroState hero;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 giant_clank_rider_keyframes[];
extern void moby_joint_matrix(void *, s32, Mtx_4C2CE8 *);
extern void copy_matrix_rows3(void *, void *);
extern void matrix_to_angles(void *, void *);
extern s32 moby_anim_frame(GiantClankMoby *, s32, s32, void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);

/* Outside level 23, seats the hero's own moby on joint 5 of the controlled body and advances its
   animation 0x65; hides it while that body is hidden. */
void giant_clank_rider_update(void)
{
    Mtx_4C2CE8 matrix;
    GiantClankMoby *rider;

    if (level_current == 0x17) {
        return;
    }
    rider = hero.wBF8;
    rider->b6F = 0;
    if ((*(u8 *)&hero.w25C0->h34 ^ 1) & 1) {
        moby_joint_matrix(hero.w25C0, 5, &matrix);
        rider->v10 = matrix.m[3];
        copy_matrix_rows3(rider->aC0, &matrix);
        matrix_to_angles(rider->aC0, rider->aF0);
        rider->h34 &= ~0x41;
        if (rider->b43 != 0x65) {
            rider->b42 = 0x65;
            rider->b43 = 0x65;
            rider->b40 = 1;
            rider->w58 = moby_anim_frame(rider, 0x65, 1, giant_clank_rider_keyframes);
            rider->w5C = moby_anim_frame(rider, rider->b43, rider->b41, giant_clank_rider_keyframes + 0x600);
        } else if (rider->b42 == rider->b43) {
            rider->f44 += rider->f48 * rider->f4C;
        } else {
            rider->f44 += rider->f4C;
        }
        if (rider->f44 >= 1.0f) {
            rider->b40 = rider->b41;
            rider->w58 = (s32)giant_clank_rider_keyframes;
            copy_memory_aligned(giant_clank_rider_keyframes, giant_clank_rider_keyframes + 0x600, 0x600);
            rider->b41++;
            if (rider->b41 >= rider->p24->a48[rider->b43]->b10) {
                rider->b41 = 0;
            }
            rider->w5C = moby_anim_frame(rider, rider->b43, rider->b41, giant_clank_rider_keyframes + 0x600);
            rider->f44 = (rider->f44 - 1.0f) / rider->f4C;
            rider->f4C = *(f32 *)rider->w58;
            rider->f44 *= rider->f4C;
        }
        moby_update_bounds(rider);
    } else {
        rider->h34 |= 0x41;
    }
}
/* localdecomp:end func_L23_004C2CE8 */

/* localdecomp:start func_L23_004C2EF0 */
extern u8 *hero_pad;
extern s32 giant_clank_arm_layer_buffer;
__asm__(".extern D_L23_001DBD6C, 4");
extern f32 giant_clank_size_scale;
__asm__(".extern D_L23_001DBCCC, 4");
extern u8 *holostar_boss_moby;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 charge_shot_exists(void *);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern void charge_shot_hold(void *, V4_4C2CE8, s32);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(void *, void *);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);
extern void moby_anim_layer_update(void *, void *);
extern s32 timer_tick(void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern u8 *auto_l23_aim_find_target(void *, V4_4C2CE8 *, V4_4C2CE8 *, f32, f32, void *, void *, void *);
extern s32 hero_play_sound(s32, s32);
extern u8 *giant_clank_shot_spawn(void *src, V4_4C2CE8 *pos, s32 arg);

/* Handles the weapons of body kind 2 (probably Giant Clank): triangle fires a special attack
   with a cooldown, and holding circle raises an arm animation layer and fires two shots at the
   auto-aim target every few frames. */
void giant_clank_weapons_update(void)
{
    V4_4C2CE8 muzzle_pos;
    V4_4C2CE8 aim_dir;
    s32 aim_out[3];
    s32 allow_fire;
    s32 i;
    f32 angle;

    if (hero.h1E0 != 0 || hero.w25C4 == 0x74) {
        return;
    }
    if (hero.w25C4 == 1 && hero.w1A98 == 0 && pad_pressed_within(0x10, 6, 0, 0) != 0 && charge_shot_exists(hero.w25C0) == 0) {
        hero.w1A98 = 0x96;
        hero_point_local(&muzzle_pos, 1, 2.0f, -2.1f, 8.7f);
        charge_shot_hold(hero.w25C0, muzzle_pos, 1);
    }
    allow_fire = 1;
    if (hero.w25C4 == 0x61 || hero.w25C4 == 0x62) {
        allow_fire = 0;
    }
    if (hero.w1A8C != 0) {
        if (hero.w1A80 != 0) {
            if (hero.w1A80->b5 & 2) {
                hero.w1A90 = 1;
            }
            if (hero.w1A90 != 0) {
                if (hero.w1A80->f8 == 0.0f) {
                    moby_anim_layer_free(hero.w25C0, &hero.w1A80);
                    hero.w1A8C = 0;
                    return;
                }
                approach_float(&hero.w1A80->f8, 0.0f, 0.084000006f);
            }
        } else {
            hero.w1A8C = 0;
        }
        if (hero.w1A8C != 0) {
            if (!(*(s32 *)(hero_pad + 0x1A0) & 0x20) || !allow_fire) {
                if (hero.w1A80 != 0) {
                    if (hero.w1A80->b5 & 2) {
                        hero.w1A90 = 1;
                    }
                    if (hero.w1A90 != 0) {
                        if (hero.w1A80->f8 == 0.0f) {
                            moby_anim_layer_free(hero.w25C0, &hero.w1A80);
                            hero.w1A8C = 0;
                            return;
                        }
                        approach_float(&hero.w1A80->f8, 0.0f, 0.084000006f);
                    }
                } else {
                    hero.w1A8C = 0;
                }
            } else {
                hero.w1A90 = 0;
            }
            if (hero.w1A8C != 0) {
                goto active;
            }
        }
    }
    if (allow_fire && pad_pressed_within(0x20, 7, 0, 0) != 0) {
        u8 *target = moby_anim_layer_new(hero.w25C0, 2, giant_clank_arm_layer_buffer, 0xFC0);
        hero.w1A90 = 0;
        hero.w1A80 = (GiantClankArmLayer *)target;
        if (target != 0) {
            hero.w1A8C = 1;
            moby_anim_layer_set(hero.w25C0, target, 0xD, 0, 7, 1);
        }
    }
    if (hero.w1A8C == 0) {
        return;
    }
active:
    if (hero.w1A80 == 0 || hero.w1A90 != 0) {
        return;
    }
    approach_float(&hero.w1A80->f8, 1.0f, 0.156f);
    hero.w1A80->f28 = 2.0f;
    moby_anim_layer_update(hero.w25C0, hero.w1A80);
    timer_tick(&hero.w1A94);
    if (hero.w1A80->b21 != 4 || hero.w1A94 != 0) {
        return;
    }
    hero.w1A94 = 4;
    for (i = 0; i < 2; i++) {
        u8 *target = 0;
        moby_point_position(hero.w25C0, i + 3, &muzzle_pos);
        moby_add_local_offset(hero.w25C0, &muzzle_pos, giant_clank_size_scale * 1.4f, 0.0f, 0.0f);
        if (holostar_boss_moby != 0) {
            angle = fast_atan2(*(f32 *)(holostar_boss_moby + 0x10) - hero.v80.v[0], *(f32 *)(holostar_boss_moby + 0x14) - hero.v80.v[1]);
            if (angle_between(hero.v90.v[2], angle) < 0.9599311f && vec_distance_xy(&hero.v80, holostar_boss_moby + 0x10) < 50.0f) {
                target = holostar_boss_moby;
            }
        }
        if (target == 0) {
            aim_dir = hero.v0;
            target = auto_l23_aim_find_target(hero.w25C0, &muzzle_pos, &aim_dir, 0.34906584f, 10000.0f, &aim_out[0], &aim_out[1], &aim_out[2]);
        }
        hero_play_sound(5, 0);
        giant_clank_shot_spawn(hero.w25C0, &muzzle_pos, (s32)target);
    }
}
/* localdecomp:end func_L23_004C2EF0 */

/* localdecomp:start func_L23_004C3330 */
extern GiantClankHeroState hero;
extern S_4C3330 hero_joint_springs;
extern f32 D_L23_002F671C[];
__asm__(".extern D_L23_002F671C, 16");
extern f32 D_L23_002F692C[];
__asm__(".extern D_L23_002F692C, 16");
extern s32 level_custom_gravity;
extern u8 cheat_big_clank;
__asm__(".extern D_001D5470, 16");
extern f32 giant_clank_size_scale;
__asm__(".extern D_L23_001DBCCC, 4");
extern f32 D_L23_001DBCFC;
__asm__(".extern D_L23_001DBCFC, 4");
extern void hero_anim_update(void);
extern void hero_update(void);
extern void hero_floor_material(void);
extern s32 hero_detect_ledge(s8 *, s8 *, s8 *);
extern void hero_body_twist_clank(void);
extern s32 timer_tick(void *);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 hero_frame_yaw(void *, int);
extern f32 angle_sub(f32, f32);
extern void hero_joint2_attachment_update(void);
extern void hero_draw_callback_queue_if_set(void);
extern void hero_transitions_clank(void);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update(void);
extern void hero_scale_update(void);
extern void func_L01_004E0920(void);
extern void func_L01_004E0CD8(void);
extern void hero_joint5_attachment_update(void);
extern s32 moby_play_sound(s32, s32, void *);
extern void map_reveal_around(void *);
void giant_clank_weapons_update(void);
extern void moby_point_position(void *, s32, void *);
extern void hero_queue_glow_draw(void);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

/* Runs one frame of the hero in this level: the shared animation, movement and camera steps plus
   the extra work for the body being controlled (1 is Clank, 2 probably Giant Clank). */
void hero_frame_update(void)
{
    V4_4C2CE8 pos;
    f32 frame_yaw;

    hero_anim_update();
    hero_update();
    hero_floor_material();
    if (hero.b25E4 == 1) {
        hero_detect_ledge((s8 *)&hero.v80, (s8 *)&hero.v90, (s8 *)&hero.v500);
        hero_body_twist_clank();
    }
    if (hero.b25E4 == 2) {
        timer_tick(&hero.w1A98);
        if (hero.w35C != 0) {
            moby_add_local_offset(hero.w25C0, &pos, 0.0f, 0.0f, giant_clank_size_scale * 2.5f);
            vec_add_ab(&pos, &pos, &hero.v80);
            ball_damage_pushed((u8 *)hero.w25C0, (u8 *)&pos, 0x80000, 0, 1, 0, giant_clank_size_scale * 4.0f, 100.0f, 1.0f);
        }
        if (hero.h1434 != 0 || (hero.w16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            if (0.15f < hero.f2838 && hero.b1436 == 0) {
                hero_joint_springs.f1498 = 0.38880002f;
                hero_joint_springs.f1494 = 0.053280003f;
                hero_joint_springs.f1334 = 0.036000002f;
                hero_joint_springs.f1338 = 0.38880002f;
                if (level_custom_gravity != 0) {
                    frame_yaw = hero_frame_yaw(&hero.v1420, 0);
                } else {
                    frame_yaw = angle_sub(hero.f1438, hero.v90.v[2]);
                }
                hero_joint_springs.f1458 = frame_yaw;
                hero_joint_springs.f12F8 = -frame_yaw;
            }
        }
    }
    if (hero.b25E4 == 1) {
        hero_joint2_attachment_update();
        hero_draw_callback_queue_if_set();
    }
    hero.w238 = 3;
    hero_transitions_clank();
    hero_enemy_roster_swap();
    if (hero.b25E4 == 0) {
        return;
    }
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero.b25E4 == 0) {
        return;
    }
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update();
    hero_scale_update();
    if (hero.b25E4 == 1) {
        D_L23_002F671C[0] = D_L23_001DBCFC;
        func_L01_004E0920();
        func_L01_004E0CD8();
        hero_joint5_attachment_update();
        if (hero.p286C != 0) {
            moby_play_sound((s32)(hero.p286C + 0x10), 0, hero.w25C0);
            hero.h28A8 = 0x2F;
            hero.h28AA = (s32)hero.p286C;
        }
        hero.p286C = 0;
    }
    map_reveal_around(&hero.v80);
    if (hero.b25E4 == 2) {
        if (cheat_big_clank != 0) {
            D_L23_002F692C[0] = D_L23_001DBCFC * 1.4f;
        }
        if (hero.h1E2 < 10000) {
            hero.h1E2++;
        }
        func_L01_004E0920();
        giant_clank_rider_update();
        giant_clank_weapons_update();
        if ((*(u8 *)&hero.w25C0->h34 ^ 1) & 1) {
            moby_point_position(hero.w25C0, 6, &pos);
            hero.v22C0 = pos;
            hero_queue_glow_draw();
        }
    }
    if (hero.b25E4 == 3) {
        if (hero.w25F8 != 0 && hero.w25F8 != 0x1E) {
            if (hero.h288C == 0) {
                hero.h2888 = 1;
                hero.h288C = 0x12;
                hero.h288A = 1;
            }
        } else {
            hero.w25F8 = 0;
        }
    }
    hero_shadow_update();
    moby_env_transition_apply(hero.w25C0);
}
/* localdecomp:end func_L23_004C3330 */
