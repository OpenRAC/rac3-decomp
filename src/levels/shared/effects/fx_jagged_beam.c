#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/effects/fx_jagged_beam.h"

/* localdecomp:start func_L04_003D10D0 */
/* Copies a chain node's level settings from the source moby's pvars into its own; a positive
   second distance overrides the first. */
void turret_chain_node_apply_settings(u8 *moby, u8 *source) {
    u8 *settings = *(u8 **)(source + 104);
    u8 *pvars = *(u8 **)(moby + 104);
    *(s32 *)(pvars + 128) = *(s32 *)(settings + 0);
    if (*(f32 *)(settings + 4) > 0.0f) {
        *(f32 *)(pvars + 132) = *(f32 *)(settings + 4);
    }
    *(s32 *)(pvars + 136) = *(s32 *)(settings + 8);
    if (*(f32 *)(settings + 12) > 0.0f) {
        *(f32 *)(pvars + 132) = *(f32 *)(settings + 12);
    }
    *(s32 *)(pvars + 144) = *(s32 *)(settings + 88);
    *(s32 *)(pvars + 152) = *(s32 *)(settings + 32);
}
/* localdecomp:end func_L04_003D10D0 */

/* localdecomp:start func_L04_003D1128 */
typedef void (*Fn_003CF2A0)(u8 *);

extern u8 sound_slots_base[];
extern void moby_remove(s32);
extern void sound_stop(s32);
extern Fn_003CF2A0 *class_vtable_get_kind0(s32, s32);

/* Removes a chain node's control object and turret, stops its sound if the slot still belongs to
   it, then calls class 0x19E1's handler. */
