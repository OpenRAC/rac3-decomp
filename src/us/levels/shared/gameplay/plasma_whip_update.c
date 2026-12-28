#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/pad.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/globals_camera.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `plasma_whip_update`: the swing and effect timers use 60 Hz frames. The short
 * caller suffix on the weapon table preserves the compiler's order for the two saved addresses.
 * The callee `hero_change_state_us` has different catalogue entries in some levels.
 */
/* localdecomp:start func_L01_00356110 */
typedef struct {
    vu0_q saved;
    u8 pad10[4];
    f32 stretch;
    u8 pad18[4];
    f32 lag_turn;
    struct UpdateObject *effect;
    s32 handle;
    s32 level;
    s32 unused;
    s32 count;
} UpdateVars;

typedef struct UpdateObject {
    vu0_q transform;
    vu0_v4 position;
    u8 state;
    u8 pad21[3];
    u8 *class_data;
    u8 pad28[4];
    f32 scale;
    u8 opacity;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    UpdateVars *vars;
    u8 pad6c[0xC0 - 0x6C];
    vu0_q matrix[4];
} UpdateObject;


extern s32 game_mode_current_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow D_L01_002C5640_356110[];
extern struct Hero hero_us;
extern UpdatePad help_slots_us;
extern UpdateTab whip_scorch_marks_us;
extern u8 sound_slots_base_us[];
extern UpdateObject *D_L01_001E1AA0_00356110a[2];
__asm__(".extern D_L01_001E1AA0_00356110a, 16");
extern s32 whip_swing_sound_cooldown_us;
extern f32 whip_light_pulse_angle_us;
extern struct LightSlots light_slots_us[];
extern s32 whip_link_hide_delay_us;
extern s32 D_L01_001DD69C_00356110;
extern s32 D_L01_001DD6A0_00356110;
extern s32 D_L01_001DD6A4_00356110;
__asm__(".extern D_L01_001DD6C0, 4");
__asm__(".extern D_L01_001DD69C_00356110, 4");
__asm__(".extern D_L01_001DD6A0_00356110, 4");
__asm__(".extern D_L01_001DD6A4_00356110, 4");

extern void moby_remove_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void copy_matrix_rows3_us(void *, void *);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern void whip_rope_spawn(u8 *);
extern void whip_scorch_update_us(UpdateObject *);
extern s32 light_add(vu0_q *p, f32 x, f32 y, s32 color);
extern void light_remove(s32);
extern void help_show(s32, s32);
extern void sound_stop_us(s32);
extern s32 sound_slot_active_for_moby(UpdateObject *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 timer_tick_us(s32 *);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);

extern void whip_rope_ends(u8 *);
extern void whip_rope_lag(u8 *);
extern void whip_rope_hit_us(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);

extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void *whip_shock_wave_spawn(s32, vu0_q *, vu0_q *, f32, s32, s32);
extern void quantum_whip_wave_spawn_us(void *, void *, void *);
extern s32 level_custom_gravity_us;
extern s32 whip_shock_wave_pending_us;
extern struct CameraTransform camera_transform_us;
__asm__(".extern D_L01_001DD6BC, 4");

extern struct Pad *hero_pad_us;
extern s32 ammo_get(s32);
extern s32 hero_move_to_status(void);

