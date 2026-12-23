#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapon.h"

/* NTSC-U counterpart of func_L01_00356C98. The swing and effect timers use 60 Hz frames.
 * The short caller suffix on the weapon table preserves the compiler's
 * order for the two saved addresses. The callee `hero_change_state_us` has
 * different catalogue entries in some levels. */
/* localdecomp:start func_L01_00356110 */
typedef struct {
    vu0_q saved;
    u8 pad10[4];
    f32 f14;
    u8 pad18[4];
    f32 f1C;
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

extern s32 game_mode_current_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow D_L01_002C5640_356110[];
extern UpdateHero hero_us;
typedef struct {
    u8 pad0[0x150];
    u16 h150;
    u8 pad152[0x648 - 0x152];
    u16 h648;
} UpdatePad;
extern UpdatePad help_slots_us;
typedef struct { u8 pad0[0x514]; struct { s32 f; u8 pad[0x52C]; } rows[25]; } UpdateTab;
extern UpdateTab whip_scorch_marks_us;
extern u8 sound_slots_base_us[];
extern UpdateObject *D_L01_001E1AA0_00356110a[2];
__asm__(".extern D_L01_001E1AA0_00356110a, 16");
extern s32 whip_swing_sound_cooldown_us;
extern f32 whip_light_pulse_angle_us;
extern UpdateLight light_slots_us[];
extern s32 whip_link_hide_delay_us;
extern s32 D_L01_001DD69C_00356110;
extern s32 D_L01_001DD6A0_00356110;
extern s32 D_L01_001DD6A4_00356110;
__asm__(".extern D_L01_001DD6C0, 4");
__asm__(".extern D_L01_001DD69C_00356110, 4");
__asm__(".extern D_L01_001DD6A0_00356110, 4");
__asm__(".extern D_L01_001DD6A4_00356110, 4");

extern void func_003BD360(void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_00388E58(void *, void *);
extern void mat3_normalize_columns(void *);
extern void func_003C2868(void *);
extern void whip_rope_spawn(u8 *);
extern void whip_scorch_update_us(UpdateObject *);
extern s32 light_add(vu0_q *p, f32 x, f32 y, s32 color);
extern void light_remove(s32);
extern void help_show(s32, s32);
extern void func_0039FB08(s32);
extern s32 sound_slot_active_for_moby(UpdateObject *, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 func_00388398(s32 *);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);

extern void whip_rope_ends(u8 *);
extern void whip_rope_lag(u8 *);
extern void whip_rope_hit_us(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);

extern void func_003886E8(void *, void *, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void *whip_shock_wave_spawn(s32, vu0_q *, vu0_q *, f32, s32, s32);
extern void quantum_whip_wave_spawn_us(void *, void *, void *);
extern s32 level_custom_gravity_us;
extern s32 whip_shock_wave_pending_us;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
} UpdateFx;
extern UpdateFx camera_transform_us;
__asm__(".extern D_L01_001DD6BC, 4");

extern u8 *hero_pad_us;
extern s32 ammo_get(s32);
extern s32 hero_move_to_status(void);

extern void func_L01_004FC518_00356110(s32, s32);
extern void whip_throw_us(void);
extern s32 func_0039E928(s32, s32);
extern s32 pad_pressed_within(s32, s32, s32 *, s32);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern void func_003BEBF8(void *, f32, f32);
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
typedef struct { u8 pad[0x4C]; s32 (*fn)(void); } ClassInterfaceWhipUs;
extern ClassInterfaceWhipUs *class_vtable_get(s32, s32, s32);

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
        func_003BD360(hero_us.pending);
        hero_us.pending = 0;
    }
    if (hero_us.f1228 != 0x7F)
        return;

    if (self->state == 0) {
        s32 i;
        f32 scale;
        self->opacity = 0xFF;
        scale = *(f32 *)(self->class_data + 0x24) * 0.3f;
        self->state = 1;
        self->flags |= 0x100;
        self->scale = scale;
        func_003BD9A0(hero_us.object, 0, m);
        *(vu0_q *)&self->position = m[3];
        func_00388E58(self->matrix, m);
        mat3_normalize_columns(self->matrix);
        func_003C2868(self);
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
    if (!help_slots_us.h150 && !help_slots_us.h648 && level == 0
        && hero_us.f16B0 == 0)
        help_show(0xB79, 0x1C);
    if (!help_slots_us.h150 && !help_slots_us.h648 && level == 0
        && hero_us.f16B0 > 0)
        help_show(0xCDD, 0x86);

    if (D_L01_001E1AA0_00356110a[1] && ((((u8 *)D_L01_001E1AA0_00356110a[1])[0x34] ^ 1) & 1)) {
        if (vars->level != level) {
            s32 handle = vars->handle;
            if (handle != -1) {
                u8 *slot = sound_slots_base_us + handle * 128;
                if (*(UpdateObject **)(slot + 0xDC) == self && slot[0xD0])
                    func_0039FB08(handle);
            }
            vars->handle = -1;
        }
        if ((u32)level < 2) {
            D_L01_001DD6A0_00356110 = 0x2055FF;
            D_L01_001DD6A4_00356110 = 0x5585FF;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = func_0039FE80(0, 4, self);
        } else if ((u32)(level - 2) < 2) {
            D_L01_001DD6A0_00356110 = 0xFF5520;
            D_L01_001DD6A4_00356110 = 0xFF8555;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = func_0039FE80(3, 4, self);
        } else if (level >= 4) {
            D_L01_001DD6A0_00356110 = 0xFF5520;
            D_L01_001DD6A4_00356110 = 0xFF8555;
            if (!sound_slot_active_for_moby(self, vars->handle))
                vars->handle = func_0039FE80(3, 4, self);
        }
    }
    vars->level = level;

    if ((D_L01_001E1AA0_00356110a[1] && (D_L01_001E1AA0_00356110a[1]->flags & 1)) || hero_us.busy) {
        s32 handle = vars->handle;
        if (handle != -1) {
            u8 *slot = sound_slots_base_us + handle * 128;
            if (*(UpdateObject **)(slot + 0xDC) == self && slot[0xD0])
                func_0039FB08(handle);
        }
        vars->handle = -1;
        if (D_L01_001DD69C_00356110 != -1) {
            light_remove(D_L01_001DD69C_00356110);
            D_L01_001DD69C_00356110 = -1;
        }
    }

    func_00388398(&whip_swing_sound_cooldown_us);
    m[0] = *(vu0_q *)&self->position;
    if (D_L01_001DD69C_00356110 >= 0) {
        UpdateLight *light = &light_slots_us[D_L01_001DD69C_00356110];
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
        rate = func_0037E250(800.0f, 160.0f);
        whip_light_pulse_angle_us = func_00389380(whip_light_pulse_angle_us, rate * 0.017453292f * 0.0166666675f);
        intensity = func_00388978(whip_light_pulse_angle_us * 0.1f);
        light = &light_slots_us[D_L01_001DD69C_00356110];
        light->radius = intensity * 0.5f + 0.5f + 3.5f;
        intensity = func_00388978(whip_light_pulse_angle_us);
        color = func_003894A0(D_L01_001DD6A0_00356110, D_L01_001DD6A4_00356110, intensity * 0.5f + 0.5f);
        light = &light_slots_us[D_L01_001DD69C_00356110];
        light->red = (color & 255) * 0.0078125f;
        light->green = ((color >> 8) & 255) * 0.0078125f;
        light->blue = ((color >> 16) & 255) * 0.0078125f;
    }

    if (self->state == 0 || hero_us.f1228 != 0x7F)
        return;

    if (hero_us.state == 0x14 && hero_us.animation == 3)
        whip_shock_wave_pending_us = 1;
    if (whip_shock_wave_pending_us) {
        if (hero_us.state == 0x14 && hero_us.animation == 20 && level >= 3) {
            m[1] = hero_us.object->matrix[0];
            func_003886E8(&m[1], &m[1], 0.75f);
            row = &D_L01_002C5640_356110[item_weapon_rows_us[0x7F]];
            whip_shock_wave_spawn((s32)self, (vu0_q *)&self->position, &m[1],
                            row->damage, 0x10000, 0);
            whip_shock_wave_pending_us = 0;
        }
        if (hero_us.state == 0x14 && hero_us.animation == 30) {
            camera_transform_us.f20 = 0.4f;
            camera_transform_us.f28 = 25;
            camera_transform_us.f2C = 0;
        }
        if (level >= 4 && !level_custom_gravity_us && hero_us.state == 0x13) {
            s32 swing = ((u8 *)hero_us.object)[0x42];
            s32 spawn = 0;
            f32 angle = 0.0f;
            if (swing == 0x17) {
                spawn = hero_us.animation == 10;
            } else if (swing == 0x18) {
                spawn = hero_us.animation == 10;
                angle = -0.34906584f;
            } else if (swing == 0x19) {
                spawn = hero_us.animation == 30;
                angle = 0.17453292f;
            }
            if (spawn) {
                m[1] = hero_us.object->matrix[0];
                func_00389158(&m[1], &m[1], &hero_us.object->matrix[2], angle);
                vec_add_ab((vu0_v4 *)&m[2], &hero_us.position, (vu0_v4 *)&hero_us.object->matrix[0]);
                quantum_whip_wave_spawn_us(self, &m[2], &m[1]);
            }
        }
    }

    if (vars->effect && (u32)(vars->effect->state - 10) >= 2) {
        hero_us.b121C = 0;
        func_003BD360(vars->effect);
        vars->effect = 0;
    }
    if ((*(s32 *)(hero_pad_us + 0x1A4) & hero_us.mask)
        && self->state != 10 && self->state != 11 && !vars->effect
        && ammo_get(-1) && !hero_move_to_status()) {
        if (D_L01_001E1AA0_00356110a[1] && ((((u8 *)D_L01_001E1AA0_00356110a[1])[0x34] ^ 1) & 1)
            && !whip_swing_sound_cooldown_us && hero_us.state != 0x13) {
            if ((u32)level < 2) {
                whip_swing_sound_cooldown_us = 25;
                func_0039FE80(1, 0, self);
            } else if ((u32)(level - 2) < 2) {
                whip_swing_sound_cooldown_us = 25;
                func_0039FE80(4, 0, self);
            } else if (level >= 4) {
                whip_swing_sound_cooldown_us = 25;
                func_0039FE80(4, 0, self);
            }
        }
        t = 0;
        if (hero_us.f1224 == 2)
            t = hero_us.mask;
        if (!hero_us.b147C) {
            if (hero_us.f25CC < 2 || (hero_us.f25CC == 4 && hero_us.b46C) || hero_us.f25CC == 12) {
                s32 tmp[2];
                if (pad_pressed_within(t, 10, tmp, 0)) {
                    if (!pad_pressed_together(0x20, 0x80, 10, 5, 0) && hero_us.tgt) {
                        if (hero_us.f1228 == 0x7F) {
                            if (!hero_us.b121A) {
                                if (!(*(s32 *)(hero_pad_us + 0x1A0) & func_0039E928(8, 0))
                                    && !((hero_us.state == 1 || hero_us.state == 0x1D || hero_us.f16B0 == 2) && hero_us.animation >= 21))
                                    func_L01_004FC518_00356110(0x13, 1);
                                else if ((hero_us.state == 1 || hero_us.state == 0x1D || hero_us.f16B0 == 2) && hero_us.animation >= 21) {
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
                     || (hero_us.state == 0xE && 32.0f < hero_us.fC18)
                     || (hero_us.state == 0xB && (((k = hero_us.f4A4) != 3 && 18.0f < hero_us.fC18) || ((k = hero_us.f4A4) == 3 && 20.0f < hero_us.fC18)))
                     || hero_us.state == 0x2C || hero_us.state == 0x11)
                    && hero_us.animation >= 11) {
                    s32 a5 = 14;
                    if (hero_us.state == 0xB || hero_us.state == 0xE)
                        a5 = 18;
                    if (pad_pressed_within(t, a5, 0, 0)) {
                        if ((hero_us.b46E == 0 ? 0.1f < hero_us.f33C : 0.57f < hero_us.f33C) || (hero_us.state == 8 && 0.57f < hero_us.f33C)) {
                            if (hero_us.f69C == 0)
                                func_L01_004FC518_00356110(0x14, 1);
                        } else
                            func_L01_004FC518_00356110(0x13, 1);
                    }
                }
            }
        }
    }

    if (hero_us.f1228 == 0x7F) {
        if ((*(s32 *)(hero_pad_us + 0x1A4) & hero_us.mask) && !ammo_get(-1))
            func_0039FE80(0, 0, (void *)whip_tip_link_moby_us);
        if (hero_us.f1228 == 0x7F) {
            if (!vars->effect) {
                *(vu0_q *)vars = ((vu0_q *)D_L01_001E1AA0_00356110)[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[1] = ((vu0_q *)hero_us.tgt)[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[12] = ((vu0_q *)hero_us.tgt)[12];
                ((vu0_q *)D_L01_001E1AA0_00356110)[13] = ((vu0_q *)hero_us.tgt)[13];
                ((vu0_q *)D_L01_001E1AA0_00356110)[14] = ((vu0_q *)hero_us.tgt)[14];
                func_003C2868(D_L01_001E1AA0_00356110g);
            } else {
                *(vu0_q *)vars = ((vu0_q *)vars->effect)[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[1] = ((vu0_q *)vars->effect)[1];
                ((vu0_q *)D_L01_001E1AA0_00356110)[12] = ((vu0_q *)vars->effect)[12];
                ((vu0_q *)D_L01_001E1AA0_00356110)[13] = ((vu0_q *)vars->effect)[13];
                ((vu0_q *)D_L01_001E1AA0_00356110)[14] = ((vu0_q *)vars->effect)[14];
                func_003C2868(D_L01_001E1AA0_00356110g);
            }
        }
    }

    if (hero_us.state == 0x13) {
        ClassInterfaceWhipUs *vt = class_vtable_get(0x19E1, 1, 0x6C);
        s32 v = 0;
        if (vt)
            v = vt->fn();
        if (level_custom_gravity_us || gravity_cylinder_mode || hero_us.h368) {
            if (whip_gravity_switch_frame_us < hero_us.animation) {
                vars->f14 = D_L01_001DD6A8_00356110;
                vars->f1C = whip_gravity_lag_turn_late_us;
            } else {
                vars->f14 = whip_gravity_stretch_early_us;
                vars->f1C = whip_gravity_lag_turn_early_us;
            }
        } else if (!v) {
            hero_us.fC00 = 1.1f;
            if (hero_us.animation >= 7) {
                if (((u8 *)hero_us.object)[0x42] == 0x19) {
                    func_003BEBF8(&vars->f14, 0.6f, 0.200000018f);
                    func_003BEBF8(&vars->f1C, 0.8f, 0.150000006f);
                } else {
                    if (D_L01_001DD698_00356110)
                        func_003BEBF8(&vars->f14, 0.9f, 0.200000018f);
                    func_003BEBF8(&vars->f1C, 0.9f, 0.150000006f);
                }
            } else {
                if (D_L01_001DD698_00356110)
                    vars->f14 = 0.25f;
                vars->f1C = 0.5f;
            }
        } else {
            hero_us.fC00 = 1.1f;
            if (hero_us.animation >= 15) {
                if (D_L01_001DD698_00356110)
                    func_003BEBF8(&vars->f14, 0.9f, 0.200000018f);
                if (hero_us.fC0C)
                    vars->f1C = 0.4f;
                else
                    vars->f1C = 0.9f;
                if (((u8 *)hero_us.object)[0x42] == 0x19) {
                    func_003BEBF8(&vars->f14, 0.3f, 0.183333337f);
                    func_003BEBF8(&vars->f1C, 0.5f, 0.150000006f);
                }
            } else {
                if (D_L01_001DD698_00356110)
                    func_003BEBF8(&vars->f14, 0.25f, 0.100000009f);
                func_003BEBF8(&vars->f1C, 0.5f, 0.0333333351f);
            }
        }
    } else if (hero_us.state == 0x14 && hero_us.animation >= 7) {
        ClassInterfaceWhipUs *vt = class_vtable_get(0x19E1, 1, 0x6C);
        s32 v = 0;
        if (vt)
            v = vt->fn();
        if (!v) {
            if (hero_us.animation >= 21) {
                if (D_L01_001DD698_00356110)
                    vars->f14 = 0.8f;
                vars->f1C = 0.8f;
            } else {
                if (D_L01_001DD698_00356110)
                    func_003BEBF8(&vars->f14, 0.7f, 0.100000009f);
                func_003BEBF8(&vars->f1C, 0.7f, 0.0333333351f);
            }
        } else {
            if (hero_us.animation >= 21) {
                if (D_L01_001DD698_00356110)
                    vars->f14 = 0.7f;
                vars->f1C = 0.7f;
            } else {
                if (D_L01_001DD698_00356110)
                    func_003BEBF8(&vars->f14, 0.5f, 0.100000009f);
                func_003BEBF8(&vars->f1C, 0.5f, 0.0333333351f);
            }
        }
    } else {
        if (hero_us.tgt && vars->effect) {
            func_003BEBF8(&vars->f1C, 0.9f, 0.0333333351f);
            func_003BEBF8(&vars->f14, 0.5f, 0.0333333351f);
        } else {
            vars->f14 = *(f32 *)&D_L01_001DD694_00356110;
            vars->f1C = 0.0f;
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
