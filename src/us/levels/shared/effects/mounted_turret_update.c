#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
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

/*
 * NTSC-U version of `mounted_turret_update` in src/levels/shared/effects/fx_jagged_beam.c:
 * per-frame steps are 5/6 of PAL's and frame counts 6/5 of them, PAL's 1.2 and 1.44 factors are
 * gone, and the particle spread is 0.65 instead of 0.58. The particle loops count up: counting
 * down puts the loop counter ahead of v + 0xAC in the first one.
 */

/* localdecomp:start func_L04_003CF6C8 */
#include "vu0.h"

extern struct Hero hero_us; __asm__(".extern D_001A4BE0, 16");
extern FxJaggedBeamView D_001A30B0_003D1550; __asm__(".extern D_001A30B0_003D1550, 16");
extern struct DisplayIs50hz display_is_50hz_us; __asm__(".extern D_00143950, 16");
extern struct Pad *hero_pad_us;
extern s32 message_slots_marcadia_us[];
extern struct Moby *moby_array_base_marcadia_us;
extern struct CameraTransform camera_transform_marcadia_us; __asm__(".extern D_L04_001E28C0, 16");
extern u8 light_slots_marcadia_us[];
extern f32 D_L04_001DEBA0_003CF6C8; __asm__(".extern D_L04_001DEBA0_003CF6C8, 4");
extern f32 D_L04_001DEBA4_003CF6C8; __asm__(".extern D_L04_001DEBA4_003CF6C8, 4");
extern f32 D_L04_001DEBA8_003CF6C8; __asm__(".extern D_L04_001DEBA8_003CF6C8, 4");
extern f32 D_L04_001DEBB0_003CF6C8[2]; __asm__(".extern D_L04_001DEBB0_003CF6C8, 4");
extern f32 D_L04_001DEBC0_003CF6C8; __asm__(".extern D_L04_001DEBC0_003CF6C8, 4");
extern f32 turret_hero_seat_offset_us; __asm__(".extern D_L04_001DEBC4, 4");
extern f32 turret_seat_height_us; __asm__(".extern D_L04_001DEBC8, 4");
extern f32 D_L04_001DEBCC; __asm__(".extern D_L04_001DEBCC, 4");
extern f32 D_L04_001DEBD0; __asm__(".extern D_L04_001DEBD0, 4");
extern f32 turret_yaw_accel_degrees_us; __asm__(".extern D_L04_001DEBD4, 4");
extern f32 turret_pitch_accel_degrees_us; __asm__(".extern D_L04_001DEBD8, 4");
extern f32 turret_yaw_damping_us; __asm__(".extern D_L04_001DEBDC, 4");
extern f32 turret_pitch_damping_us; __asm__(".extern D_L04_001DEBE0, 4");
extern f32 turret_gunner_yaw_max_speed_us; __asm__(".extern D_L04_001DEBEC, 4");
extern f32 turret_gunner_pitch_max_speed_us; __asm__(".extern D_L04_001DEBF0, 4");
extern s32 D_L04_001DEBF8_003CF6C8; __asm__(".extern D_L04_001DEBF8_003CF6C8, 4");