extern void func_L01_004FC518_00356110(s32, s32);
extern void whip_throw_us(void);
extern s32 pad_button_for_us(s32, s32);
extern s32 pad_pressed_within(s32, s32, s32 *, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern void approach_float_us(void *, f32, f32);
extern s32 whip_tip_link_moby_us;
extern UpdateObject *D_L01_001E1AA0_00356110;
extern UpdateObject *D_L01_001E1AA0_00356110g;
__asm__(".extern D_L01_001E1AA0_00356110g, 4");
extern s32 gravity_cylinder_mode;
extern s32 D_L01_001DD694_00356110;
extern s32 D_L01_001DD698_00356110;
extern f32 D_L01_001DD6A8_00356110;
extern f32 whip_gravity_lag_turn_late_us;
extern f32 whip_gravity_stretch_early_us;
extern f32 whip_gravity_lag_turn_early_us;
extern s32 whip_gravity_switch_frame_us;
__asm__(".extern D_L01_001DD694_00356110, 4");
__asm__(".extern D_L01_001DD698_00356110, 4");
__asm__(".extern D_L01_001DD6A8_00356110, 4");
__asm__(".extern D_L01_001DD6AC, 4");
__asm__(".extern D_L01_001DD6B0, 4");
__asm__(".extern D_L01_001DD6B4, 4");
__asm__(".extern D_L01_001DD6B8, 4");
extern ClassInterfaceWhipUs *class_vtable_get(s32, s32, s32);


/* Update of the Plasma Whip's moby. It sets the rope up on the first frame, plays the
   level-dependent sounds and light, starts attacks from the pad, spawns the cutting wave during
   combos, eases the rope's stretch and lag for the hero's state, and updates and colors the rope
   links. */
void plasma_whip_update_us(UpdateObject *self)
{
    UpdateVars *vars = self->vars;
    vu0_q m[4];
    struct WeaponRow *row;
    s32 level;
    s32 t;

    if (game_mode_current_us)
        return;
    level = D_L01_002C5640_356110[item_weapon_rows_us[0x7F]].level;
    if (hero_us.pending) {
        moby_remove_us(hero_us.pending);
        hero_us.pending = 0;
    }
    if (hero_us.item_slots[0].item != 0x7F)
        return;

    if (self->state == 0) {
        s32 i;
        f32 scale;
        self->opacity = 0xFF;
        scale = ((UpdateObjectClassData *)self->class_data)->unk_24 * 0.3f;
        self->state = 1;
        self->flags |= 0x100;
        self->scale = scale;
        moby_joint_matrix_us(hero_us.body_moby, 0, m);
        *(vu0_q *)&self->position = m[3];
        copy_matrix_rows3_us(self->matrix, m);
        mat3_normalize_columns(self->matrix);
        refresh_moby_spatial_bounds_from_basis_us(self);
        whip_rope_spawn((u8 *)self);
        vars->handle = -1;
        whip_swing_sound_cooldown_us = 0;
        for (i = 24; i >= 0; i--)
            whip_scorch_marks_us.rows[i].f = 0;
        vars->count = whip_link_hide_delay_us;
    }
    whip_scorch_update_us(self);
    if (D_L01_001DD69C_00356110 == -1)
        D_L01_001DD69C_00356110 = light_add((vu0_q *)&self->position, 5.5f, 0.0f, 0x4080FF);
    if (!help_slots_us.unk_150 && !help_slots_us.unk_648 && level == 0
        && hero_us.look_cam_mode == 0)
        help_show(0xB79, 0x1C);
    if (!help_slots_us.unk_150 && !help_slots_us.unk_648 && level == 0
        && hero_us.look_cam_mode > 0)
        help_show(0xCDD, 0x86);

    if (D_L01_001E1AA0_00356110a[1] && ((((u8 *)D_L01_001E1AA0_00356110a[1])[0x34] ^ 1) & 1)) {
        if (vars->level != level) {
            s32 handle = vars->handle;
            if (handle != -1) {
                struct SoundSlot *slot = (struct SoundSlot *)(sound_slots_base_us + handle * 128);
                if (slot->owner == self && slot->state)
                    sound_stop_us(handle);
            }
            vars->handle = -1;
        }
        if ((u32)level < 2) {
            D_L01_001DD6A0_00356110 = 0x2055FF;
            D_L01_001DD6A4_00356110 = 0x5585FF;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = moby_play_sound_us(0, 4, self);
        } else if ((u32)(level - 2) < 2) {
            D_L01_001DD6A0_00356110 = 0xFF5520;
            D_L01_001DD6A4_00356110 = 0xFF8555;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = moby_play_sound_us(3, 4, self);
        } else if (level >= 4) {
            D_L01_001DD6A0_00356110 = 0xFF5520;
            D_L01_001DD6A4_00356110 = 0xFF8555;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = moby_play_sound_us(3, 4, self);
        }
    }
    vars->level = level;

    if ((D_L01_001E1AA0_00356110a[1] && (D_L01_001E1AA0_00356110a[1]->flags & 1)) || hero_us.no_firing) {
        s32 handle = vars->handle;
        if (handle != -1) {
            struct SoundSlot *slot = (struct SoundSlot *)(sound_slots_base_us + handle * 128);
            if (slot->owner == self && slot->state)
                sound_stop_us(handle);
        }
        vars->handle = -1;
        if (D_L01_001DD69C_00356110 != -1) {
            light_remove(D_L01_001DD69C_00356110);
            D_L01_001DD69C_00356110 = -1;
        }
    }

    timer_tick_us(&whip_swing_sound_cooldown_us);
    m[0] = *(vu0_q *)&self->position;
    if (D_L01_001DD69C_00356110 >= 0) {
        struct LightSlots *light = &light_slots_us[D_L01_001DD69C_00356110];
        f32 rate;
        f32 px, py, pz;
        f32 intensity;
        s32 color;
        px = ((f32 *)&m[0])[0];
        py = ((f32 *)&m[0])[1];
        pz = ((f32 *)&m[0])[2];
        light->pos = px;
        light->y = py;
        light->z = pz;
        rate = rand_range_us(800.0f, 160.0f);
        whip_light_pulse_angle_us = angle_add_us(whip_light_pulse_angle_us, rate * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        intensity = fast_sin_us(whip_light_pulse_angle_us * 0.1f);
        light = &light_slots_us[D_L01_001DD69C_00356110];
        light->w = intensity * 0.5f + 0.5f + 3.5f;
        intensity = fast_sin_us(whip_light_pulse_angle_us);
        color = colour_lerp_us(D_L01_001DD6A0_00356110, D_L01_001DD6A4_00356110, intensity * 0.5f + 0.5f);
        light = &light_slots_us[D_L01_001DD69C_00356110];
        light->red = (color & 255) * 0.0078125f;
        light->green = ((color >> 8) & 255) * 0.0078125f;
        light->blue = ((color >> 16) & 255) * 0.0078125f;
    }

    if (self->state == 0 || hero_us.item_slots[0].item != 0x7F)
        return;

    if (hero_us.state == 0x14 && hero_us.state_timer == 3)
        whip_shock_wave_pending_us = 1;
    if (whip_shock_wave_pending_us) {
        if (hero_us.state == 0x14 && hero_us.state_timer == 20 && level >= 3) {
            m[1] = ((struct UpdateObject *)hero_us.body_moby)->matrix[0];
            vec_scale_us(&m[1], &m[1], 0.75f);
            row = &D_L01_002C5640_356110[item_weapon_rows_us[0x7F]];
            whip_shock_wave_spawn((s32)self, (vu0_q *)&self->position, &m[1],
                            row->damage, 0x10000, 0);
            whip_shock_wave_pending_us = 0;
        }
        if (hero_us.state == 0x14 && hero_us.state_timer == 30) {
            camera_transform_us.shake = 0.4f;
            camera_transform_us.timer = 25;
            camera_transform_us.timer_2C = 0;
        }
        if (level >= 4 && !level_custom_gravity_us && hero_us.state == 0x13) {
            s32 swing = ((u8 *)hero_us.body_moby)[0x42];
            s32 spawn = 0;
            f32 angle = 0.0f;
            if (swing == 0x17) {
                spawn = hero_us.state_timer == 10;
            } else if (swing == 0x18) {
                spawn = hero_us.state_timer == 10;
                angle = -DEG_TO_RAD(20.0f);
            } else if (swing == 0x19) {
                spawn = hero_us.state_timer == 30;
                angle = DEG_TO_RAD(10.0f);
            }
            if (spawn) {
                m[1] = ((struct UpdateObject *)hero_us.body_moby)->matrix[0];
                vec_rotate_axis_us(&m[1], &m[1], &((struct UpdateObject *)hero_us.body_moby)->matrix[2], angle);
                vec_add_ab((vu0_v4 *)&m[2], &hero_us.pickup_point, (vu0_v4 *)&((struct UpdateObject *)hero_us.body_moby)->matrix[0]);
                quantum_whip_wave_spawn_us(self, &m[2], &m[1]);
            }
        }
    }

    if (vars->effect && (u32)(vars->effect->state - 10) >= 2) {
        hero_us.item_slots[0].unk_3C = 0;
        moby_remove_us(vars->effect);
        vars->effect = 0;
    }
    if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button)
        && self->state != 10 && self->state != 11 && !vars->effect
        && ammo_get(-1) && !hero_move_to_status()) {
        if (D_L01_001E1AA0_00356110a[1] && ((((u8 *)D_L01_001E1AA0_00356110a[1])[0x34] ^ 1) & 1)
            && !whip_swing_sound_cooldown_us && hero_us.state != 0x13) {
            if ((u32)level < 2) {
                whip_swing_sound_cooldown_us = 25;
                moby_play_sound_us(1, 0, self);
            } else if ((u32)(level - 2) < 2) {
                whip_swing_sound_cooldown_us = 25;
                moby_play_sound_us(4, 0, self);
            } else if (level >= 4) {
                whip_swing_sound_cooldown_us = 25;
                moby_play_sound_us(4, 0, self);
            }
        }
        t = 0;
        if (hero_us.item_slots[0].state == 2)
            t = hero_us.item_slots[0].fire_button;
        if (!hero_us.on_no_jump_ground) {
            if ((u32)hero_us.state_type < 2 || (hero_us.state_type == 4 && hero_us.landed_frames) || hero_us.state_type == 12) {
                s32 tmp[2];
                if (pad_pressed_within(t, 10, tmp, 0)) {
                    if (!pad_pressed_together(0x20, 0x80, 10, 5, 0) && hero_us.item_slots[0].moby) {
                        if (hero_us.item_slots[0].item == 0x7F) {
                            if (!hero_us.item_slots[0].thrown) {
                                if (!(hero_pad_us->held & pad_button_for_us(8, 0))
                                    && !((hero_us.state == 1 || hero_us.state == 0x1D || hero_us.look_cam_mode == 2) && hero_us.state_timer >= 21))
                                    func_L01_004FC518_00356110(0x13, 1);
                                else if ((hero_us.state == 1 || hero_us.state == 0x1D || hero_us.look_cam_mode == 2) && hero_us.state_timer >= 21) {
                                    if (ammo_get(-1))
                                        whip_throw_us();
                                } else if (ammo_get(-1))
                                    func_L01_004FC518_00356110(0x15, 1);
                            }
                        }
                    }
                }
            } else {
                s32 k;
                if ((hero_us.state == 7 || hero_us.state == 9 || hero_us.state == 8 || hero_us.state == 6
                     || (hero_us.state == 0xE && 32.0f < hero_us.anim_frame)
                     || (hero_us.state == 0xB && (((k = hero_us.flip_direction) != 3 && 18.0f < hero_us.anim_frame) || ((k = hero_us.flip_direction) == 3 && 20.0f < hero_us.anim_frame)))
                     || hero_us.state == 0x2C || hero_us.state == 0x11)
                    && hero_us.state_timer >= 11) {
                    s32 a5 = 14;
                    if (hero_us.state == 0xB || hero_us.state == 0xE)
                        a5 = 18;
                    if (pad_pressed_within(t, a5, 0, 0)) {
                        if ((hero_us.past_jump_apex == 0 ? 0.1f < hero_us.ground_clearance : 0.57f < hero_us.ground_clearance) || (hero_us.state == 8 && 0.57f < hero_us.ground_clearance)) {
                            if (hero_us.zipline_found == 0)
                                func_L01_004FC518_00356110(0x14, 1);
                        } else
                            func_L01_004FC518_00356110(0x13, 1);
                    }
                }
            }
        }
    }

    if (hero_us.item_slots[0].item == 0x7F) {
        if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) && !ammo_get(-1))
            moby_play_sound_us(0, 0, (void *)whip_tip_link_moby_us);
        if (hero_us.item_slots[0].item == 0x7F) {
            if (!vars->effect) {
                *(vu0_q *)vars = ((vu0_q *)D_L01_001E1AA0_00356110)[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[1] = ((vu0_q *)((struct UpdateObject *)hero_us.item_slots[0].moby))[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[12] = ((vu0_q *)((struct UpdateObject *)hero_us.item_slots[0].moby))[12];
                ((vu0_q *)D_L01_001E1AA0_00356110)[13] = ((vu0_q *)((struct UpdateObject *)hero_us.item_slots[0].moby))[13];
                ((vu0_q *)D_L01_001E1AA0_00356110)[14] = ((vu0_q *)((struct UpdateObject *)hero_us.item_slots[0].moby))[14];
                refresh_moby_spatial_bounds_from_basis_us(D_L01_001E1AA0_00356110g);
            } else {
                *(vu0_q *)vars = ((vu0_q *)vars->effect)[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[1] = ((vu0_q *)vars->effect)[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[12] = ((vu0_q *)vars->effect)[12];
                ((vu0_q *)D_L01_001E1AA0_00356110)[13] = ((vu0_q *)vars->effect)[13];
                ((vu0_q *)D_L01_001E1AA0_00356110)[14] = ((vu0_q *)vars->effect)[14];
                refresh_moby_spatial_bounds_from_basis_us(D_L01_001E1AA0_00356110g);
            }
        }
    }

    if (hero_us.state == 0x13) {
        ClassInterfaceWhipUs *vt = class_vtable_get(0x19E1, 1, 0x6C);
        s32 v = 0;
        if (vt)
            v = vt->fn();
        if (level_custom_gravity_us || gravity_cylinder_mode || hero_us.gravity_boots_on) {
            if (whip_gravity_switch_frame_us < hero_us.state_timer) {
                vars->stretch = D_L01_001DD6A8_00356110;
                vars->lag_turn = whip_gravity_lag_turn_late_us;
            } else {
                vars->stretch = whip_gravity_stretch_early_us;
                vars->lag_turn = whip_gravity_lag_turn_early_us;
            }
        } else if (!v) {
            hero_us.anim_rate = 1.1f;
            if (hero_us.state_timer >= 7) {
                if (((u8 *)hero_us.body_moby)[0x42] == 0x19) {
                    approach_float_us(&vars->stretch, 0.6f, 0.200000018f);
                    approach_float_us(&vars->lag_turn, 0.8f, 0.150000006f);
                } else {
                    if (D_L01_001DD698_00356110)
                        approach_float_us(&vars->stretch, 0.9f, 0.200000018f);
                    approach_float_us(&vars->lag_turn, 0.9f, 0.150000006f);
                }
            } else {
                if (D_L01_001DD698_00356110)
                    vars->stretch = 0.25f;
                vars->lag_turn = 0.5f;
            }
        } else {
            hero_us.anim_rate = 1.1f;
            if (hero_us.state_timer >= 15) {
                if (D_L01_001DD698_00356110)
                    approach_float_us(&vars->stretch, 0.9f, 0.200000018f);
                if (hero_us.anim_changing)
                    vars->lag_turn = 0.4f;
                else
                    vars->lag_turn = 0.9f;
                if (((u8 *)hero_us.body_moby)[0x42] == 0x19) {
                    approach_float_us(&vars->stretch, 0.3f, 0.183333337f);
                    approach_float_us(&vars->lag_turn, 0.5f, 0.150000006f);
                }
            } else {
                if (D_L01_001DD698_00356110)
                    approach_float_us(&vars->stretch, 0.25f, 0.100000009f);
                approach_float_us(&vars->lag_turn, 0.5f, 0.0333333351f);
            }
        }
    } else if (hero_us.state == 0x14 && hero_us.state_timer >= 7) {
        ClassInterfaceWhipUs *vt = class_vtable_get(0x19E1, 1, 0x6C);
        s32 v = 0;
        if (vt)
            v = vt->fn();
        if (!v) {
            if (hero_us.state_timer >= 21) {
                if (D_L01_001DD698_00356110)
                    vars->stretch = 0.8f;
                vars->lag_turn = 0.8f;
            } else {
                if (D_L01_001DD698_00356110)
                    approach_float_us(&vars->stretch, 0.7f, 0.100000009f);
                approach_float_us(&vars->lag_turn, 0.7f, 0.0333333351f);
            }
        } else {
            if (hero_us.state_timer >= 21) {
                if (D_L01_001DD698_00356110)
                    vars->stretch = 0.7f;
                vars->lag_turn = 0.7f;
            } else {
                if (D_L01_001DD698_00356110)
                    approach_float_us(&vars->stretch, 0.5f, 0.100000009f);
                approach_float_us(&vars->lag_turn, 0.5f, 0.0333333351f);
            }
        }
    } else {
        if (hero_us.item_slots[0].moby && vars->effect) {
            approach_float_us(&vars->lag_turn, 0.9f, 0.0333333351f);
            approach_float_us(&vars->stretch, 0.5f, 0.0333333351f);
        } else {
            vars->stretch = *(f32 *)&D_L01_001DD694_00356110;
            vars->lag_turn = 0.0f;
        }
    }

    if (D_L01_001E1AA0_00356110a[1]) {
        UpdateObject **tab = &D_L01_001E1AA0_00356110 + 1;
        s32 i;
        whip_rope_ends((u8 *)self);
        whip_rope_lag((u8 *)self);
        whip_rope_hit_us((u8 *)self);
        for (i = 0; i < 9; i++) {
            if ((u32)level < 2) {
                moby_set_colour((u8 *)tab[i], 0xBF, 0x40, 0x20);
            } else if ((u32)(level - 2) < 2) {
                moby_set_colour((u8 *)tab[i], 0x20, 0x40, 0xBF);
            } else if (level >= 4) {
                tab[i]->flags &= ~0x200;
                moby_set_colour((u8 *)tab[i], 0, 0, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_00356110 */
