#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0037EFC8 (src/levels/shared/L01_0037EFC8.c). */
#include "common.h"
/* localdecomp:start func_L01_0037DEB0 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_0037EFC8 __attribute__((mode(TI)));
typedef vu0_v4 V_0037EFC8;
typedef struct {
    V_0037EFC8 pos;            /* 0x00 */
    struct { u8 pad[0x20]; u8 state; } *target; /* 0x10 */
    f32 max;                   /* 0x14 */
    f32 left;                  /* 0x18 */
    s16 h1C;                   /* 0x1C */
    s16 h1E;                   /* 0x1E */
    u8 pad_20[0x44 - 0x20];
    s32 timer;                 /* 0x44 */
    f32 yaw;                   /* 0x48 */
    f32 pitch;                 /* 0x4C */
    u8 f50[4];                 /* 0x50 */
    f32 spin;                  /* 0x54 */
} Vars_0037EFC8;
typedef struct {
    u8 pad_0[0x10];
    V_0037EFC8 pos;            /* 0x10 */
    u8 state;                  /* 0x20 */
    u8 pad_21[0x68 - 0x21];
    Vars_0037EFC8 *vars;       /* 0x68 */
    u8 pad_6C[0x7C - 0x6C];
    s16 h7C;                   /* 0x7C */
    u8 pad_7E[0xC0 - 0x7E];
    V_0037EFC8 vC0;            /* 0xC0 */
    V_0037EFC8 dir;            /* 0xD0 */
} QwackMoby;
typedef struct {
    u8 pad_0[0x6C0];
    V_0037EFC8 v6C0;
    u8 pad_6D0[0x1210 - 0x6D0];
    u32 buttons;               /* 0x1210 */
    u8 pad_1214[0x1224 - 0x1214];
    s32 w1224;                 /* 0x1224 */
    u8 pad_1228[0x16B0 - 0x1228];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    struct { u8 pad[0x34]; u16 flags; } *camera; /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[4];
    u32 w25CC;                 /* 0x25CC */
    u8 pad_25D0[0x25E9 - 0x25D0];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x2874 - 0x25EA];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 wait;                  /* 0x28BC */
} Hero_0037EFC8;
typedef struct {
    f32 f0, f4, f8, fC;
    V_0037EFC8 pos;
} QwackBeamLight;
typedef struct {
    u8 pad_0[0xD0];
    u8 bD0;
    u8 pad_D1[0xDC - 0xD1];
    QwackMoby *owner;
} Snd_0037EFC8;
extern Hero_0037EFC8 hero_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 game_camera_us[];
extern V_0037EFC8 D_L01_001E2A40_0037DEB0;
extern QwackBeamLight light_slots_us[];
extern u8 sound_slots_base_us[];
extern V_0037EFC8 D_L01_001DDBE0_0037DEB0 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDBE0_0037DEB0, 8");
__asm__(".extern D_L01_001DDBC8_0037DEB0, 4");
__asm__(".extern D_L01_001DDBFC_0037DEB0, 4");
__asm__(".extern D_L01_001DDBD0_0037DEB0, 4");
__asm__(".extern D_L01_001DDBCC_0037DEB0, 4");
__asm__(".extern D_L01_001DDBD8_0037DEB0, 4");
__asm__(".extern D_L01_001DDBF0_0037DEB0, 4");
extern s32 qwack_beam_needs_reset_us, qwack_beam_light_slot_us, qwack_beam_light_fade_frames_us, qwack_beam_sound_slot_us;
extern f32 D_L01_001DDBC8_0037DEB0, D_L01_001DDBD8_0037DEB0, D_L01_001DDBDC_0037DEB0, D_L01_001DDBFC_0037DEB0;
extern s32 D_L01_001DDBCC_0037DEB0, D_L01_001DDBD0_0037DEB0, D_L01_001DDBD4_0037DEB0, D_L01_001DDBF0_0037DEB0;
extern struct { u8 pad[0x1A0]; u32 mask; } *D_001D52FC_sda;

/* a held beam weapon's update (level-dependent tint, aim from the camera or the hero, lock-on via
   func_L01_0037D7D8_0037DEB0, the drain on the locked target and its kill, the beam light slot in `light_slots_us`) */
