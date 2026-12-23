#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/variants/levels/shared/gameplay/plasma_whip_update.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_00356C88 */
/* Does nothing. */
void func_L01_00356C88(void) {

}
/* localdecomp:end func_L01_00356C88 */

/* localdecomp:start func_L01_00356C90 */
/* Does nothing. */
void func_L01_00356C90(void) {

}
/* localdecomp:end func_L01_00356C90 */

/* localdecomp:start func_L01_00356C98 */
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

typedef struct {
    u8 pad0[0xE0];
    vu0_v4 position;
    u8 padF0[0x1B8 - 0xF0];
    s32 animation;
    u8 pad1BC[0x33C - 0x1BC];
    f32 f33C;
    u8 pad340[0x368 - 0x340];
    s16 h368;
    u8 pad36A[0x46C - 0x36A];
    u8 b46C;
    u8 pad46D;
    u8 b46E;
    u8 pad46F;
    u8 pad470[0x4A4 - 0x470];
    s32 f4A4;
    u8 pad4A8[0x69C - 0x4A8];
    s32 f69C;
    u8 pad6A0[0xC00 - 0x6A0];
    f32 fC00;
    u8 padC04[0xC0C - 0xC04];
    s32 fC0C;
    u8 padC10[0xC18 - 0xC10];
    f32 fC18;
    u8 padC1C[0x1200 - 0xC1C];
    UpdateObject *tgt;
    u8 pad1204[0x1210 - 0x1204];
    s32 mask;
    u8 pad1214[0x121A - 0x1214];
    u8 b121A;
    u8 pad121B;
    u8 b121C;
    u8 pad121D[0x1224 - 0x121D];
    s32 f1224;
    s32 f1228;
    u8 pad122C[0x147C - 0x122C];
    u8 b147C;
    u8 pad147D[0x16B0 - 0x147D];
    s32 f16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    UpdateObject *object;
    s32 state;
    u8 pad25C8[4];
    u32 f25CC;
    u8 pad25D0[0x25ED - 0x25D0];
    u8 busy;
    u8 pad25EE[0x28D0 - 0x25EE];
    void *pending;
} UpdateHero;

typedef struct {
    u8 pad[0x530];
} UpdateRow;

typedef struct {
    f32 red, green, blue;
    f32 unknown;
    f32 x, y, z, radius;
} UpdateLight;

extern s32 game_mode_current;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern UpdateHero hero_00356C98;
typedef struct {
    u8 pad0[0x150];
    u16 h150;
    u8 pad152[0x648 - 0x152];
    u16 h648;
} UpdatePad;
extern UpdatePad help_slots;
typedef struct { u8 pad0[0x514]; struct { s32 f; u8 pad[0x52C]; } rows[25]; } UpdateTab;
extern UpdateTab whip_scorch_marks;
extern u8 sound_slots_base[];
extern UpdateObject *whip_piece_mobys_00356C98a[2];
__asm__(".extern D_L01_001E1A20_00356C98a, 16");
extern s32 whip_swing_sound_cooldown;
extern f32 whip_light_pulse_angle;
extern UpdateLight light_slots[];
extern s32 D_L01_001DD680_sda;
extern s32 D_L01_001DD65C_sda;
extern s32 D_L01_001DD660_sda;
extern s32 D_L01_001DD664_sda;
__asm__(".extern D_L01_001DD680_sda, 4");
__asm__(".extern D_L01_001DD65C_sda, 4");
__asm__(".extern D_L01_001DD660_sda, 4");
__asm__(".extern D_L01_001DD664_sda, 4");