extern void turret_init(struct Moby *, struct TurretVars *);
extern s32 turret_damage_update_us(struct Moby *, struct TurretVars *);
extern void turret_hud_create(void);
extern void turret_hud_release(void);
extern void turret_hud_health_update(struct Moby *, struct TurretVars *);
extern void turret_place_gunner(struct Moby *, struct TurretVars *, void *);
extern void energy_l04_bolt_spawn_us(struct Moby *, f32, void *, void *, s32, u32, s32, s32);
extern void func_L04_003FBBB8(s32);
extern void particle_spawn_velocity_sprite(void *, void *, u32, s32, f32);
extern s32 hero_change_state_marcadia_us(s32, s32);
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
extern s32 anim_frame_reached_us(void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 fe_func_0038CAD0(void *);
extern void zero_qwords_us(void *, s32);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 vec_length_xy_us(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void fe_func_003C7C38(void *);
extern s32 fe_func_00382498(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x50];
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ u8 pad_54[0xC8];
    /* 0x11C */ u8 *unk_11C;
} MountedTurretUpdateVarsView;

typedef struct {
    /* 0x000 */ u8 pad_00[0x11C];
    /* 0x11C */ u8 *unk_11C;
} MountedTurretUpdateVarsView2View;



/* Update for a mountable gun turret. Handles the hero getting on and off, then runs by state: 1
   waits empty (with a blinking light), 2 is aimed and fired by the hero from its two barrels in
   turn, 3 is worked by a gunner moby that aims at its own target or sweeps at random. */
void mounted_turret_update_us(struct Moby *self) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    struct TurretVars *v;
    u8 *h;
    struct TargetInfo *q;
    struct MountedTurretLight *ent;
    s32 i;
    s32 n;
    s32 idx;
    u32 fl;
    u32 fl2;
    u8 k2;
    s32 idx2;
    f32 m1, m2;
    u8 k;
    f32 x;
    f32 y;
    f32 r1, r2, r3, r4, r5, r6, r7;
    f32 y1, y2, y3;
    f32 dx, dy, dz;

    v = self->pvar;
    if (self->state == 0) {
        turret_init(self, v);
    }
    if (level_chunk_is_current_at(&self->position) == 0) {
        return;
    }
    if (turret_damage_update_us(self, v) == 0) {
        return;
    }

    if (self->cur_seq == 1 || self->cur_seq == 2 || self->cur_seq == 5 || self->cur_seq == 4) {
        v->angle = angle_add_us(v->angle, DEG_TO_RAD(390.0f) * NTSC_FRAME_TIME);
        v->lift = v->lift + 0.13333334f;
    } else {
        v->angle = angle_add_us(v->angle, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        v->lift = v->lift - 0.0333333351f;
    }
    if (0.5f < v->lift) {
        v->lift = 0.5f;
    } else if (v->lift < 0.0f) {
        v->lift = 0.0f;
    }
    self->glow_color = colour_lerp_us(0x8F505050, 0x8F808080,
                                          fast_sin_us(v->angle) * 0.5f + v->lift);
    self->mode_flags &= ~4;
    moby_point_position_us(self, 4, &a);
    a.z += turret_seat_height_us;

    if (v->unk_82 != 2) {
        if (fe_func_0038CAD0(&v->timer_98) && self->class_byte == 1 && hero_us.state_type != 0x14 &&
            hero_us.state_type != 7 && hero_us.state != 0x39 && message_slots_marcadia_us[0] == 0) {
            hero_us.rot = self->rotation;
            b.x = fast_cos_us(hero_us.rot.z) * turret_hero_seat_offset_us;
            b.y = fast_sin_us(hero_us.rot.z) * turret_hero_seat_offset_us;
            b.z = 0.0f;
            vec_add_ba(&hero_us.pos, &a, &b);
            zero_qwords_us(&hero_us.intended_vel, 0xA0);
            b.x = fast_cos_us(hero_us.rot.z) * D_L04_001DEBCC;
            b.y = fast_sin_us(hero_us.rot.z) * D_L04_001DEBCC;
            b.z = 0.0f;
            r1 = D_L04_001DEBD0 - turret_seat_height_us;
            vec_add_ab(&hero_us.body_center, &a, &b);
            hero_us.body_center.z += r1;
            if (((hero_pad_us->pressed & 0x10) && v->unk_81 == 0) ||
                (self->state == 2 && hero_us.state != 0x31)) {
                camera_end_current(0, 0);
                turret_hud_release();
                hero_us.body_moby->collision = hero_us.body_moby->pclass->collision;
                hero_us.look_cam_ready = 0;
                hero_change_state_marcadia_us(0, 1);
                hero_us.vehicle_moby = 0;
                self->class_byte = 2;
                moby_set_state(self, 1, -1);
                moby_set_triggered(self, 0);
                moby_anim_blend_us(self, 0, 0, 1);
            } else {
                if (self->state != 2) {
                    v->timer_AC = 2;
                    camera_scripted_set(0, &hero_us.body_moby->position, &hero_us.body_moby->rotation, 0, 0, 0);
                    if (self->cur_seq != 3) {
                        moby_anim_blend_us(self, 3, 0, 5);
                    }
                }
                moby_set_state(self, 2, -1);
                moby_set_triggered(self, 1);
                self->anim_speed = 2.0f;
                if (v->unk_81 != 0) {
                    v->unk_82 = 1;
                }
            }
        } else if (self->class_byte == 2) {
            if (1.20000005f < vec_distance_us(&a, &hero_us.body_moby->position) ||
                hero_us.ground_moby != self || v->unk_82 == 1) {
                self->class_byte = 0;
                v->timer_98 = 60;
            }
        } else if (hero_us.state_type != 0x14 && hero_us.state_type != 7 &&
                   hero_us.state != 0x39) {
            if ((v->unk_82 == 1 && vec_distance_us(&a, &hero_us.body_moby->position) < 4.0f) ||
                (hero_us.ground_moby == self &&
                 vec_distance_us(&a, &hero_us.body_moby->position) < 1.20000005f)) {
                if (v->timer_98 == 0 && message_slots_marcadia_us[0] == 0) {
                    if (v->unk_82 == 1) {
                        self->position.z = v->position_z - D_L04_001DEBC0_003CF6C8;
                    }
                    self->class_byte = 1;
                    hero_change_state_marcadia_us(0x31, 1);
                    hero_us.vehicle_moby = self;
                    hero_us.body_moby->collision = 0;
                    hero_us.look_cam_ready = 1;
                    turret_hud_create();
                }
            }
        }
    }

    switch (self->state) {
    case 1:
        if (v->unk_82 != 2 && vec_distance_xy_us(&self->position, &hero_us.pos) < 4.0f) {
            if (v->unk_82 == 1) {
                self->position.z = v->position_z - D_L04_001DEBC0_003CF6C8;
                v->rate_C0 = 0.0f;
            } else {
                y1 = self->position.z;
                self->position.z = y1 + ((v->position_z - D_L04_001DEBC0_003CF6C8) - y1) * 0.109999999f;
                if (hero_us.ground_moby != self) {
                    r2 = fe_func_0038D160(hero_us.pos.x - self->position.x,
                                      hero_us.pos.y - self->position.y);
                    r2 = angle_sub_us(r2, self->rotation.z);
                    r2 = angle_add_us(r2, DEG_TO_RAD(180.0f));
                    v->rate_C0 = angle_add_us(v->rate_C0, r2 * 0.00999999978f) * 0.899999976f;
                    self->rotation.z = angle_add_us(self->rotation.z, v->rate_C0);
                } else {
                    v->rate_C0 = 0.0f;
                }
            }
            vec_rotate_by_matrix_us(&d, D_L04_001DEBB0_003CF6C8, self->matrix);
            vec_add_ab(&d, &d, &a);
            if (v->light_slot == -1) {
                v->count = 0;
                v->light_slot = light_add_floats(&d, 0.400000006f, 0.0f, 4.0f, 4.0f, 4.0f);
                moby_play_sound_us(2, 0, self);
                return;
            }
            dx = d.x;
            dy = d.y;
            dz = d.z;
            ent = light_slots_marcadia_us + (v->light_slot << 5);
            ent->unk_10 = dx;
            ent->unk_14 = dy;
            ent->unk_18 = dz;
            n = v->count + 1;
            v->count = n;
            if (n >= 0x29 || !(n & 4) || (n >= 0x19 && (n & 0xA) == 0xA)) {
                ent->unk_00 = 4.0f;
                ent->unk_1C = 0.400000006f;
            } else {
                *(s32 *)&ent->unk_1C = 0;
            }
            return;
        }
        y2 = self->position.z;
        if (y2 < v->position_z) {
            self->position.z = y2 + NTSC_FRAME_TIME;
        } else {
            self->position.z = v->position_z;
        }
        if (hero_us.ground_moby == self) {
            return;
        }
        if (v->light_slot != -1) {
            moby_play_sound_us(0, 0, self);
            light_remove(v->light_slot);
            v->light_slot = -1;
        }
        return;

    case 2:
        turret_hud_health_update(self, v);
        D_001A30B0_003D1550.moby = self;
        y3 = self->position.z;
        if (y3 < v->position_z) {
            self->position.z = y3 + NTSC_FRAME_TIME;
        } else {
            self->position.z = v->position_z;
        }
        k = display_is_50hz_us.view_setting;
        if (D_L04_001DEBF8_003CF6C8 != 0) {
            x = hero_pad_us->lx + hero_pad_us->rx;
            c.x = x;
            if (1.0f < x) {
                c.x = 1.0f;
            } else if (x < -1.0f) {
                c.x = -1.0f;
            }
            {
                f32 hi = 1.0f;
                f32 lo = -1.0f;

                y = -(hero_pad_us->ly + hero_pad_us->ry);
                c.y = y;
                if (hi < y) {
                    c.y = hi;
                } else if (y < lo) {
                    c.y = lo;
                }
            }
        } else {
            c.x = hero_us.stick_x;
            c.y = hero_us.stick_y;
        }
        switch (k) {
        case 0:
            y = c.y;
            if (display_is_50hz_us.unk_14 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 1:
            y = c.y;
            if (display_is_50hz_us.unk_24 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 2:
            y = c.y;
            if (display_is_50hz_us.unk_34 == 0) {
                y = -y;
            }
            c.y = y;
            x = c.x;
            if (display_is_50hz_us.unk_64 != 0) {
                x = -x;
            }
            c.x = x;
            break;
        }
        r3 = vec_length_xy_us(&c);
        if (1.0f < r3) {
            divide_vector_xyz(&c, &c, r3);
        }
        v->rate_C0 = v->rate_C0 + turret_yaw_accel_degrees_us * DEG_TO_RAD(1.0f) * 0.000277777785f * -c.x;
        if (c.x == 0.0f) {
            v->rate_C0 = 0.0f;
        }
        if (v->rate_C0 != 0.0f) {
            u8 *e1;
            u8 *b1;
            n = v->turn_sound;
            if (n == -1 || (b1 = &D_001A30B0_003D1550, ((struct SoundSlot *)(e1 = b1 + (n << 7)))->owner != self) ||
                e1[0xD0] == 0) {
                v->turn_sound = moby_play_sound_us(3, 4, self);
            }
        } else {
            idx2 = v->turn_sound;
            if (idx2 != -1) {
                struct SoundSlot *e2 = (u8 *)&D_001A30B0_003D1550 + (idx2 << 7);
                if (e2->owner == self && e2->state != 0) {
                    sound_stop_us(idx2);
                }
            }
            v->turn_sound = -1;
        }
        v->rate_C4 = v->rate_C4 + turret_pitch_accel_degrees_us * DEG_TO_RAD(1.0f) * 0.000277777785f * -c.y;
        if (c.y == 0.0f) {
            v->rate_C4 = 0.0f;
        }
        self->rotation.z = angle_add_us(self->rotation.z, v->rate_C0);
        r4 = angle_add_us(v->pitch, v->rate_C4);
        v->pitch = r4;
        if (r4 < -DEG_TO_RAD(30.0f)) {
            v->pitch = -DEG_TO_RAD(30.0f);
            v->rate_C4 = 0.0f;
        } else if (DEG_TO_RAD(30.0f) < r4) {
            v->pitch = DEG_TO_RAD(30.0f);
            v->rate_C4 = 0.0f;
        }
        m1 = turret_yaw_damping_us;
        m2 = turret_pitch_damping_us;
        v->rate_C0 = v->rate_C0 * m1;
        v->rate_C4 = v->rate_C4 * m2;
        v->layer_170.rotation.z = v->layer_F0.rotation.z = -v->pitch;
        joint_layer_drive(self, &v->layer_F0, 2, 0.0299999993f, 0.300000012f);
        joint_layer_drive(self, &v->layer_170, 3, 0.0299999993f, 0.300000012f);

        k2 = display_is_50hz_us.view_setting;
        fl = hero_pad_us->held;
        if ((fl & 0x20) || ((fl & 8) && k2 != 0) ||
            ((self->cur_seq == 1 || self->cur_seq == 2) && !(self->anim_flags & 2))) {
            fl2 = hero_pad_us->pressed;
            if ((fl2 & 0x20) || ((fl2 & 8) && k2 != 0)) {
                if (v->unk_B0 == 0) {
                    moby_anim_blend_us(self, 2, 0, 1);
                } else {
                    moby_anim_blend_us(self, 1, 0, 1);
                }
            } else if (self->prev_seq == 1) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, self->rotation.z, v->pitch);
                    moby_point_position_us(self, 0, &e);
                    energy_l04_bolt_spawn_us(self, (f32)v->velocity, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound_us(1, 0, self);
                    camera_transform_marcadia_us.timer = 10;
                    camera_transform_marcadia_us.shake = 0.0299999993f;
                    camera_transform_marcadia_us.unk_30 = 0.0299999993f;
                    camera_transform_marcadia_us.unk_38 = 7;
                    camera_transform_marcadia_us.timer_2C = 0;
                    v->unk_B0 = 0;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range_us(-1.0f, 1.0f);
                        g.y = rand_range_us(-1.0f, 1.0f);
                        g.z = rand_range_us(-1.0f, 1.0f);
                        f = g;
                        vec_set_length_us(&f, &f, vec_length_us(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length_us(&f, &f, rand_range_us(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    vec_set_length_us(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self->anim_flags & 2) {
                    moby_anim_blend_us(self, 2, 0, 1);
                }
            } else if (self->prev_seq == 2) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, self->rotation.z, v->pitch);
                    moby_point_position_us(self, 1, &e);
                    energy_l04_bolt_spawn_us(self, (f32)v->velocity, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound_us(1, 0, self);
                    camera_transform_marcadia_us.timer = 10;
                    camera_transform_marcadia_us.shake = 0.0299999993f;
                    camera_transform_marcadia_us.unk_30 = 0.0299999993f;
                    camera_transform_marcadia_us.unk_38 = 7;
                    camera_transform_marcadia_us.timer_2C = 0;
                    v->unk_B0 = 1;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range_us(-1.0f, 1.0f);
                        g.y = rand_range_us(-1.0f, 1.0f);
                        g.z = rand_range_us(-1.0f, 1.0f);
                        f = g;
                        vec_set_length_us(&f, &f, vec_length_us(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length_us(&f, &f, rand_range_us(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    vec_set_length_us(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self->anim_flags & 2) {
                    moby_anim_blend_us(self, 1, 0, 1);
                }
            }
        } else if (self->cur_seq != 3 && (self->anim_flags & 2)) {
            moby_anim_blend_us(self, 3, 0, 1);
        }

        if (fe_func_0038CAD0(&v->timer_AC)) {
            fe_func_003C7C38(self);
            self->mode_flags |= 4;
            func_L04_003FBBB8(0);
            r5 = D_L04_001DEBA0_003CF6C8;
            if (v->pitch < 0.0f) {
                r5 = r5 + v->pitch * D_L04_001DEBA8_003CF6C8;
            }
            moby_point_position_us(self, 5, &c);
            fe_func_00382760(&d, r5, self->rotation.z, v->pitch);
            d.z += D_L04_001DEBA4_003CF6C8;
            vec_add_ab(&e, &c, &d);
            camera_scripted_set_position(0, &e);
            f.x = 0.0f;
            f.y = -v->pitch;
            f.z = self->rotation.z;
            camera_scripted_set_angles(0, &f);
        }
        reticle_marker_add(0, self, 0xFF0F0FFF, 0, 0xD, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        return;

    case 3:
        if (moby_state_entered(self)) {
            v->timer_E0 = 0;
            v->unk_94 = 0;
        }
        if (&v->gunner->bsphere != 0) {
            if (v->gunner->state == 0xFE) {
                moby_set_state(self, 5, -1);
                v->gunner = 0;
                return;
            }
            if (v->gunner->state == 0xFD) {
                moby_set_state(self, 5, -1);
                v->gunner = 0;
                return;
            }
            turret_place_gunner(self, v, &a);
            idx = ((MountedTurretUpdateVarsView *)v->gunner->pvar)->unk_50;
            if (idx == -1) {
                return;
            }
            q = moby_target_info(&moby_array_base_marcadia_us[idx]);
            if (q == 0) {
                return;
            }
            if (q->kind == 0) {
                if (fe_func_0038CAD0(&v->timer_E0)) {
                    v->slew_DC = rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f));
                    v->slew_D8 = rand_angle_us();
                    v->timer_E0 = fe_func_00382498(0x5A, 0xB4);
                }
                angle_approach(&self->rotation.z, &v->rate_C0, 0, v->slew_D8,
                                  turret_yaw_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_yaw_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_gunner_yaw_max_speed_us * 0.5f * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                angle_approach(&v->pitch, &v->rate_C4, 0, v->slew_DC,
                                  turret_pitch_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_pitch_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_gunner_pitch_max_speed_us * 0.5f * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                if ((u32)(self->cur_seq - 4) < 2 && (self->anim_flags & 2)) {
                    moby_anim_blend_us(self, 0, 0, 6);
                }
            } else {
                if (fe_func_0038CAD0(&v->timer_E0)) {
                    moby_point_position_us(self, 0, &d);
                    moby_point_position_us(self, 1, &e);
                    fe_func_0038CDF8(&f, &d, &e, 0.5f);
                    vec_sub_ba(&g, q, &f);
                    r6 = fe_func_0038D160(g.x, g.y);
                    v->slew_D8 = angle_add_us(r6, rand_range_us(-DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f)));
                    r7 = fe_func_0038D160(vec_length_xy_us(&g), g.z);
                    v->slew_DC = angle_add_us(r7, rand_range_us(-DEG_TO_RAD(5.0f), DEG_TO_RAD(5.0f)));
                    v->timer_E0 = fe_func_00382498(0x1E, 0x3C);
                }
                angle_approach(&self->rotation.z, &v->rate_C0, 0, v->slew_D8,
                                  turret_yaw_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_yaw_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_gunner_yaw_max_speed_us * 0.699999988f * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                angle_approach(&v->pitch, &v->rate_C4, 0, v->slew_DC,
                                  turret_pitch_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_pitch_accel_degrees_us * 0.5f * DEG_TO_RAD(1.0f) * 0.000277777785f,
                                  turret_gunner_pitch_max_speed_us * 0.699999988f * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
                if ((u32)(self->cur_seq - 4) >= 2) {
                    if (v->unk_B0 == 0) {
                        moby_anim_blend_us(self, 4, 0, 1);
                    } else {
                        moby_anim_blend_us(self, 5, 0, 1);
                    }
                }
            }
            v->layer_170.rotation.z = v->layer_F0.rotation.z = -v->pitch;
            joint_layer_drive(self, &v->layer_F0, 2, 0.0299999993f, 0.300000012f);
            joint_layer_drive(self, &v->layer_170, 3, 0.0299999993f, 0.300000012f);
            if (self->cur_seq == 5) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, self->rotation.z, v->pitch);
                    moby_point_position_us(self, 0, &e);
                    energy_l04_bolt_spawn_us(self, (f32)v->velocity * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound_us(1, 0, self);
                    v->unk_B0 = 0;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range_us(-1.0f, 1.0f);
                        g.y = rand_range_us(-1.0f, 1.0f);
                        g.z = rand_range_us(-1.0f, 1.0f);
                        f = g;
                        vec_set_length_us(&f, &f, vec_length_us(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length_us(&f, &f, rand_range_us(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    vec_set_length_us(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self->anim_flags & 2) {
                    moby_anim_blend_us(self, 4, 0, 1);
                }
            } else if (self->cur_seq == 4) {
                if (anim_frame_reached_us(self, 1.0f)) {
                    fe_func_00382760(&d, 1.0f, self->rotation.z, v->pitch);
                    moby_point_position_us(self, 1, &e);
                    energy_l04_bolt_spawn_us(self, (f32)v->velocity * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    moby_play_sound_us(1, 0, self);
                    v->unk_B0 = 1;
                    for (i = 0; i < 5; i++) {
                        *(vu0_q *)&g = 0;
                        g.x = rand_range_us(-1.0f, 1.0f);
                        g.y = rand_range_us(-1.0f, 1.0f);
                        g.z = rand_range_us(-1.0f, 1.0f);
                        f = g;
                        vec_set_length_us(&f, &f, vec_length_us(&d) * 0.649999976f);
                        vec_add_ab(&f, &d, &f);
                        vec_set_length_us(&f, &f, rand_range_us(0.0500000045f, 0.100000009f));
                        particle_spawn_velocity_sprite(&e, &f, 0x5F2F4F6F, fe_func_00382498(5, 10), 50000.0f);
                    }
                    vec_set_length_us(&d, &d, 0.00833333377f);
                    particle_spawn_velocity_sprite(&e, &d, 0x2F4F7F7F, fe_func_00382498(4, 7), 500000.0f);
                } else if (self->anim_flags & 2) {
                    moby_anim_blend_us(self, 5, 0, 1);
                }
            }
        } else {
            if ((u32)(self->cur_seq - 4) < 2 && (self->anim_flags & 2)) {
                moby_anim_blend_us(self, 0, 0, 6);
            }
            h = ((MountedTurretUpdateVarsView2View *)moby_array_base_marcadia_us[v->moby_index].pvar)->unk_11C;
            if (h != 0) {
                v->gunner = h;
                turret_place_gunner(self, v, &a);
            }
        }
        return;
    }
}
/* localdecomp:end func_L04_003CF6C8 */