void qwack_update_us(QwackMoby *m) {
    extern void func_003883C8(void *);
    extern s32 func_00388398(void *);
    extern void func_003888C8(void *, void *, void *);
    extern void func_L01_004FC518_0037DEB0(s32, s32);
    extern void func_00388E58(void *, void *);
    extern void func_00388E78(void *, void *);
    extern void func_003888F0(void *, void *, void *);
    extern void func_003886E8(void *, void *, f32);
    extern void func_00388830(void *, void *, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_003887A0(void *);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern s32 func_L01_0037D7D8_0037DEB0(void *, void *, void *, void *);
    extern void target_mark_draw(void *, s32, s32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern void hero_fire_anim_us(s32);
    extern f32 *func_0037E0B8(s32);
    extern f32 func_003BEB48(f32, f32, f32);
    extern s32 colour_pulse_step(void *, s32, s32, f32);
    extern void screen_gauge_show(s32, s32, s32, s32, f32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void blitzer_duck_spawn_us(void *, void *);
    extern void qwack_duck_v4_spawn_us(void *);
    extern void qwack_duck_spawn_us(void *);
    extern void qwack_beam_update_us(void *);
    extern s32 light_add(void *, u32, f32, f32);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void func_0039FB08(s32);
    extern void hero_fire_stop(void);
    extern void light_remove(s32);
    V_0037EFC8 aim;
    V_0037EFC8 tmp[3];
    f32 mat[16] __attribute__((aligned(16)));
    Vars_0037EFC8 *vars;
    s32 holding;
    s32 active;
    s32 target;
    u32 level;
    u32 lv;
    f32 dist, ang, sc, x, y, z;
    f32 *rec;

    holding = 0;
    if (hero_us.w1224 == 3) {
        holding = 1;
    }
    vars = m->vars;
    if (m->state == 0) {
        m->state = 1;
        qwack_beam_sound_slot_us = qwack_beam_light_slot_us = -1;
        qwack_beam_light_fade_frames_us = 0;
    }
    level = (weapon_table_l01_us + item_weapon_rows_us[0x8F])->level;
    if (level == 3) {
        m->h7C = 7;
    }
    if (level == 2) {
        m->h7C = 3;
    } else if (level == 1) {
        m->h7C = 1;
    }
    func_003883C8(&vars->h1C);
    active = 1;
    if (hero_us.state == 0x1D) {
        if (func_00388398(&hero_us.wait) == 0) {
            active = 0;
        }
    } else {
        hero_us.wait = 0x28;
    }
    func_003888C8(vars, &D_L01_001DDBE0_0037DEB0, &m->vC0);
    vec_add_ab(&vars->pos, &vars->pos, &m->pos);
    if (hero_us.state == 1) {
        func_L01_004FC518_0037DEB0(0x1D, 1);
    }
    *(Q_0037EFC8 *)&aim = 0;
    if (hero_us.state == 0x1D && (hero_us.camera->flags & 1)) {
        func_00388E58(&tmp[0], game_camera_us);
        func_00388E78(mat, &tmp[0]);
        aim.z = 1.0f;
        func_003888F0(&aim, &aim, mat);
    } else if (hero_us.h2874 == 1) {
        func_003886E8(&aim, &m->dir, -1.0f);
    } else {
        aim.x = 1.0f;
        func_003888C8(&aim, &aim, &hero_us.v6C0);
    }
    vars->yaw = func_00388A28(aim.x, aim.y);
    vars->pitch = func_00388A28(func_003887A0(&aim), aim.z);
    *(Q_0037EFC8 *)&tmp[0] = *(Q_0037EFC8 *)&vars->pos;
    target = func_L01_0037D7D8_0037DEB0(m, &tmp[0], &vars->yaw, &vars->pitch);
    if (target != 0) {
        target_mark_draw(&tmp[0], target, 0);
        if (hero_us.state != 0x1D && hero_us.mode == 0) {
            dist = func_003887C8(&D_L01_001E2A40_0037DEB0, &tmp[0]) / 150.0f;
            ang = func_00389380(vars->spin, 0.034906585f);
            dist *= 0.65f;
            vars->spin = ang;
            reticle_marker_add(0, m, 0xFF0FFF0F, &tmp[0], 0x26, -1, 4, fabs_asm(0.9f - dist), -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (hero_us.w25CC < 2 && (D_001D52FC_sda->mask & hero_us.buttons) != 0 && active != 0) {
        if (hero_us.b25E9 == 0) {
            hero_fire_anim_us(-1);
        }
        if (vars->h1E == 0) {
            vars->h1E = 1;
        }
        if (vars->h1C == 0) {
            vars->h1C = 15;
        }
        func_00388398(&vars->timer);
        if (vars->target != 0) {
            if (vars->target->state == 0xFE) {
                vars->target = 0;
                vars->timer = 0;
            } else if (vars->target->state == 0xFD) {
                vars->target = 0;
                vars->timer = 0;
            }
        }
        if (target != 0 || vars->timer != 0) {
            if (target != 0) {
                rec = func_0037E0B8(target);
                if (target != (s32)vars->target && vars->timer == 0) {
                    vars->target = (void *)target;
                    vars->max = (f32)((s16 *)rec)[2];
                    vars->left = rec[0];
                    vars->timer = 30;
                    if (vars->max <= 1.0f) {
                        vars->left = 0.0f;
                    }
                }
            }
            D_L01_001DDBC8_0037DEB0 = (weapon_table_l01_us + item_weapon_rows_us[0x8F])->damage;
            vars->left = vars->left - D_L01_001DDBC8_0037DEB0 * 0.0166666675f;
            if (vars->left < 0.0f) {
                vars->left = 0.0f;
            }
            D_L01_001DDBFC_0037DEB0 = vars->left / vars->max;
        } else {
            D_L01_001DDBFC_0037DEB0 = 1.0f;
        }
        ang = func_003BEB48(D_L01_001DDBD8_0037DEB0, D_L01_001DDBDC_0037DEB0, D_L01_001DDBFC_0037DEB0);
        screen_gauge_show(1, colour_pulse_step(vars->f50, D_L01_001DDBD0_0037DEB0, D_L01_001DDBD4_0037DEB0, ang * 0.017453292f * 0.0166666675f), 0, 0, D_L01_001DDBFC_0037DEB0);
        if (vars->target != 0 && vars->left <= 0.0f) {
            func_0039FE80(1, 0, m);
            lv = (weapon_table_l01_us + item_weapon_rows_us[0x8F])->level;
            if (lv == 3) {
                qwack_duck_v4_spawn_us(vars->target);
            } else if (lv >= 4) {
                if (D_L01_001DDBF0_0037DEB0 != 0) {
                    blitzer_duck_spawn_us(vars->target, &m->pos);
                } else {
                    qwack_duck_v4_spawn_us(vars->target);
                }
            } else {
                qwack_duck_spawn_us(vars->target);
            }
            D_L01_001DDBCC_0037DEB0++;
            vars->target = 0;
        }
        qwack_beam_update_us(m);
        if (qwack_beam_light_slot_us == -1) {
            qwack_beam_light_slot_us = light_add(&m->pos, (weapon_table_l01_us + item_weapon_rows_us[0x8F])->level >= 4 ? 0x204080 : 0x804020, 7.5f, 0.0f);
        }
        if (qwack_beam_light_slot_us >= 0) {
            qwack_beam_light_fade_frames_us = 20;
            func_00388830(&tmp[0], &m->dir, -0.5f);
            vec_add_ab(&tmp[1], &vars->pos, &tmp[0]);
            light_slots_us[qwack_beam_light_slot_us].pos.x = tmp[1].x;
            light_slots_us[qwack_beam_light_slot_us].pos.y = tmp[1].y;
            light_slots_us[qwack_beam_light_slot_us].pos.z = tmp[1].z;
            light_slots_us[qwack_beam_light_slot_us].pos.w = 7.5f;
        }
        if (sound_slot_active_for_moby(m, qwack_beam_sound_slot_us) == 0) {
            qwack_beam_sound_slot_us = func_0039FE80(0, 4, m);
        }
    } else {
        vars->target = 0;
        vars->h1E = 0;
        vars->timer = 0;
        qwack_beam_needs_reset_us = 1;
        if (qwack_beam_light_slot_us >= 0) {
            func_00388830(&tmp[0], &m->dir, -0.5f);
            sc = (f32)qwack_beam_light_fade_frames_us * 0.05f;
            vec_add_ab(&tmp[1], &vars->pos, &tmp[0]);
            x = tmp[1].x;
            y = tmp[1].y;
            z = tmp[1].z;
            light_slots_us[qwack_beam_light_slot_us].f4 = sc;
            light_slots_us[qwack_beam_light_slot_us].pos.x = x;
            light_slots_us[qwack_beam_light_slot_us].pos.y = y;
            light_slots_us[qwack_beam_light_slot_us].pos.z = z;
            light_slots_us[qwack_beam_light_slot_us].pos.w = 7.5f;
            light_slots_us[qwack_beam_light_slot_us].f8 = sc * 0.25f;
            light_slots_us[qwack_beam_light_slot_us].f0 = sc;
            if (func_00388398(&qwack_beam_light_fade_frames_us) != 0) {
                light_remove(qwack_beam_light_slot_us);
                qwack_beam_light_slot_us = -1;
            }
            if (qwack_beam_light_slot_us >= 0 && qwack_beam_light_fade_frames_us == 0) {
                light_remove(qwack_beam_light_slot_us);
                qwack_beam_light_slot_us = -1;
            }
        }
        if (qwack_beam_sound_slot_us >= 0) {
            if (qwack_beam_sound_slot_us != -1 && ((Snd_0037EFC8 *)(sound_slots_base_us + qwack_beam_sound_slot_us * 128))->owner == m && ((Snd_0037EFC8 *)(sound_slots_base_us + qwack_beam_sound_slot_us * 128))->bD0 != 0) {
                func_0039FB08(qwack_beam_sound_slot_us);
            }
            qwack_beam_sound_slot_us = -1;
        }
        hero_fire_stop();
    }
    if (holding && qwack_beam_light_slot_us >= 0) {
        light_remove(qwack_beam_light_slot_us);
        qwack_beam_light_slot_us = -1;
    }
}
/* localdecomp:end func_L01_0037DEB0 */