extern void moby_remove(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void copy_matrix_rows3(void *, void *);
extern void mat3_normalize_columns(void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void whip_rope_spawn(u8 *);
extern void whip_scorch_update(UpdateObject *);
extern s32 light_add(vu0_q *p, f32 x, f32 y, s32 color);
extern void light_remove(s32);
extern void help_show(s32, s32);
extern void sound_stop(s32);
extern s32 sound_slot_active_for_moby(UpdateObject *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick(s32 *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);

extern void whip_rope_ends(u8 *);
extern void whip_rope_lag(u8 *);
extern void whip_rope_hit(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);

extern void vec_scale(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void *whip_shock_wave_spawn(s32, vu0_q *, vu0_q *, f32, s32, s32);
extern void quantum_whip_wave_spawn(void *, void *, void *);
extern s32 level_custom_gravity;
extern s32 D_L01_001DD67C_sda;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} UpdateFx;
extern UpdateFx camera_transform;
__asm__(".extern D_L01_001DD67C_sda, 4");

extern u8 *hero_pad_l01;
extern s32 ammo_get(s32);
extern s32 hero_move_to_status(void);

extern void hero_change_state(s32, s32);
extern void whip_throw(void);
extern s32 pad_button_for(s32, s32);
extern s32 pad_pressed_within(s32, s32, s32 *, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern void approach_float(void *, f32, f32);
extern s32 whip_tip_link_moby;
extern UpdateObject *whip_piece_mobys_00356C98;
extern UpdateObject *whip_piece_mobys_00356C98g;
__asm__(".extern D_L01_001E1A20_00356C98g, 4");
extern s32 gravity_cylinder_mode;
extern s32 D_L01_001DD654_sda;
extern s32 D_L01_001DD658_sda;
extern f32 D_L01_001DD668_sda;
extern f32 D_L01_001DD66C_sda;
extern f32 D_L01_001DD670_sda;
extern f32 D_L01_001DD674_sda;
extern s32 D_L01_001DD678_sda;
__asm__(".extern D_L01_001DD654_sda, 4");
__asm__(".extern D_L01_001DD658_sda, 4");
__asm__(".extern D_L01_001DD668_sda, 4");
__asm__(".extern D_L01_001DD66C_sda, 4");
__asm__(".extern D_L01_001DD670_sda, 4");
__asm__(".extern D_L01_001DD674_sda, 4");
__asm__(".extern D_L01_001DD678_sda, 4");
typedef struct { u8 pad[0x4C]; s32 (*fn)(void); } Vt_00356C98;
extern Vt_00356C98 *class_vtable_get(s32, s32, s32);

/* Update of the Plasma Whip's moby. It sets the rope up on the first frame, plays the
   level-dependent sounds and light, starts attacks from the pad, spawns the cutting wave during
   combos, eases the rope's stretch and lag for the hero's state, and updates and colors the rope
   links. */
void plasma_whip_update(UpdateObject *self)
{
    UpdateVars *vars = self->vars;
    vu0_q m[4];
    struct WeaponRow *row;
    s32 level;
    s32 buttons;

    if (game_mode_current)
        return;
    level = weapon_table_l01[item_weapon_rows[0x7F]].level;
    if (hero_00356C98.pending) {
        moby_remove(hero_00356C98.pending);
        hero_00356C98.pending = 0;
    }
    if (hero_00356C98.f1228 != 0x7F)
        return;

    if (self->state == 0) {
        s32 i;
        f32 scale;
        self->opacity = 0xFF;
        scale = *(f32 *)(self->class_data + 0x24) * 0.3f;
        self->state = 1;
        self->flags |= 0x100;
        self->scale = scale;
        moby_joint_matrix(hero_00356C98.object, 0, m);
        *(vu0_q *)&self->position = m[3];
        copy_matrix_rows3(self->matrix, m);
        mat3_normalize_columns(self->matrix);
        refresh_moby_spatial_bounds_from_basis(self);
        whip_rope_spawn((u8 *)self);
        vars->handle = -1;
        whip_swing_sound_cooldown = 0;
        for (i = 24; i >= 0; i--)
            whip_scorch_marks.rows[i].f = 0;
        vars->count = (D_L01_001DD680_sda * 5 + 2) / 6;
    }
    whip_scorch_update(self);
    if (D_L01_001DD65C_sda == -1)
        D_L01_001DD65C_sda = light_add((vu0_q *)&self->position, 5.5f, 0.0f, 0x4080FF);
    if (!help_slots.h150 && !help_slots.h648 && level == 0
        && hero_00356C98.f16B0 == 0)
        help_show(0xB79, 0x1C);
    if (!help_slots.h150 && !help_slots.h648 && level == 0
        && hero_00356C98.f16B0 > 0)
        help_show(0xCDD, 0x86);

    if (whip_piece_mobys_00356C98a[1] && ((((u8 *)whip_piece_mobys_00356C98a[1])[0x34] ^ 1) & 1)) {
        if (vars->level != level) {
            s32 handle = vars->handle;
            if (handle != -1) {
                u8 *slot = sound_slots_base + handle * 128;
                if (*(UpdateObject **)(slot + 0xDC) == self && slot[0xD0])
                    sound_stop(handle);
            }
            vars->handle = -1;
        }
        if ((u32)level < 2) {
            D_L01_001DD660_sda = 0x2055FF;
            D_L01_001DD664_sda = 0x5585FF;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = moby_play_sound(0, 4, self);
        } else if ((u32)(level - 2) < 2) {
            D_L01_001DD660_sda = 0xFF5520;
            D_L01_001DD664_sda = 0xFF8555;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = moby_play_sound(3, 4, self);
        } else if (level >= 4) {
            D_L01_001DD660_sda = 0xFF5520;
            D_L01_001DD664_sda = 0xFF8555;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = moby_play_sound(3, 4, self);
        }
    }
    vars->level = level;

    if ((whip_piece_mobys_00356C98a[1] && (whip_piece_mobys_00356C98a[1]->flags & 1)) || hero_00356C98.busy) {
        s32 handle = vars->handle;
        if (handle != -1) {
            u8 *slot = sound_slots_base + handle * 128;
            if (*(UpdateObject **)(slot + 0xDC) == self && slot[0xD0])
                sound_stop(handle);
        }
        vars->handle = -1;
        if (D_L01_001DD65C_sda != -1) {
            light_remove(D_L01_001DD65C_sda);
            D_L01_001DD65C_sda = -1;
        }
    }

    timer_tick(&whip_swing_sound_cooldown);
    m[0] = *(vu0_q *)&self->position;
    if (D_L01_001DD65C_sda >= 0) {
        UpdateLight *light = &light_slots[D_L01_001DD65C_sda];
        f32 rate;
        f32 px, py, pz;
        f32 intensity;
        s32 color;
        px = ((f32 *)&m[0])[0];
        py = ((f32 *)&m[0])[1];
        pz = ((f32 *)&m[0])[2];
        light->x = px;
        light->y = py;
        light->z = pz;
        rate = rand_range(800.0f, 160.0f);
        whip_light_pulse_angle = angle_add(whip_light_pulse_angle, rate * 0.017453292f * 0.020000001f);
        intensity = fast_sin(whip_light_pulse_angle * 0.1f);
        light = &light_slots[D_L01_001DD65C_sda];
        light->radius = intensity * 0.5f + 0.5f + 3.5f;
        intensity = fast_sin(whip_light_pulse_angle);
        color = colour_lerp(D_L01_001DD660_sda, D_L01_001DD664_sda, intensity * 0.5f + 0.5f);
        light = &light_slots[D_L01_001DD65C_sda];
        light->red = (color & 255) * 0.0078125f;
        light->green = ((color >> 8) & 255) * 0.0078125f;
        light->blue = ((color >> 16) & 255) * 0.0078125f;
    }

    if (self->state == 0 || hero_00356C98.f1228 != 0x7F)
        return;

    if (hero_00356C98.state == 0x14 && hero_00356C98.animation == 2)
        D_L01_001DD67C_sda = 1;
    if (D_L01_001DD67C_sda) {
        if (hero_00356C98.state == 0x14 && hero_00356C98.animation == 0x11 && level >= 3) {
            m[1] = hero_00356C98.object->matrix[0];
            vec_scale(&m[1], &m[1], 0.75f);
            row = &weapon_table_l01[item_weapon_rows[0x7F]];
            whip_shock_wave_spawn((s32)self, (vu0_q *)&self->position, &m[1],
                            row->damage, 0x10000, 0);
            D_L01_001DD67C_sda = 0;
        }
        if (hero_00356C98.state == 0x14 && hero_00356C98.animation == 0x19) {
            camera_transform.f20 = 0.4f;
            camera_transform.f28 = 0x15;
            camera_transform.f2C = 0;
        }
        if (level >= 4 && !level_custom_gravity && hero_00356C98.state == 0x13) {
            s32 sequence = ((u8 *)hero_00356C98.object)[0x42];
            s32 spawn_wave = 0;
            f32 angle = 0.0f;
            if (sequence == 0x17) {
                spawn_wave = hero_00356C98.animation == 8;
            } else if (sequence == 0x18) {
                spawn_wave = hero_00356C98.animation == 8;
                angle = -0.34906584f;
            } else if (sequence == 0x19) {
                spawn_wave = hero_00356C98.animation == 0x19;
                angle = 0.17453292f;
            }
            if (spawn_wave) {
                m[1] = hero_00356C98.object->matrix[0];
                vec_rotate_axis(&m[1], &m[1], &hero_00356C98.object->matrix[2], angle);
                vec_add_ab((vu0_v4 *)&m[2], &hero_00356C98.position, (vu0_v4 *)&hero_00356C98.object->matrix[0]);
                quantum_whip_wave_spawn(self, &m[2], &m[1]);
            }
        }
    }

    if (vars->effect && (u32)(vars->effect->state - 10) >= 2) {
        hero_00356C98.b121C = 0;
        moby_remove(vars->effect);
        vars->effect = 0;
    }
    if ((*(s32 *)(hero_pad_l01 + 0x1A4) & hero_00356C98.mask)
        && self->state != 10 && self->state != 11 && !vars->effect
        && ammo_get(-1) && !hero_move_to_status()) {
        if (whip_piece_mobys_00356C98a[1] && ((((u8 *)whip_piece_mobys_00356C98a[1])[0x34] ^ 1) & 1)
            && !whip_swing_sound_cooldown && hero_00356C98.state != 0x13) {
            if ((u32)level < 2) {
                whip_swing_sound_cooldown = 0x15;
                moby_play_sound(1, 0, self);
            } else if ((u32)(level - 2) < 2) {
                whip_swing_sound_cooldown = 0x15;
                moby_play_sound(4, 0, self);
            } else if (level >= 4) {
                whip_swing_sound_cooldown = 0x15;
                moby_play_sound(4, 0, self);
            }
        }
        buttons = 0;
        if (hero_00356C98.f1224 == 2)
            buttons = hero_00356C98.mask;
        if (!hero_00356C98.b147C) {
            if (hero_00356C98.f25CC < 2 || (hero_00356C98.f25CC == 4 && hero_00356C98.b46C) || hero_00356C98.f25CC == 12) {
                s32 tmp[2];
                if (pad_pressed_within(buttons, 8, tmp, 0)) {
                    if (!pad_pressed_together(0x20, 0x80, 8, 4, 0) && hero_00356C98.tgt) {
                        if (hero_00356C98.f1228 == 0x7F) {
                            if (!hero_00356C98.b121A) {
                                if (!(*(s32 *)(hero_pad_l01 + 0x1A0) & pad_button_for(8, 0))
                                    && !((hero_00356C98.state == 1 || hero_00356C98.state == 0x1D || hero_00356C98.f16B0 == 2) && hero_00356C98.animation >= 0x12))
                                    hero_change_state(0x13, 1);
                                else if ((hero_00356C98.state == 1 || hero_00356C98.state == 0x1D || hero_00356C98.f16B0 == 2) && hero_00356C98.animation >= 0x12) {
                                    if (ammo_get(-1))
                                        whip_throw();
                                } else if (ammo_get(-1))
                                    hero_change_state(0x15, 1);
                            }
                        }
                    }
                }
            } else {
                s32 k;
                if ((hero_00356C98.state == 7 || hero_00356C98.state == 9 || hero_00356C98.state == 8 || hero_00356C98.state == 6
                     || (hero_00356C98.state == 0xE && 32.0f < hero_00356C98.fC18)
                     || (hero_00356C98.state == 0xB && (((k = hero_00356C98.f4A4) != 3 && 18.0f < hero_00356C98.fC18) || ((k = hero_00356C98.f4A4) == 3 && 20.0f < hero_00356C98.fC18)))
                     || hero_00356C98.state == 0x2C || hero_00356C98.state == 0x11)
                    && hero_00356C98.animation >= 9) {
                    s32 press_window = 0xC;
                    if (hero_00356C98.state == 0xB || hero_00356C98.state == 0xE)
                        press_window = 0xF;
                    if (pad_pressed_within(buttons, press_window, 0, 0)) {
                        if ((hero_00356C98.b46E == 0 ? 0.1f < hero_00356C98.f33C : 0.57f < hero_00356C98.f33C) || (hero_00356C98.state == 8 && 0.57f < hero_00356C98.f33C)) {
                            if (hero_00356C98.f69C == 0)
                                hero_change_state(0x14, 1);
                        } else
                            hero_change_state(0x13, 1);
                    }
                }
            }
        }
    }

    if (hero_00356C98.f1228 == 0x7F) {
        if ((*(s32 *)(hero_pad_l01 + 0x1A4) & hero_00356C98.mask) && !ammo_get(-1))
            moby_play_sound(0, 0, (void *)whip_tip_link_moby);
        if (hero_00356C98.f1228 == 0x7F) {
            if (!vars->effect) {
                *(vu0_q *)vars = ((vu0_q *)whip_piece_mobys_00356C98)[1];
                ((vu0_q *)whip_piece_mobys_00356C98)[1] = ((vu0_q *)hero_00356C98.tgt)[1];
                ((vu0_q *)whip_piece_mobys_00356C98)[12] = ((vu0_q *)hero_00356C98.tgt)[12];
                ((vu0_q *)whip_piece_mobys_00356C98)[13] = ((vu0_q *)hero_00356C98.tgt)[13];
                ((vu0_q *)whip_piece_mobys_00356C98)[14] = ((vu0_q *)hero_00356C98.tgt)[14];
                refresh_moby_spatial_bounds_from_basis(whip_piece_mobys_00356C98g);
            } else {
                *(vu0_q *)vars = ((vu0_q *)vars->effect)[1];
                ((vu0_q *)whip_piece_mobys_00356C98)[1] = ((vu0_q *)vars->effect)[1];
                ((vu0_q *)whip_piece_mobys_00356C98)[12] = ((vu0_q *)vars->effect)[12];
                ((vu0_q *)whip_piece_mobys_00356C98)[13] = ((vu0_q *)vars->effect)[13];
                ((vu0_q *)whip_piece_mobys_00356C98)[14] = ((vu0_q *)vars->effect)[14];
                refresh_moby_spatial_bounds_from_basis(whip_piece_mobys_00356C98g);
            }
        }
    }

    if (hero_00356C98.state == 0x13) {
        Vt_00356C98 *vt = class_vtable_get(0x19E1, 1, 0x6C);
        s32 v = 0;
        if (vt)
            v = vt->fn();
        if (level_custom_gravity || gravity_cylinder_mode || hero_00356C98.h368) {
            if ((D_L01_001DD678_sda * 5 + 2) / 6 < hero_00356C98.animation) {
                vars->stretch = D_L01_001DD668_sda;
                vars->lag_turn = D_L01_001DD66C_sda;
            } else {
                vars->stretch = D_L01_001DD670_sda;
                vars->lag_turn = D_L01_001DD674_sda;
            }
        } else if (!v) {
            hero_00356C98.fC00 = 1.1f;
            if (hero_00356C98.animation >= 6) {
                if (((u8 *)hero_00356C98.object)[0x42] == 0x19) {
                    approach_float(&vars->stretch, 0.6f, 0.24000001f);
                    approach_float(&vars->lag_turn, 0.8f, 0.18f);
                } else {
                    if (D_L01_001DD658_sda)
                        approach_float(&vars->stretch, 0.9f, 0.24000001f);
                    approach_float(&vars->lag_turn, 0.9f, 0.18f);
                }
            } else {
                if (D_L01_001DD658_sda)
                    vars->stretch = 0.25f;
                vars->lag_turn = 0.5f;
            }
        } else {
            hero_00356C98.fC00 = 1.1f;
            if (hero_00356C98.animation >= 0xD) {
                if (D_L01_001DD658_sda)
                    approach_float(&vars->stretch, 0.9f, 0.24000001f);
                if (hero_00356C98.fC0C)
                    vars->lag_turn = 0.4f;
                else
                    vars->lag_turn = 0.9f;
                if (((u8 *)hero_00356C98.object)[0x42] == 0x19) {
                    approach_float(&vars->stretch, 0.3f, 0.22000001f);
                    approach_float(&vars->lag_turn, 0.5f, 0.18f);
                }
            } else {
                if (D_L01_001DD658_sda)
                    approach_float(&vars->stretch, 0.25f, 0.120000005f);
                approach_float(&vars->lag_turn, 0.5f, 0.040000003f);
            }
        }
    } else if (hero_00356C98.state == 0x14 && hero_00356C98.animation >= 6) {
        Vt_00356C98 *vt = class_vtable_get(0x19E1, 1, 0x6C);
        s32 v = 0;
        if (vt)
            v = vt->fn();
        if (!v) {
            if (hero_00356C98.animation >= 0x12) {
                if (D_L01_001DD658_sda)
                    vars->stretch = 0.8f;
                vars->lag_turn = 0.8f;
            } else {
                if (D_L01_001DD658_sda)
                    approach_float(&vars->stretch, 0.7f, 0.120000005f);
                approach_float(&vars->lag_turn, 0.7f, 0.040000003f);
            }
        } else {
            if (hero_00356C98.animation >= 0x12) {
                if (D_L01_001DD658_sda)
                    vars->stretch = 0.7f;
                vars->lag_turn = 0.7f;
            } else {
                if (D_L01_001DD658_sda)
                    approach_float(&vars->stretch, 0.5f, 0.120000005f);
                approach_float(&vars->lag_turn, 0.5f, 0.040000003f);
            }
        }
    } else {
        if (hero_00356C98.tgt && vars->effect) {
            approach_float(&vars->lag_turn, 0.9f, 0.040000003f);
            approach_float(&vars->stretch, 0.5f, 0.040000003f);
        } else {
            vars->stretch = *(f32 *)&D_L01_001DD654_sda;
            vars->lag_turn = 0.0f;
        }
    }

    if (whip_piece_mobys_00356C98a[1]) {
        UpdateObject **tab = &whip_piece_mobys_00356C98 + 1;
        s32 i;
        whip_rope_ends((u8 *)self);
        whip_rope_lag((u8 *)self);
        whip_rope_hit((u8 *)self);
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
/* localdecomp:end func_L01_00356C98 */

/* localdecomp:start func_L01_00357E70 */
typedef struct {
    u8 pad0[0x23];
    u8 b23;
    u8 pad24[0x34 - 0x24];
    u16 h34;
} WhipRopeLink;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0xF0 - 2];
} WhipWeaponRow;
extern void moby_set_colour(u8 *, s32, s32, s32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern WhipRopeLink *whip_piece_mobys_00357E70[2];
extern WhipRopeLink *whip_piece_mobys_00357E70g;
__asm__(".extern D_L01_001E1A20_00357E70g, 4");
extern vu0_v4 whip_link_end_points_00357E70[];
extern u8 weapon_table_l01_00357E70[];
extern u8 item_weapon_rows[];
extern f32 whip_rest_stretch;
__asm__(".extern D_L01_001DD654, 4");

/* Spawns the nine links of the whip rope (class 0x183A, the tip 0x183C), attaches each to the
   previous one, colors them by weapon level and stores the initial rope end points. */
void whip_rope_spawn(u8 *moby) {
    vu0_v4 tip;
    vu0_v4 matrix[4];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 id;
    WhipRopeLink **link_slot;
    WhipWeaponRow *row;

    whip_piece_mobys_00357E70g = (WhipRopeLink *)moby;
    moby_set_colour(moby, 0x40, 0x10, 0x80);
    link_slot = &whip_piece_mobys_00357E70[1];
    for (i = 1; i < 10; i++) {
        if (i < 9) {
            whip_piece_mobys_00357E70[i] = (WhipRopeLink *)moby_spawn(0x183A, 0x80);
        } else {
            whip_piece_mobys_00357E70[i] = (WhipRopeLink *)moby_spawn(0x183C, 0x80);
        }
        moby_follow_parent(whip_piece_mobys_00357E70[i], moby);
        row = (WhipWeaponRow *)(weapon_table_l01_00357E70 + item_weapon_rows[0x7F] * 0xF0);
        if (row->b1 < 4) {
            whip_piece_mobys_00357E70[i]->h34 |= 0x200;
        }
        whip_piece_mobys_00357E70[i]->b23 = 0x3C;
        if (((WhipWeaponRow *)(weapon_table_l01_00357E70 + item_weapon_rows[0x7F] * 0xF0))->b1 == 0) {
            moby_set_colour((u8 *)whip_piece_mobys_00357E70[i], 0xBF, 0x40, 0x20);
        } else if (((WhipWeaponRow *)(weapon_table_l01_00357E70 + item_weapon_rows[0x7F] * 0xF0))->b1 == 1) {
            moby_set_colour((u8 *)whip_piece_mobys_00357E70[i], 0x20, 0x40, 0xBF);
        }
        moby_set_colour((u8 *)link_slot[0], 0xBF, 0x40, 0x20);
        *(f32 *)((u8 *)link_slot[0] + 0x2C) = *(f32 *)(*(u8 **)((u8 *)link_slot[0] + 0x24) + 0x24) * 0.2f;
        moby_attach_to_joint(link_slot[-1], link_slot[0], 0, 0);
        moby_joint_matrix(link_slot[-1], 0, matrix);
        link_slot++;
        vec_set_length(&tip, matrix, 0.1f);
        vec_add_ab(&whip_link_end_points_00357E70[i], &tip, &matrix[3]);
    }
    moby_point_position(whip_piece_mobys_00357E70[0], 0, &tip);
    *(vu0_q *)pvars = *(vu0_q *)&tip;
    *(f32 *)(pvars + 0x14) = whip_rest_stretch;
}
/* localdecomp:end func_L01_00357E70 */

/* localdecomp:start func_L01_00358090 */
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern void *whip_piece_mobys_00358090[2];
extern vu0_v4 whip_link_end_points_00358090[];
extern vu0_v4 D_L01_002843C0_00358090[];
extern f32 whip_link_place_threshold;
__asm__(".extern D_L01_001DD650, 4");
extern f32 whip_lag_base_turn;
__asm__(".extern D_L01_001DD684, 4");

/* Makes the rope lag: once the stretch is at least `whip_link_place_threshold`, turns each stored link end
   part of the way from its old direction towards the new one; below that, the ends follow the
   new positions directly. */
void whip_rope_lag(u8 *moby) {
    vu0_v4 base;
    vu0_v4 old_offset;
    vu0_v4 new_offset;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    vu0_v4 *lagged_ends = whip_link_end_points_00358090;
    vu0_v4 *target_ends = D_L01_002843C0_00358090;
    for (i = 1; i < 10; i++) {
        if (*(f32 *)(pvars + 0x14) >= whip_link_place_threshold) {
            moby_point_position(whip_piece_mobys_00358090[i - 1], 0, &base);
            vec_sub_ba(&old_offset, &lagged_ends[i], &base);
            vec_sub_ab(&new_offset, &target_ends[i], &base);
            vec_set_length(&new_offset, &new_offset, *(f32 *)(pvars + 0x14));
            vec_set_length(&old_offset, &old_offset, *(f32 *)(pvars + 0x14));
            if (old_offset.z == 0.0f && old_offset.x == 0.0f && old_offset.y == 0.0f) {
                old_offset = new_offset;
            }
            dir_turn_towards(&new_offset, &old_offset, &new_offset, 0, whip_lag_base_turn + *(f32 *)(pvars + 0x1C));
            vec_add_ab(&lagged_ends[i], &base, &new_offset);
            if (hero_ground_carry_check()) {
                vec_copy_unless_flag(&lagged_ends[i], &lagged_ends[i]);
            }
        } else {
            lagged_ends[i] = target_ends[i];
            if (hero_ground_carry_check()) {
                vec_copy_unless_flag(&lagged_ends[i], &lagged_ends[i]);
            }
        }
    }
}
/* localdecomp:end func_L01_00358090 */

/* localdecomp:start func_L01_00358238 */
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void *whip_piece_mobys_00358238[2];
extern vu0_v4 D_L01_002843C0_00358238[];
extern vu0_v4 whip_link_end_points_00358238[];

/* Computes where each link's end should be: its joint 0 plus the rope stretch along the link's x
   axis, kept at least 0.15 above the ground. */
void whip_rope_ends(u8 *moby) {
    vu0_v4 v;
    vu0_v4 matrix[4];
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    vu0_v4 *ends = D_L01_002843C0_00358238;
    vu0_v4 *previous_ends = whip_link_end_points_00358238;
    void **links = whip_piece_mobys_00358238;
    vu0_v4 *end;
    for (i = 0; i < 9; i++) {
        f32 floor_z;
        moby_joint_matrix(links[i], 0, matrix);
        vec_set_length(&v, matrix, *(f32 *)(pvars + 0x14));
        end = &ends[i + 1];
        vec_add_ab(end, &v, &matrix[3]);
        floor_z = raycast_down_height_front(&previous_ends[i + 1], 2, 0, 0.5f) + 0.15f;
        if (end->z < floor_z) end->z = floor_z;
    }
}
/* localdecomp:end func_L01_00358238 */

/* localdecomp:start func_L01_00358338 */
typedef int Q_358338 __attribute__((mode(TI)));
typedef union { f32 f[4]; Q_358338 q; } WhipLinkVector;
typedef union { u8 b[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; f32 f[0x980]; void *p[0x980]; Q_358338 q[0x260]; } WhipLinkMoby;
typedef union { WhipLinkVector v[5]; u8 b[0x50]; } WhipJointFrame;
extern WhipLinkMoby hero;
extern s32 level_custom_gravity_00358338;
extern s32 gravity_cylinder_mode_00358338;
extern s32 game_mode_current_00358338;
extern s32 whip_hide_delay_frames;
extern WhipLinkMoby *whip_piece_mobys;
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_anim_advance(void *);
extern void moby_update_bounds(void *);
extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern s32 ammo_get(s32);
extern s32 timer_tick(s32 *);

/* Places a rope link at target, at the previous link's joint, turning it to point away from that
   joint (or along a gravity-relative basis in some modes), and shows or hides it according to
   the hero's and whip's state. */
void whip_link_place(WhipLinkMoby *previous_link, WhipLinkMoby *link, s32 joint, WhipLinkVector *target, s32 link_number, WhipLinkMoby *whip) {
    WhipLinkVector newpos;
    WhipJointFrame previous_joint;
    WhipLinkVector up, side, dir;
    WhipLinkMoby *pvars;
    f32 yaw, angle, weight;
    newpos.q = target->q;
    pvars = whip->p[0x68/4];
    moby_joint_matrix(previous_link, joint, &previous_joint);
    previous_joint.v[4].q = link->q[1];
    link->q[1] = newpos.q;
    moby_anim_advance(link);
    if (!(link->uh[0x34/2] & 4)) moby_update_bounds(link);
    if (level_custom_gravity_00358338 || gravity_cylinder_mode_00358338 || hero.h[0x368/2]) {
        gravity_up(&link->q[1], &up);
        vec_sub_ba(&dir, &link->q[1], &previous_joint.v[3]);
        vec_set_length(&dir, &dir, 1.0f);
        vec3_cross(&side, &dir, &up);
        vec_set_length(&side, &side, 1.0f);
        vec3_cross(&up, &side, &dir);
        vec_set_length(&up, &up, 1.0f);
        link->q[0xC0/16] = dir.q;
        link->q[0xD0/16] = side.q;
        link->q[0xE0/16] = up.q;
    } else {
        yaw = angle_add(fast_atan2(previous_joint.v[3].f[0] - link->f[0x10/4], previous_joint.v[3].f[1] - link->f[0x14/4]), 3.1415927f);
        if (hero.i[0x25C4/4] == 19) {
            /* Integer division, so this is 2 for link 1, 1 for link 2 and 0 beyond. */
            weight = 2 / link_number;
            vec_sub_ab(&up, &whip_piece_mobys->q[1], &pvars->q[0]);
            angle = fast_atan2(up.f[0], up.f[1]);
            if (link_number < 5) angle *= weight * 2.0f;
            else if (link_number > 5) angle = 0.0f;
            yaw = angle_add(angle, yaw);
        }
        link->f[0xF8/4] = yaw;
        link->f[0xF4/4] = fast_atan2(vec_distance_xy(&link->q[1], &previous_joint.v[3]), previous_joint.v[3].f[2] - link->f[0x18/4]);
        if (hero.i[0x25C4/4] == 19) link->i[0xF4/4] = 0;
        link->f[0xF0/4] = 1.5707964f;
        if (hero.i[0x25C4/4] == 19) link->i[0xF0/4] = 0;
        mat3_from_euler_vu0(&link->q[0xC0/16], &link->f[0xF0/4]);
    }
    refresh_moby_spatial_bounds_from_basis(link);
    if ((previous_link && (previous_link->uh[0x34/2] & 1)) || hero.b[0x25ED] || hero.i[0x25C4/4] == 29 || hero.i[0x16B0/4] == 2 || game_mode_current_00358338 || hero.i[0x25C4/4] == 116) {
        link->uh[0x34/2] |= 0x41;
    } else if (ammo_get(-1)) {
        link->uh[0x34/2] &= 0xFFBE;
    }
    if ((hero.i[0x16B0/4] || hero.i[0x25C4/4] == 29) && pvars->i[0x20/4]) link->uh[0x34/2] &= 0xFFBE;
    if (!ammo_get(-1) && !pvars->i[0x20/4]) {
        if (timer_tick(&pvars->i[0x30/4])) link->uh[0x34/2] |= 0x41;
    } else pvars->i[0x30/4] = (whip_hide_delay_frames * 5 + 2) / 6;
    link->uh[0x34/2] |= 6;
}
/* localdecomp:end func_L01_00358338 */
