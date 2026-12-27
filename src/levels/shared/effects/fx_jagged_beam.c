#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/effects/fx_jagged_beam.h"
#include "pvars/shared_effects.h"
#include "structs/enemy.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/globals_ui.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L04_003D10D0 */
/* Copies a chain node's level settings from the source moby's pvars into its own; a positive
   second distance overrides the first. */
void turret_chain_node_apply_settings(struct Moby *moby, struct Moby *source) {
    struct TurretChainNodeRecord *settings = source->pvar;
    struct TurretChainNodeApplySettingsVars *pvars = moby->pvar;
    pvars->unk_80 = settings->unk_00;
    if (settings->unk_04 > 0.0f) {
        pvars->unk_84 = settings->unk_04;
    }
    pvars->unk_88 = settings->unk_08;
    if (settings->unk_0C > 0.0f) {
        pvars->unk_84 = settings->unk_0C;
    }
    pvars->unk_90 = settings->unk_58;
    pvars->unk_98 = settings->unk_20;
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
void turret_chain_node_destroy(struct Moby *moby) {
    struct TurretChainNodeDestroyVars *pvars = moby->pvar;
    s32 sound_slot;
    struct SoundSlot *slot;

    if (pvars->moby != 0) {
        moby_remove(pvars->moby);
        pvars->moby = 0;
    }
    if (pvars->moby2 != 0) {
        moby_remove(pvars->moby2);
        pvars->moby2 = 0;
    }
    sound_slot = pvars->sound_slot;
    if (sound_slot != -1) {
        slot = sound_slots_base + (sound_slot << 7);
        if (slot->owner == moby && slot->state != 0) {
            sound_stop(sound_slot);
        }
    }
    pvars->sound_slot = -1;
    (*class_vtable_get_kind0(6625, 108))(moby);
}
/* localdecomp:end func_L04_003D1128 */

/* localdecomp:start func_L04_003D11E0 */
/* Returns 3 when the moby is in state 2, and 0 otherwise. */
int jagged_beam_state_kind_get(struct Moby *moby) {
    int result = 3;
    if (moby->state != 2) {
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

typedef struct {
    u8 pad0[0x90];
    s32 unk_90;
    struct Moby *next;
} TurretChainBeamVars;
extern f32 D_L04_001DEB30_003D1420; __asm__(".extern D_L04_001DEB30_003D1420, 4");
extern f32 D_L04_001DEB34_003D1420; __asm__(".extern D_L04_001DEB34_003D1420, 4");
extern void fx_jagged_beam_003D1420(vu0_q *, vu0_q *);

/* Draw callback that draws the beam from a chain node to the next one; a finished end is offset
   along its own axes, others start at their position. */
void turret_chain_node_beam_draw(struct Moby *node) {
    vu0_q ends[2];
    vu0_q side_offset;
    vu0_q origin;
    vu0_q qa, qb;
    TurretChainBeamVars *pvars;
    struct Moby *next;

    pvars = *(TurretChainBeamVars **)&node->pvar;
    next = pvars->next;
    if (pvars->unk_90 < 0) {
        ends[0] = *(vu0_q *)&node->position;
    } else {
        vec_scale(&ends[0], &*(vu0_q *)&node->matrix[2], D_L04_001DEB30_003D1420);
        vec_scale(&side_offset, &*(vu0_q *)&node->matrix[1], D_L04_001DEB34_003D1420);
        __asm__("lqc2 %0, %4\n"
                "\tlqc2 %1, %5\n"
                "\tvadd.xyz %1, %1, %0\n"
                "\tlqc2 %0, %6\n"
                "\tsqc2 %0, %3\n"
                "\tsqc2 %1, %2"
                : "=&j"(qa), "=&j"(qb), "=m"(ends[0]), "=m"(origin)
                : "m"(ends[0]), "m"(side_offset), "m"(*(vu0_q *)&node->position));
        vec_add_ab(&ends[0], &ends[0], &origin);
    }
    if (*(s32 *)&next->guber < 0) {
        ends[1] = *(vu0_q *)&pvars->next->position;
    } else {
        vec_scale(&ends[1], &*(vu0_q *)&pvars->next->matrix[2], D_L04_001DEB30_003D1420);
        vec_scale(&side_offset, &*(vu0_q *)&pvars->next->matrix[1], -D_L04_001DEB34_003D1420);
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(ends[1]));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(side_offset));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(ends[1]) : "j"(qa));
        vec_add_ab(&ends[1], &ends[1], &*(vu0_q *)&pvars->next->position);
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

extern struct Hero hero; __asm__(".extern D_001A4BE0, 16");
extern FxJaggedBeamView sound_slots_base_003D1550; __asm__(".extern D_001A30B0_003D1550, 16");
extern struct DisplayIs50hz display_is_50hz; __asm__(".extern D_00143950, 16");
extern struct Pad *hero_pad;
extern s32 message_slots[];
extern struct Moby *moby_array;
extern struct CameraTransform camera_transform_marcadia; __asm__(".extern D_L04_001E2840, 16");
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

extern void turret_init(struct Moby *, struct TurretVars *);
extern s32 turret_damage_update(struct Moby *, struct TurretVars *);
extern void turret_hud_create(void);
extern void turret_hud_release(void);
extern void turret_hud_health_update(struct Moby *, struct TurretVars *);
extern void turret_place_gunner(struct Moby *, struct TurretVars *, void *);
extern void energy_l04_bolt_spawn(struct Moby *, f32, void *, void *, s32, u32, s32, s32);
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
extern struct TargetInfo *moby_target_info(void *);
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
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x50];
    /* 0x050 */ s32 target_index;
    /* 0x054 */ u8 pad_54[0xC8];
    /* 0x11C */ u8 *unk_11C;
} MountedTurretUpdateVars;