void turret_chain_node_destroy(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    s32 sound_slot;
    u8 *slot;

    if (*(s32 *)(pvars + 156) != 0) {
        moby_remove(*(s32 *)(pvars + 156));
        *(s32 *)(pvars + 156) = 0;
    }
    if (*(s32 *)(pvars + 160) != 0) {
        moby_remove(*(s32 *)(pvars + 160));
        *(s32 *)(pvars + 160) = 0;
    }
    sound_slot = *(s32 *)(pvars + 164);
    if (sound_slot != -1) {
        slot = sound_slots_base + (sound_slot << 7);
        if (*(u8 **)(slot + 220) == moby && slot[208] != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(pvars + 164) = -1;
    (*class_vtable_get_kind0(6625, 108))(moby);
}
/* localdecomp:end func_L04_003D1128 */

/* localdecomp:start func_L04_003D11E0 */
/* Returns 3 when the moby is in state 2, and 0 otherwise. */
int func_L04_003D11E0(u8 *moby) {
    int result = 3;
    if (moby[32] != 2) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L04_003D11E0 */

/* localdecomp:start func_L04_003D11F8 */
#include "vu0.h"

extern f32 rand_angle(void);
extern void vec_scale(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern void fx_loop_strip(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draws a jagged glowing beam between two points: ten points with the inner ones randomly
   offset, plus two glows at each end. */
void fx_jagged_beam(vu0_v4 *from, vu0_v4 *to) {
    vu0_v4 point;
    vu0_v4 segment;
    f32 points[10][4] __attribute__((aligned(16)));
    s32 i;

    vec_sub_ab(&segment, to, from);
    vec_scale(&segment, &segment, 0.111111112f);
    point = *from;
    for (i = 0; i < 10; i++) {
        *(vu0_v4 *)points[i] = point;
        if (i != 0 && i != 9) {
            vec_jitter(points[i], 0.3f);
        }
        points[i][3] = 0.075f;
        vec_add_ab(&point, &point, &segment);
    }
    fx_loop_strip(points, 0.075f, 4.0f, 0.0f, 0x17, 0x17, 0xB, -1, 0x80802020, 0);
    fx_billboard(from, 0x31, -1, 1, 0.5f, 0.3f, rand_angle());
    fx_billboard(from, 0x31, 0x80802020, 1, 1.2f, 0.3f, rand_angle());
    fx_billboard(to, 0x31, -1, 1, 0.5f, 0.3f, rand_angle());
    fx_billboard(to, 0x31, 0x80802020, 1, 1.2f, 0.3f, rand_angle());
}
/* localdecomp:end func_L04_003D11F8 */

/* localdecomp:start func_L04_003D1420 */
#include "vu0.h"

typedef struct TurretChainBeamMoby TurretChainBeamMoby;
typedef struct {
    u8 pad0[0x90];
    s32 i90;
    TurretChainBeamMoby *p94;
} TurretChainBeamVars;
struct TurretChainBeamMoby {
    u8 pad0[0x10];
    vu0_q q10;
    u8 pad20[0x68 - 0x20];
    TurretChainBeamVars *p68;
    u8 pad6C[0x90 - 0x6C];
    s32 i90;
    u8 pad94[0xD0 - 0x94];
    vu0_q qD0;
    vu0_q qE0;
};
extern f32 D_L04_001DEB30_003D1420; __asm__(".extern D_L04_001DEB30_003D1420, 4");
extern f32 D_L04_001DEB34_003D1420; __asm__(".extern D_L04_001DEB34_003D1420, 4");
extern void vec_scale(void *, void *, f32);
extern void fx_jagged_beam_003D1420(vu0_q *, vu0_q *);

/* Draw callback that draws the beam from a chain node to the next one; a finished end is offset
   along its own axes, others start at their position. */
void turret_chain_node_beam_draw(TurretChainBeamMoby *node) {
    vu0_q ends[2];
    vu0_q side_offset;
    vu0_q origin;
    vu0_q qa, qb;
    TurretChainBeamVars *pvars;
    TurretChainBeamMoby *next;

    pvars = node->p68;
    next = pvars->p94;
    if (pvars->i90 < 0) {
        ends[0] = node->q10;
    } else {
        vec_scale(&ends[0], &node->qE0, D_L04_001DEB30_003D1420);
        vec_scale(&side_offset, &node->qD0, D_L04_001DEB34_003D1420);
        __asm__("lqc2 %0, %4\n"
                "\tlqc2 %1, %5\n"
                "\tvadd.xyz %1, %1, %0\n"
                "\tlqc2 %0, %6\n"
                "\tsqc2 %0, %3\n"
                "\tsqc2 %1, %2"
                : "=&j"(qa), "=&j"(qb), "=m"(ends[0]), "=m"(origin)
                : "m"(ends[0]), "m"(side_offset), "m"(node->q10));
        vec_add_ab(&ends[0], &ends[0], &origin);
    }
    if (next->i90 < 0) {
        ends[1] = pvars->p94->q10;
    } else {
        vec_scale(&ends[1], &pvars->p94->qE0, D_L04_001DEB30_003D1420);
        vec_scale(&side_offset, &pvars->p94->qD0, -D_L04_001DEB34_003D1420);
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(ends[1]));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(side_offset));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(ends[1]) : "j"(qa));
        vec_add_ab(&ends[1], &ends[1], &pvars->p94->q10);
    }
    fx_jagged_beam_003D1420(&ends[0], &ends[1]);
}
/* localdecomp:end func_L04_003D1420 */

/* localdecomp:start func_L04_003D1530 */
__asm__(".extern D_L04_001DEBC0, 4");
extern s32 D_L04_001DEBC0;
/* For query kind 1, sets the size to 28 and returns the table at D_L04_001DEBC0; returns 0 for
   other kinds. */
s32 *func_L04_003D1530(s32 a0, s32 kind, s32 *out_size) {
    if (kind == 1) {
        *out_size = 28;
        return &D_L04_001DEBC0;
    }
    return 0;
}
/* localdecomp:end func_L04_003D1530 */

/* localdecomp:start func_L04_003D1550 */
#include "vu0.h"

typedef struct {
    u8 p0[0x80];
    vu0_v4 v80;
    vu0_v4 v90;
    u8 pA0[0x30];
    vu0_v4 vD0;
    u8 pE0[0x10];
    u8 aF0[0x26C];
    u8 *p35C;
    u8 p360[0x1680];
    u8 *p19E0;
    u8 p19E4[0x87C];
    f32 f2260;
    f32 f2264;
    u8 p2268[0x358];
    u8 *p25C0;
    s32 i25C4;
    s32 i25C8;
    s32 i25CC;
    u8 p25D0[0x15];
    u8 b25E5;
} TurretHeroView;
typedef struct {
    u8 p0[0x44];
    u8 *p44;
} T_003D1550;
typedef struct {
    u8 p0[0x14];
    s32 i14;
    u8 p18[0xC];
    s32 i24;
    u8 p28[0xC];
    s32 i34;
    u8 p38[0x2C];
    s32 i64;
    u8 p68[0x3C];
    u8 bA4;
} TurretControlOptions;
typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 i28;
    s32 i2C;
    f32 f30;
    u8 p34[4];
    s32 i38;
} TurretCameraShakeView;
extern TurretHeroView hero; __asm__(".extern D_001A4BE0, 16");
extern T_003D1550 sound_slots_base_003D1550; __asm__(".extern D_001A30B0_003D1550, 16");
extern TurretControlOptions display_is_50hz; __asm__(".extern D_00143950, 16");
extern u8 *hero_pad;
extern s32 message_slots[];
typedef struct {
    u8 p0[0x68];
    u8 *p68;
    u8 p6C[0x94];
} TurretMobyRecord;
extern TurretMobyRecord *moby_array;
extern TurretCameraShakeView camera_transform_marcadia; __asm__(".extern D_L04_001E2840, 16");
extern u8 light_slots[];
extern f32 turret_camera_distance; __asm__(".extern D_L04_001DEB60, 4");
extern f32 turret_camera_height; __asm__(".extern D_L04_001DEB64, 4");
extern f32 turret_camera_pitch_pull; __asm__(".extern D_L04_001DEB68, 4");
extern f32 turret_light_offset[2]; __asm__(".extern D_L04_001DEB70, 4");
extern f32 turret_retract_depth; __asm__(".extern D_L04_001DEB80, 4");
extern f32 turret_hero_seat_offset; __asm__(".extern D_L04_001DEB84, 4");
extern f32 turret_seat_height; __asm__(".extern D_L04_001DEB88, 4");
extern f32 D_L04_001DEB8C; __asm__(".extern D_L04_001DEB8C, 4");
extern f32 D_L04_001DEB90; __asm__(".extern D_L04_001DEB90, 4");
extern f32 turret_yaw_accel_degrees; __asm__(".extern D_L04_001DEB94, 4");
extern f32 turret_pitch_accel_degrees; __asm__(".extern D_L04_001DEB98, 4");
extern f32 turret_yaw_damping; __asm__(".extern D_L04_001DEB9C, 4");
extern f32 turret_pitch_damping; __asm__(".extern D_L04_001DEBA0, 4");
extern f32 turret_gunner_yaw_max_speed; __asm__(".extern D_L04_001DEBAC, 4");
extern f32 turret_gunner_pitch_max_speed; __asm__(".extern D_L04_001DEBB0, 4");
extern s32 turret_use_both_sticks; __asm__(".extern D_L04_001DEBB8, 4");

extern void turret_init(u8 *, u8 *);
extern s32 turret_damage_update(u8 *, u8 *);
extern void turret_hud_create(void);
extern void turret_hud_release(void);
extern void turret_hud_health_update(u8 *, u8 *);
extern void turret_place_gunner(u8 *, u8 *, void *);
extern void energy_l04_bolt_spawn(u8 *, f32, void *, void *, s32, u32, s32, s32);
extern void func_L04_003FDF80(s32);
extern void particle_spawn_velocity_sprite(void *, void *, u32, s32, f32);
extern s32 hero_change_state_marcadia(s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_end_current(s32, s32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void divide_vector_xyz(void *, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void light_remove(s32);
extern void moby_set_state(void *, s32, s32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern u8 *moby_target_info(void *);
extern s32 level_chunk_is_current_at(void *);
extern s32 anim_frame_reached(void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 timer_tick(void *);
extern void zero_qwords(void *, s32);
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_update_bounds(void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);

/* Update for a mountable gun turret. Handles the hero getting on and off, then runs by state: 1
   waits empty (with a blinking light), 2 is aimed and fired by the hero from its two barrels in
   turn, 3 is worked by a gunner moby that aims at its own target or sweeps at random. */
void mounted_turret_update(u8 *moby) {
    vu0_v4 seat_pos;
    vu0_v4 seat_offset;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    u8 *pvars;
    u8 *gunner;
    u8 *target_info;
    u8 *light;
    s32 i;
    s32 count;
    s32 target_index;
    u32 buttons_held;
    u32 buttons_pressed;
    u8 control_mode;
    s32 turn_sound;
    f32 yaw_damping, pitch_damping;
    u8 invert_mode;
    f32 x;
    f32 y;
    f32 r1, r2, r3, r4, r5, r6, r7;
    f32 y1, y2, y3;
    f32 dx, dy, dz;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        turret_init(moby, pvars);
    }
    if (level_chunk_is_current_at(moby + 0x10) == 0) {
        return;
    }
    if (turret_damage_update(moby, pvars) == 0) {
        return;
    }

    if (moby[0x43] == 1 || moby[0x43] == 2 || moby[0x43] == 5 || moby[0x43] == 4) {
        *(f32 *)(pvars + 0x88) = angle_add(*(f32 *)(pvars + 0x88), 0.136135697f);
        *(f32 *)(pvars + 0x8C) = *(f32 *)(pvars + 0x8C) + 0.160000011f;
    } else {
        *(f32 *)(pvars + 0x88) = angle_add(*(f32 *)(pvars + 0x88), 0.0418879054f);
        *(f32 *)(pvars + 0x8C) = *(f32 *)(pvars + 0x8C) - 0.0400000028f;
    }
    if (0.5f < *(f32 *)(pvars + 0x8C)) {
        *(f32 *)(pvars + 0x8C) = 0.5f;
    } else if (*(f32 *)(pvars + 0x8C) < 0.0f) {
        *(f32 *)(pvars + 0x8C) = 0.0f;
    }
    *(s32 *)(moby + 0x78) = colour_lerp(0x8F505050, 0x8F808080,
                                          fast_sin(*(f32 *)(pvars + 0x88)) * 0.5f + *(f32 *)(pvars + 0x8C));
    *(u16 *)(moby + 0x34) &= ~4;
    moby_point_position(moby, 4, &seat_pos);
    seat_pos.z += turret_seat_height;

    if (pvars[0x82] != 2) {
        if (timer_tick(pvars + 0x98) && moby[0xBC] == 1 && hero.i25CC != 0x14 &&
            hero.i25CC != 7 && hero.i25C4 != 0x39 && message_slots[0] == 0) {
            *(vu0_q *)&hero.v90 = *(vu0_q *)(moby + 0xF0);
            seat_offset.x = fast_cos(hero.v90.z) * turret_hero_seat_offset;
            seat_offset.y = fast_sin(hero.v90.z) * turret_hero_seat_offset;
            seat_offset.z = 0.0f;
            vec_add_ba(&hero.v80, &seat_pos, &seat_offset);
            zero_qwords(hero.aF0, 0xA0);
            seat_offset.x = fast_cos(hero.v90.z) * D_L04_001DEB8C;
            seat_offset.y = fast_sin(hero.v90.z) * D_L04_001DEB8C;
            seat_offset.z = 0.0f;
            r1 = D_L04_001DEB90 - turret_seat_height;
            vec_add_ab(&hero.vD0, &seat_pos, &seat_offset);
            hero.vD0.z += r1;
            if (((*(s32 *)(hero_pad + 0x1A4) & 0x10) && pvars[0x81] == 0) ||
                (moby[0x20] == 2 && hero.i25C4 != 0x31)) {
                camera_end_current(0, 0);
                turret_hud_release();
                *(s32 *)(hero.p25C0 + 0x98) = *(s32 *)(*(u8 **)(hero.p25C0 + 0x24) + 0x10);
                hero.b25E5 = 0;
                hero_change_state_marcadia(0, 1);
                hero.p19E0 = 0;
                moby[0xBC] = 2;
                moby_set_state(moby, 1, -1);
                moby_set_triggered(moby, 0);
                moby_anim_blend(moby, 0, 0, 1);
            } else {
                if (moby[0x20] != 2) {
                    *(s32 *)(pvars + 0xAC) = 2;
                    camera_scripted_set(0, hero.p25C0 + 0x10, hero.p25C0 + 0xF0, 0, 0, 0);
                    if (moby[0x43] != 3) {
                        moby_anim_blend(moby, 3, 0, 4);
                    }
                }
                moby_set_state(moby, 2, -1);
                moby_set_triggered(moby, 1);
                *(f32 *)(moby + 0x48) = 2.0f;
                if (pvars[0x81] != 0) {
                    pvars[0x82] = 1;
                }
            }
        } else if (moby[0xBC] == 2) {
            if (1.20000005f < vec_distance(&seat_pos, hero.p25C0 + 0x10) ||
                hero.p35C != moby || pvars[0x82] == 1) {
                moby[0xBC] = 0;
                *(s32 *)(pvars + 0x98) = 50;
            }
        } else if (hero.i25CC != 0x14 && hero.i25CC != 7 &&
                   hero.i25C4 != 0x39) {
            if ((pvars[0x82] == 1 && vec_distance(&seat_pos, hero.p25C0 + 0x10) < 4.0f) ||
                (hero.p35C == moby &&
                 vec_distance(&seat_pos, hero.p25C0 + 0x10) < 1.20000005f)) {
                if (*(s32 *)(pvars + 0x98) == 0 && message_slots[0] == 0) {
                    if (pvars[0x82] == 1) {
                        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8) - turret_retract_depth;
                    }
                    moby[0xBC] = 1;
                    hero_change_state_marcadia(0x31, 1);
                    hero.p19E0 = moby;
                    *(s32 *)(hero.p25C0 + 0x98) = 0;
                    hero.b25E5 = 1;
                    turret_hud_create();
                }
            }
        }
    }

    switch (moby[0x20]) {
    case 1:
        if (pvars[0x82] != 2 && vec_distance_xy(moby + 0x10, &hero.v80) < 4.0f) {
            if (pvars[0x82] == 1) {
                *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8) - turret_retract_depth;
                *(f32 *)(pvars + 0xC0) = 0.0f;
            } else {
                y1 = *(f32 *)(moby + 0x18);
                *(f32 *)(moby + 0x18) = y1 + ((*(f32 *)(pvars + 0xB8) - turret_retract_depth) - y1) * 0.109999999f;
                if (hero.p35C != moby) {
                    r2 = fast_atan2(hero.v80.x - *(f32 *)(moby + 0x10),
                                      hero.v80.y - *(f32 *)(moby + 0x14));
                    r2 = angle_sub(r2, *(f32 *)(moby + 0xF8));
                    r2 = angle_add(r2, 3.14159274f);
                    *(f32 *)(pvars + 0xC0) = angle_add(*(f32 *)(pvars + 0xC0), r2 * 0.00999999978f) * 0.899999976f;
                    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xC0));
                } else {
                    *(f32 *)(pvars + 0xC0) = 0.0f;
                }
            }
            vec_rotate_by_matrix(&d, turret_light_offset, moby + 0xC0);
            vec_add_ab(&d, &d, &seat_pos);
            if (*(s32 *)(pvars + 0xC8) == -1) {
                *(s32 *)(pvars + 0xCC) = 0;
                *(s32 *)(pvars + 0xC8) = light_add_floats(&d, 0.400000006f, 0.0f, 4.0f, 4.0f, 4.0f);
                moby_play_sound(2, 0, moby);
                return;
            }
            dx = d.x;
            dy = d.y;
            dz = d.z;
            light = light_slots + (*(s32 *)(pvars + 0xC8) << 5);
            *(f32 *)(light + 0x10) = dx;
            *(f32 *)(light + 0x14) = dy;
            *(f32 *)(light + 0x18) = dz;
            count = *(s32 *)(pvars + 0xCC) + 1;
            *(s32 *)(pvars + 0xCC) = count;
            if (count >= 0x29 || !(count & 4) || (count >= 0x19 && (count & 0xA) == 0xA)) {
                *(f32 *)(light + 0x0) = 4.0f;
                *(f32 *)(light + 0x1C) = 0.400000006f;
            } else {
                *(s32 *)(light + 0x1C) = 0;
            }
            return;
        }
        y2 = *(f32 *)(moby + 0x18);
        if (y2 < *(f32 *)(pvars + 0xB8)) {
            *(f32 *)(moby + 0x18) = y2 + 0.0200000014f;
        } else {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8);
        }
        if (hero.p35C == moby) {
            return;
        }
        if (*(s32 *)(pvars + 0xC8) != -1) {
            moby_play_sound(0, 0, moby);
            light_remove(*(s32 *)(pvars + 0xC8));
            *(s32 *)(pvars + 0xC8) = -1;
        }
        return;

    case 2:
        turret_hud_health_update(moby, pvars);
        sound_slots_base_003D1550.p44 = moby;
        y3 = *(f32 *)(moby + 0x18);
        if (y3 < *(f32 *)(pvars + 0xB8)) {
            *(f32 *)(moby + 0x18) = y3 + 0.0200000014f;
        } else {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8);
        }
        invert_mode = display_is_50hz.bA4;
        if (turret_use_both_sticks != 0) {
            x = *(f32 *)(hero_pad + 0x108) + *(f32 *)(hero_pad + 0x100);
            c.x = x;
            if (1.0f < x) {
                c.x = 1.0f;
            } else if (x < -1.0f) {
                c.x = -1.0f;
            }
            {
                f32 hi = 1.0f;
                f32 lo = -1.0f;

                y = -(*(f32 *)(hero_pad + 0x10C) + *(f32 *)(hero_pad + 0x104));
                c.y = y;
                if (hi < y) {
                    c.y = hi;
                } else if (y < lo) {
                    c.y = lo;
                }
            }
        } else {
            c.x = hero.f2260;
            c.y = hero.f2264;
        }
        switch (invert_mode) {
        case 0:
            y = c.y;
            if (display_is_50hz.i14 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 1:
            y = c.y;
            if (display_is_50hz.i24 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 2:
            y = c.y;
            if (display_is_50hz.i34 == 0) {
                y = -y;
            }
            c.y = y;
            x = c.x;
            if (display_is_50hz.i64 != 0) {
                x = -x;
            }
            c.x = x;
            break;
        }
        r3 = vec_length_xy(&c);
        if (1.0f < r3) {
            divide_vector_xyz(&c, &c, r3);
        }
        *(f32 *)(pvars + 0xC0) = *(f32 *)(pvars + 0xC0) + turret_yaw_accel_degrees * 0.0174532924f * 0.000400000019f * -c.x;
        if (c.x == 0.0f) {
            *(f32 *)(pvars + 0xC0) = 0.0f;
        }
        if (*(f32 *)(pvars + 0xC0) != 0.0f) {
            u8 *e1;
            u8 *b1;
            count = *(s32 *)(pvars + 0xBC);
            if (count == -1 || (b1 = (u8 *)&sound_slots_base_003D1550, *(u8 **)((e1 = b1 + (count << 7)) + 0xDC) != moby) ||
                e1[0xD0] == 0) {
                *(s32 *)(pvars + 0xBC) = moby_play_sound(3, 4, moby);
            }
        } else {
            turn_sound = *(s32 *)(pvars + 0xBC);
            if (turn_sound != -1) {
                u8 *e2 = (u8 *)&sound_slots_base_003D1550 + (turn_sound << 7);
                if (*(u8 **)(e2 + 0xDC) == moby && e2[0xD0] != 0) {
                    sound_stop(turn_sound);
                }
            }
            *(s32 *)(pvars + 0xBC) = -1;
        }
        *(f32 *)(pvars + 0xC4) = *(f32 *)(pvars + 0xC4) + turret_pitch_accel_degrees * 0.0174532924f * 0.000400000019f * -c.y;
        if (c.y == 0.0f) {
            *(f32 *)(pvars + 0xC4) = 0.0f;
        }
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xC0));
        r4 = angle_add(*(f32 *)(pvars + 0xA0), *(f32 *)(pvars + 0xC4));
        *(f32 *)(pvars + 0xA0) = r4;
        if (r4 < -0.52359879f) {
            *(f32 *)(pvars + 0xA0) = -0.52359879f;
            *(f32 *)(pvars + 0xC4) = 0.0f;
        } else if (0.52359879f < r4) {
            *(f32 *)(pvars + 0xA0) = 0.52359879f;
            *(f32 *)(pvars + 0xC4) = 0.0f;
        }
        yaw_damping = (turret_yaw_damping - 1.0f) * 1.20000005f + 1.0f;
        pitch_damping = (turret_pitch_damping - 1.0f) * 1.20000005f + 1.0f;
        *(f32 *)(pvars + 0xC0) = *(f32 *)(pvars + 0xC0) * yaw_damping;
        *(f32 *)(pvars + 0xC4) = *(f32 *)(pvars + 0xC4) * pitch_damping;
        *(f32 *)(pvars + 0x1B8) = *(f32 *)(pvars + 0x138) = -*(f32 *)(pvars + 0xA0);
        joint_layer_drive(moby, pvars + 0xF0, 2, 0.0432000011f, 0.432000041f);
        joint_layer_drive(moby, pvars + 0x170, 3, 0.0432000011f, 0.432000041f);

        control_mode = display_is_50hz.bA4;
        buttons_held = *(s32 *)(hero_pad + 0x1A0);
        if ((buttons_held & 0x20) || ((buttons_held & 8) && control_mode != 0) ||
            ((moby[0x43] == 1 || moby[0x43] == 2) && !(moby[0x60] & 2))) {
            buttons_pressed = *(s32 *)(hero_pad + 0x1A4);
            if ((buttons_pressed & 0x20) || ((buttons_pressed & 8) && control_mode != 0)) {
                if (*(s32 *)(pvars + 0xB0) == 0) {
                    moby_anim_blend(moby, 2, 0, 1);
                } else {
                    moby_anim_blend(moby, 1, 0, 1);
                }
            } else if (moby[0x42] == 1) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    moby_point_position(moby, 0, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars[0x44], &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    camera_transform_marcadia.i28 = 8;
                    camera_transform_marcadia.f20 = 0.0299999993f;
                    camera_transform_marcadia.f30 = 0.0299999993f;
                    camera_transform_marcadia.i38 = 6;
                    camera_transform_marcadia.i2C = 0;
                    *(s32 *)(pvars + 0xB0) = 0;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range(-1.0f, 1.0f);
                        g.y = rand_range(-1.0f, 1.0f);
                        g.z = rand_range(-1.0f, 1.0f);
                        f = g;
                        vec_set_length(&f, &f, vec_length(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length(&f, &f, rand_range(0.0600000024f, 0.120000005f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, rand_int(4, 8), 50000.0f);
                    }
                    vec_set_length(&d, &d, 0.0100000007f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, rand_int(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    moby_anim_blend(moby, 2, 0, 1);
                }
            } else if (moby[0x42] == 2) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    moby_point_position(moby, 1, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars[0x44], &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    camera_transform_marcadia.i28 = 8;
                    camera_transform_marcadia.f20 = 0.0299999993f;
                    camera_transform_marcadia.f30 = 0.0299999993f;
                    camera_transform_marcadia.i38 = 6;
                    camera_transform_marcadia.i2C = 0;
                    *(s32 *)(pvars + 0xB0) = 1;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range(-1.0f, 1.0f);
                        g.y = rand_range(-1.0f, 1.0f);
                        g.z = rand_range(-1.0f, 1.0f);
                        f = g;
                        vec_set_length(&f, &f, vec_length(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length(&f, &f, rand_range(0.0600000024f, 0.120000005f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, rand_int(4, 8), 50000.0f);
                    }
                    vec_set_length(&d, &d, 0.0100000007f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, rand_int(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    moby_anim_blend(moby, 1, 0, 1);
                }
            }
        } else if (moby[0x43] != 3 && (moby[0x60] & 2)) {
            moby_anim_blend(moby, 3, 0, 1);
        }

        if (timer_tick(pvars + 0xAC)) {
            moby_update_bounds(moby);
            *(u16 *)(moby + 0x34) |= 4;
            func_L04_003FDF80(0);
            r5 = turret_camera_distance;
            if (*(f32 *)(pvars + 0xA0) < 0.0f) {
                r5 = r5 + *(f32 *)(pvars + 0xA0) * turret_camera_pitch_pull;
            }
            moby_point_position(moby, 5, &c);
            dir_from_angles(&d, r5, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
            d.z += turret_camera_height;
            vec_add_ab(&e, &c, &d);
            camera_scripted_set_position(0, &e);
            f.x = 0.0f;
            f.y = -*(f32 *)(pvars + 0xA0);
            f.z = *(f32 *)(moby + 0xF8);
            camera_scripted_set_angles(0, &f);
        }
        reticle_marker_add(0, moby, 0xFF0F0FFF, 0, 0xD, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        return;

    case 3:
        if (moby_state_entered(moby)) {
            *(s32 *)(pvars + 0xE0) = 0;
            *(s32 *)(pvars + 0x94) = 0;
        }
        if (*(u8 **)(pvars + 0xD4) != 0) {
            if ((*(u8 **)(pvars + 0xD4))[0x20] == 0xFE) {
                moby_set_state(moby, 5, -1);
                *(u8 **)(pvars + 0xD4) = 0;
                return;
            }
            if ((*(u8 **)(pvars + 0xD4))[0x20] == 0xFD) {
                moby_set_state(moby, 5, -1);
                *(u8 **)(pvars + 0xD4) = 0;
                return;
            }
            turret_place_gunner(moby, pvars, &seat_pos);
            target_index = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0xD4) + 0x68) + 0x50);
            if (target_index == -1) {
                return;
            }
            target_info = moby_target_info(&moby_array[target_index]);
            if (target_info == 0) {
                return;
            }
            if (*(s16 *)(target_info + 0x1C) == 0) {
                if (timer_tick(pvars + 0xE0)) {
                    *(f32 *)(pvars + 0xDC) = rand_range(-0.52359879f, 0.52359879f);
                    *(f32 *)(pvars + 0xD8) = rand_angle();
                    *(s32 *)(pvars + 0xE0) = rand_int(0x4B, 0x96);
                }
                angle_approach(moby + 0xF8, pvars + 0xC0, 0, *(f32 *)(pvars + 0xD8),
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_yaw_max_speed * 0.5f * 0.0174532924f * 0.0200000014f);
                angle_approach(pvars + 0xA0, pvars + 0xC4, 0, *(f32 *)(pvars + 0xDC),
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_pitch_max_speed * 0.5f * 0.0174532924f * 0.0200000014f);
                if ((u32)(moby[0x43] - 4) < 2 && (moby[0x60] & 2)) {
                    moby_anim_blend(moby, 0, 0, 5);
                }
            } else {
                if (timer_tick(pvars + 0xE0)) {
                    moby_point_position(moby, 0, &d);
                    moby_point_position(moby, 1, &e);
                    vec3_lerp(&f, &d, &e, 0.5f);
                    vec_sub_ba(&g, target_info, &f);
                    r6 = fast_atan2(g.x, g.y);
                    *(f32 *)(pvars + 0xD8) = angle_add(r6, rand_range(-0.0872664601f, 0.0872664601f));
                    r7 = fast_atan2(vec_length_xy(&g), g.z);
                    *(f32 *)(pvars + 0xDC) = angle_add(r7, rand_range(-0.0872664601f, 0.0872664601f));
                    *(s32 *)(pvars + 0xE0) = rand_int(0x19, 0x32);
                }
                angle_approach(moby + 0xF8, pvars + 0xC0, 0, *(f32 *)(pvars + 0xD8),
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_yaw_max_speed * 0.699999988f * 0.0174532924f * 0.0200000014f);
                angle_approach(pvars + 0xA0, pvars + 0xC4, 0, *(f32 *)(pvars + 0xDC),
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_pitch_max_speed * 0.699999988f * 0.0174532924f * 0.0200000014f);
                if ((u32)(moby[0x43] - 4) >= 2) {
                    if (*(s32 *)(pvars + 0xB0) == 0) {
                        moby_anim_blend(moby, 4, 0, 1);
                    } else {
                        moby_anim_blend(moby, 5, 0, 1);
                    }
                }
            }
            *(f32 *)(pvars + 0x1B8) = *(f32 *)(pvars + 0x138) = -*(f32 *)(pvars + 0xA0);
            joint_layer_drive(moby, pvars + 0xF0, 2, 0.0432000011f, 0.432000041f);
            joint_layer_drive(moby, pvars + 0x170, 3, 0.0432000011f, 0.432000041f);
            if (moby[0x43] == 5) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    moby_point_position(moby, 0, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars[0x44] * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    *(s32 *)(pvars + 0xB0) = 0;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range(-1.0f, 1.0f);
                        g.y = rand_range(-1.0f, 1.0f);
                        g.z = rand_range(-1.0f, 1.0f);
                        f = g;
                        vec_set_length(&f, &f, vec_length(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length(&f, &f, rand_range(0.0600000024f, 0.120000005f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, rand_int(4, 8), 50000.0f);
                    }
                    vec_set_length(&d, &d, 0.0100000007f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, rand_int(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    moby_anim_blend(moby, 4, 0, 1);
                }
            } else if (moby[0x43] == 4) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    moby_point_position(moby, 1, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars[0x44] * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    *(s32 *)(pvars + 0xB0) = 1;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range(-1.0f, 1.0f);
                        g.y = rand_range(-1.0f, 1.0f);
                        g.z = rand_range(-1.0f, 1.0f);
                        f = g;
                        vec_set_length(&f, &f, vec_length(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length(&f, &f, rand_range(0.0600000024f, 0.120000005f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, rand_int(4, 8), 50000.0f);
                    }
                    vec_set_length(&d, &d, 0.0100000007f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, rand_int(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    moby_anim_blend(moby, 5, 0, 1);
                }
            }
        } else {
            if ((u32)(moby[0x43] - 4) < 2 && (moby[0x60] & 2)) {
                moby_anim_blend(moby, 0, 0, 5);
            }
            gunner = *(u8 **)(moby_array[*(s32 *)(pvars + 0xD0)].p68 + 0x11C);
            if (gunner != 0) {
                *(u8 **)(pvars + 0xD4) = gunner;
                turret_place_gunner(moby, pvars, &seat_pos);
            }
        }
        return;
    }
}
/* localdecomp:end func_L04_003D1550 */