typedef struct {
    /* 0x000 */ u8 pad_00[0x11C];
    /* 0x11C */ u8 *gunner;
} MountedTurretUpdateVarsView2;


/* Update for a mountable gun turret. Handles the hero getting on and off, then runs by state: 1
   waits empty (with a blinking light), 2 is aimed and fired by the hero from its two barrels in
   turn, 3 is worked by a gunner moby that aims at its own target or sweeps at random. */
void mounted_turret_update(struct Moby *moby) {
    vu0_v4 seat_pos;
    vu0_v4 seat_offset;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    struct TurretVars *pvars;
    u8 *gunner;
    struct TargetInfo *target_info;
    struct MountedTurretLight *light;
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

    pvars = moby->pvar;
    if (moby->state == 0) {
        turret_init(moby, pvars);
    }
    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    if (turret_damage_update(moby, pvars) == 0) {
        return;
    }

    if (moby->cur_seq == 1 || moby->cur_seq == 2 || moby->cur_seq == 5 || moby->cur_seq == 4) {
        pvars->angle = angle_add(pvars->angle, 0.136135697f);
        pvars->unk_8C = pvars->unk_8C + 0.160000011f;
    } else {
        pvars->angle = angle_add(pvars->angle, 0.0418879054f);
        pvars->unk_8C = pvars->unk_8C - 0.0400000028f;
    }
    if (0.5f < pvars->unk_8C) {
        pvars->unk_8C = 0.5f;
    } else if (pvars->unk_8C < 0.0f) {
        pvars->unk_8C = 0.0f;
    }
    moby->glow_color = colour_lerp(0x8F505050, 0x8F808080,
                                          fast_sin(pvars->angle) * 0.5f + pvars->unk_8C);
    moby->mode_flags &= ~4;
    moby_point_position(moby, 4, &seat_pos);
    seat_pos.z += turret_seat_height;

    if (pvars->unk_82 != 2) {
        if (timer_tick(&pvars->timer_98) && moby->class_byte == 1 && hero.state_type != 0x14 &&
            hero.state_type != 7 && hero.state != 0x39 && message_slots[0] == 0) {
            hero.rot = moby->rotation;
            seat_offset.x = fast_cos(hero.rot.z) * turret_hero_seat_offset;
            seat_offset.y = fast_sin(hero.rot.z) * turret_hero_seat_offset;
            seat_offset.z = 0.0f;
            vec_add_ba(&hero.pos, &seat_pos, &seat_offset);
            zero_qwords(&hero.intended_vel, 0xA0);
            seat_offset.x = fast_cos(hero.rot.z) * D_L04_001DEB8C;
            seat_offset.y = fast_sin(hero.rot.z) * D_L04_001DEB8C;
            seat_offset.z = 0.0f;
            r1 = D_L04_001DEB90 - turret_seat_height;
            vec_add_ab(&hero.body_center, &seat_pos, &seat_offset);
            hero.body_center.z += r1;
            if (((hero_pad->pressed & 0x10) && pvars->unk_81 == 0) ||
                (moby->state == 2 && hero.state != 0x31)) {
                camera_end_current(0, 0);
                turret_hud_release();
                hero.body_moby->collision = hero.body_moby->pclass->collision;
                hero.look_cam_ready = 0;
                hero_change_state_marcadia(0, 1);
                hero.vehicle_moby = 0;
                moby->class_byte = 2;
                moby_set_state(moby, 1, -1);
                moby_set_triggered(moby, 0);
                moby_anim_blend(moby, 0, 0, 1);
            } else {
                if (moby->state != 2) {
                    pvars->timer_AC = 2;
                    camera_scripted_set(0, &hero.body_moby->position, &hero.body_moby->rotation, 0, 0, 0);
                    if (moby->cur_seq != 3) {
                        moby_anim_blend(moby, 3, 0, 4);
                    }
                }
                moby_set_state(moby, 2, -1);
                moby_set_triggered(moby, 1);
                moby->anim_speed = 2.0f;
                if (pvars->unk_81 != 0) {
                    pvars->unk_82 = 1;
                }
            }
        } else if (moby->class_byte == 2) {
            if (1.20000005f < vec_distance(&seat_pos, &hero.body_moby->position) ||
                hero.ground_moby != moby || pvars->unk_82 == 1) {
                moby->class_byte = 0;
                pvars->timer_98 = 50;
            }
        } else if (hero.state_type != 0x14 && hero.state_type != 7 &&
                   hero.state != 0x39) {
            if ((pvars->unk_82 == 1 && vec_distance(&seat_pos, &hero.body_moby->position) < 4.0f) ||
                (hero.ground_moby == moby &&
                 vec_distance(&seat_pos, &hero.body_moby->position) < 1.20000005f)) {
                if (pvars->timer_98 == 0 && message_slots[0] == 0) {
                    if (pvars->unk_82 == 1) {
                        moby->position.z = pvars->position_z - turret_retract_depth;
                    }
                    moby->class_byte = 1;
                    hero_change_state_marcadia(0x31, 1);
                    hero.vehicle_moby = moby;
                    hero.body_moby->collision = 0;
                    hero.look_cam_ready = 1;
                    turret_hud_create();
                }
            }
        }
    }

    switch (moby->state) {
    case 1:
        if (pvars->unk_82 != 2 && vec_distance_xy(&moby->position, &hero.pos) < 4.0f) {
            if (pvars->unk_82 == 1) {
                moby->position.z = pvars->position_z - turret_retract_depth;
                pvars->rate_C0 = 0.0f;
            } else {
                y1 = moby->position.z;
                moby->position.z = y1 + ((pvars->position_z - turret_retract_depth) - y1) * 0.109999999f;
                if (hero.ground_moby != moby) {
                    r2 = fast_atan2(hero.pos.x - moby->position.x,
                                      hero.pos.y - moby->position.y);
                    r2 = angle_sub(r2, moby->rotation.z);
                    r2 = angle_add(r2, 3.14159274f);
                    pvars->rate_C0 = angle_add(pvars->rate_C0, r2 * 0.00999999978f) * 0.899999976f;
                    moby->rotation.z = angle_add(moby->rotation.z, pvars->rate_C0);
                } else {
                    pvars->rate_C0 = 0.0f;
                }
            }
            vec_rotate_by_matrix(&d, turret_light_offset, moby->matrix);
            vec_add_ab(&d, &d, &seat_pos);
            if (pvars->unk_C8 == -1) {
                pvars->count = 0;
                pvars->unk_C8 = light_add_floats(&d, 0.400000006f, 0.0f, 4.0f, 4.0f, 4.0f);
                moby_play_sound(2, 0, moby);
                return;
            }
            dx = d.x;
            dy = d.y;
            dz = d.z;
            light = light_slots + (pvars->unk_C8 << 5);
            light->unk_10 = dx;
            light->unk_14 = dy;
            light->unk_18 = dz;
            count = pvars->count + 1;
            pvars->count = count;
            if (count >= 0x29 || !(count & 4) || (count >= 0x19 && (count & 0xA) == 0xA)) {
                light->unk_00 = 4.0f;
                light->unk_1C = 0.400000006f;
            } else {
                *(s32 *)&light->unk_1C = 0;
            }
            return;
        }
        y2 = moby->position.z;
        if (y2 < pvars->position_z) {
            moby->position.z = y2 + 0.0200000014f;
        } else {
            moby->position.z = pvars->position_z;
        }
        if (hero.ground_moby == moby) {
            return;
        }
        if (pvars->unk_C8 != -1) {
            moby_play_sound(0, 0, moby);
            light_remove(pvars->unk_C8);
            pvars->unk_C8 = -1;
        }
        return;

    case 2:
        turret_hud_health_update(moby, pvars);
        sound_slots_base_003D1550.moby = moby;
        y3 = moby->position.z;
        if (y3 < pvars->position_z) {
            moby->position.z = y3 + 0.0200000014f;
        } else {
            moby->position.z = pvars->position_z;
        }
        invert_mode = display_is_50hz.view_setting;
        if (turret_use_both_sticks != 0) {
            x = hero_pad->lx + hero_pad->rx;
            c.x = x;
            if (1.0f < x) {
                c.x = 1.0f;
            } else if (x < -1.0f) {
                c.x = -1.0f;
            }
            {
                f32 hi = 1.0f;
                f32 lo = -1.0f;

                y = -(hero_pad->ly + hero_pad->ry);
                c.y = y;
                if (hi < y) {
                    c.y = hi;
                } else if (y < lo) {
                    c.y = lo;
                }
            }
        } else {
            c.x = hero.stick_x;
            c.y = hero.stick_y;
        }
        switch (invert_mode) {
        case 0:
            y = c.y;
            if (display_is_50hz.unk_14 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 1:
            y = c.y;
            if (display_is_50hz.unk_24 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 2:
            y = c.y;
            if (display_is_50hz.unk_34 == 0) {
                y = -y;
            }
            c.y = y;
            x = c.x;
            if (display_is_50hz.unk_64 != 0) {
                x = -x;
            }
            c.x = x;
            break;
        }
        r3 = vec_length_xy(&c);
        if (1.0f < r3) {
            divide_vector_xyz(&c, &c, r3);
        }
        pvars->rate_C0 = pvars->rate_C0 + turret_yaw_accel_degrees * 0.0174532924f * 0.000400000019f * -c.x;
        if (c.x == 0.0f) {
            pvars->rate_C0 = 0.0f;
        }
        if (pvars->rate_C0 != 0.0f) {
            u8 *e1;
            u8 *b1;
            count = pvars->turn_sound;
            if (count == -1 || (b1 = &sound_slots_base_003D1550, ((struct SoundSlot *)(e1 = b1 + (count << 7)))->owner != moby) ||
                e1[0xD0] == 0) {
                pvars->turn_sound = moby_play_sound(3, 4, moby);
            }
        } else {
            turn_sound = pvars->turn_sound;
            if (turn_sound != -1) {
                struct SoundSlot *e2 = (u8 *)&sound_slots_base_003D1550 + (turn_sound << 7);
                if (e2->owner == moby && e2->state != 0) {
                    sound_stop(turn_sound);
                }
            }
            pvars->turn_sound = -1;
        }
        pvars->rate_C4 = pvars->rate_C4 + turret_pitch_accel_degrees * 0.0174532924f * 0.000400000019f * -c.y;
        if (c.y == 0.0f) {
            pvars->rate_C4 = 0.0f;
        }
        moby->rotation.z = angle_add(moby->rotation.z, pvars->rate_C0);
        r4 = angle_add(pvars->unk_A0, pvars->rate_C4);
        pvars->unk_A0 = r4;
        if (r4 < -0.52359879f) {
            pvars->unk_A0 = -0.52359879f;
            pvars->rate_C4 = 0.0f;
        } else if (0.52359879f < r4) {
            pvars->unk_A0 = 0.52359879f;
            pvars->rate_C4 = 0.0f;
        }
        yaw_damping = (turret_yaw_damping - 1.0f) * 1.20000005f + 1.0f;
        pitch_damping = (turret_pitch_damping - 1.0f) * 1.20000005f + 1.0f;
        pvars->rate_C0 = pvars->rate_C0 * yaw_damping;
        pvars->rate_C4 = pvars->rate_C4 * pitch_damping;
        pvars->layer_170.rotation.z = pvars->layer_F0.rotation.z = -pvars->unk_A0;
        joint_layer_drive(moby, &pvars->layer_F0, 2, 0.0432000011f, 0.432000041f);
        joint_layer_drive(moby, &pvars->layer_170, 3, 0.0432000011f, 0.432000041f);

        control_mode = display_is_50hz.view_setting;
        buttons_held = hero_pad->held;
        if ((buttons_held & 0x20) || ((buttons_held & 8) && control_mode != 0) ||
            ((moby->cur_seq == 1 || moby->cur_seq == 2) && !(moby->anim_flags & 2))) {
            buttons_pressed = hero_pad->pressed;
            if ((buttons_pressed & 0x20) || ((buttons_pressed & 8) && control_mode != 0)) {
                if (pvars->unk_B0 == 0) {
                    moby_anim_blend(moby, 2, 0, 1);
                } else {
                    moby_anim_blend(moby, 1, 0, 1);
                }
            } else if (moby->prev_seq == 1) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, moby->rotation.z, pvars->unk_A0);
                    moby_point_position(moby, 0, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars->velocity, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    camera_transform_marcadia.timer = 8;
                    camera_transform_marcadia.shake = 0.0299999993f;
                    camera_transform_marcadia.unk_30 = 0.0299999993f;
                    camera_transform_marcadia.unk_38 = 6;
                    camera_transform_marcadia.timer_2C = 0;
                    pvars->unk_B0 = 0;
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
                } else if (moby->anim_flags & 2) {
                    moby_anim_blend(moby, 2, 0, 1);
                }
            } else if (moby->prev_seq == 2) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, moby->rotation.z, pvars->unk_A0);
                    moby_point_position(moby, 1, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars->velocity, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    camera_transform_marcadia.timer = 8;
                    camera_transform_marcadia.shake = 0.0299999993f;
                    camera_transform_marcadia.unk_30 = 0.0299999993f;
                    camera_transform_marcadia.unk_38 = 6;
                    camera_transform_marcadia.timer_2C = 0;
                    pvars->unk_B0 = 1;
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
                } else if (moby->anim_flags & 2) {
                    moby_anim_blend(moby, 1, 0, 1);
                }
            }
        } else if (moby->cur_seq != 3 && (moby->anim_flags & 2)) {
            moby_anim_blend(moby, 3, 0, 1);
        }

        if (timer_tick(&pvars->timer_AC)) {
            moby_update_bounds(moby);
            moby->mode_flags |= 4;
            func_L04_003FDF80(0);
            r5 = turret_camera_distance;
            if (pvars->unk_A0 < 0.0f) {
                r5 = r5 + pvars->unk_A0 * turret_camera_pitch_pull;
            }
            moby_point_position(moby, 5, &c);
            dir_from_angles(&d, r5, moby->rotation.z, pvars->unk_A0);
            d.z += turret_camera_height;
            vec_add_ab(&e, &c, &d);
            camera_scripted_set_position(0, &e);
            f.x = 0.0f;
            f.y = -pvars->unk_A0;
            f.z = moby->rotation.z;
            camera_scripted_set_angles(0, &f);
        }
        reticle_marker_add(0, moby, 0xFF0F0FFF, 0, 0xD, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        return;

    case 3:
        if (moby_state_entered(moby)) {
            pvars->timer_E0 = 0;
            pvars->unk_94 = 0;
        }
        if (&pvars->gunner->bsphere != 0) {
            if (pvars->gunner->state == 0xFE) {
                moby_set_state(moby, 5, -1);
                pvars->gunner = 0;
                return;
            }
            if (pvars->gunner->state == 0xFD) {
                moby_set_state(moby, 5, -1);
                pvars->gunner = 0;
                return;
            }
            turret_place_gunner(moby, pvars, &seat_pos);
            target_index = ((MountedTurretUpdateVars *)pvars->gunner->pvar)->target_index;
            if (target_index == -1) {
                return;
            }
            target_info = moby_target_info(&moby_array[target_index]);
            if (target_info == 0) {
                return;
            }
            if (target_info->unk_1C == 0) {
                if (timer_tick(&pvars->timer_E0)) {
                    pvars->slew_DC = rand_range(-0.52359879f, 0.52359879f);
                    pvars->slew_D8 = rand_angle();
                    pvars->timer_E0 = rand_int(0x4B, 0x96);
                }
                angle_approach(&moby->rotation.z, &pvars->rate_C0, 0, pvars->slew_D8,
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_yaw_max_speed * 0.5f * 0.0174532924f * 0.0200000014f);
                angle_approach(&pvars->unk_A0, &pvars->rate_C4, 0, pvars->slew_DC,
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_pitch_max_speed * 0.5f * 0.0174532924f * 0.0200000014f);
                if ((u32)(moby->cur_seq - 4) < 2 && (moby->anim_flags & 2)) {
                    moby_anim_blend(moby, 0, 0, 5);
                }
            } else {
                if (timer_tick(&pvars->timer_E0)) {
                    moby_point_position(moby, 0, &d);
                    moby_point_position(moby, 1, &e);
                    vec3_lerp(&f, &d, &e, 0.5f);
                    vec_sub_ba(&g, target_info, &f);
                    r6 = fast_atan2(g.x, g.y);
                    pvars->slew_D8 = angle_add(r6, rand_range(-0.0872664601f, 0.0872664601f));
                    r7 = fast_atan2(vec_length_xy(&g), g.z);
                    pvars->slew_DC = angle_add(r7, rand_range(-0.0872664601f, 0.0872664601f));
                    pvars->timer_E0 = rand_int(0x19, 0x32);
                }
                angle_approach(&moby->rotation.z, &pvars->rate_C0, 0, pvars->slew_D8,
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_yaw_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_yaw_max_speed * 0.699999988f * 0.0174532924f * 0.0200000014f);
                angle_approach(&pvars->unk_A0, &pvars->rate_C4, 0, pvars->slew_DC,
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_pitch_accel_degrees * 0.5f * 0.0174532924f * 0.000400000019f,
                                  turret_gunner_pitch_max_speed * 0.699999988f * 0.0174532924f * 0.0200000014f);
                if ((u32)(moby->cur_seq - 4) >= 2) {
                    if (pvars->unk_B0 == 0) {
                        moby_anim_blend(moby, 4, 0, 1);
                    } else {
                        moby_anim_blend(moby, 5, 0, 1);
                    }
                }
            }
            pvars->layer_170.rotation.z = pvars->layer_F0.rotation.z = -pvars->unk_A0;
            joint_layer_drive(moby, &pvars->layer_F0, 2, 0.0432000011f, 0.432000041f);
            joint_layer_drive(moby, &pvars->layer_170, 3, 0.0432000011f, 0.432000041f);
            if (moby->cur_seq == 5) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, moby->rotation.z, pvars->unk_A0);
                    moby_point_position(moby, 0, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars->velocity * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    pvars->unk_B0 = 0;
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
                } else if (moby->anim_flags & 2) {
                    moby_anim_blend(moby, 4, 0, 1);
                }
            } else if (moby->cur_seq == 4) {
                if (anim_frame_reached(moby, 1.0f)) {
                    dir_from_angles(&d, 1.20000005f, moby->rotation.z, pvars->unk_A0);
                    moby_point_position(moby, 1, &e);
                    energy_l04_bolt_spawn(moby, (f32)pvars->velocity * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound(1, 0, moby);
                    pvars->unk_B0 = 1;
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
                } else if (moby->anim_flags & 2) {
                    moby_anim_blend(moby, 5, 0, 1);
                }
            }
        } else {
            if ((u32)(moby->cur_seq - 4) < 2 && (moby->anim_flags & 2)) {
                moby_anim_blend(moby, 0, 0, 5);
            }
            gunner = ((MountedTurretUpdateVarsView2 *)moby_array[pvars->moby_index].pvar)->gunner;
            if (gunner != 0) {
                pvars->gunner = gunner;
                turret_place_gunner(moby, pvars, &seat_pos);
            }
        }
        return;
    }
}
/* localdecomp:end func_L04_003D1550 */
