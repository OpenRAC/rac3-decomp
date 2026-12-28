#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/sound.h"
#include "structs/moby.h"
#include "structs/enemy.h"
/* localdecomp:start func_L01_0037DEB0 */
#include "vu0.h"
#include "structs/weapon.h"
typedef vu0_v4 V_0037EFC8;
typedef struct {
    V_0037EFC8 pos;            /* 0x00 */
    struct { u8 pad[0x20]; u8 state; } *target; /* 0x10 */
    f32 max;                   /* 0x14 */
    f32 left;                  /* 0x18 */
    s16 timer2;                   /* 0x1C */
    s16 unk_1E;                   /* 0x1E */
    u8 pad_20[0x44 - 0x20];
    s32 timer;                 /* 0x44 */
    f32 yaw;                   /* 0x48 */
    f32 pitch;                 /* 0x4C */
    u8 phase[4];                 /* 0x50 */
    f32 spin;                  /* 0x54 */
} Vars;
typedef struct {
    u8 pad_0[0x6C0];
    V_0037EFC8 unk_6C0;
    u8 pad_6D0[0x1210 - 0x6D0];
    u32 buttons;               /* 0x1210 */
    u8 pad_1214[0x1224 - 0x1214];
    s32 unk_1224;                 /* 0x1224 */
    u8 pad_1228[0x16B0 - 0x1228];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    struct { u8 pad[0x34]; u16 flags; } *camera; /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[4];
    u32 unk_25CC;                 /* 0x25CC */
    u8 pad_25D0[0x25E9 - 0x25D0];
    u8 unk_25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x2874 - 0x25EA];
    s16 unk_2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 wait;                  /* 0x28BC */
} Hero_0037EFC8;
typedef struct {
    f32 unk_00, unk_04, unk_08, unk_0C;
    V_0037EFC8 pos;
} QwackBeamLight;
extern struct Hero hero_us;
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
void qwack_update_us(struct Moby *m) {
    extern void timer_tick_short_us(void *);
    extern s32 timer_tick_us(void *);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void func_L01_004FC518_0037DEB0(s32, s32);
    extern void copy_matrix_rows3_us(void *, void *);
    extern void matrix_transpose_rotation_us(void *, void *);
    extern void vec4_transform_us(void *, void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 vec_length_xy_us(void *);
    extern f32 vec_distance_us(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern s32 func_L01_0037D7D8_0037DEB0(void *, void *, void *, void *);
    extern void target_mark_draw(void *, s32, s32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern void hero_fire_anim_us(s32);
    extern f32 *moby_damage_record_us(s32);
    extern f32 lerp_us(f32, f32, f32);
    extern s32 colour_pulse_step(void *, s32, s32, f32);
    extern void screen_gauge_show(s32, s32, s32, s32, f32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void blitzer_duck_spawn_us(void *, void *);
    extern void qwack_duck_v4_spawn_us(void *);
    extern void qwack_duck_spawn_us(void *);
    extern void qwack_beam_update_us(void *);
    extern s32 light_add(void *, u32, f32, f32);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void sound_stop_us(s32);
    extern void hero_fire_stop(void);
    extern void light_remove(s32);
    V_0037EFC8 aim;
    V_0037EFC8 tmp[3];
    f32 mat[16] __attribute__((aligned(16)));
    Vars *vars;
    s32 holding;
    s32 active;
    s32 target;
    u32 level;
    u32 lv;
    f32 dist, ang, sc, x, y, z;
    struct DamageRecord *rec;

    holding = 0;
    if ((*(Hero_0037EFC8 *)&hero_us).unk_1224 == 3) {
        holding = 1;
    }
    vars = *(Vars **)&m->pvar;
    if (m->state == 0) {
        m->state = 1;
        qwack_beam_sound_slot_us = qwack_beam_light_slot_us = -1;
        qwack_beam_light_fade_frames_us = 0;
    }
    level = (weapon_table_l01_us + item_weapon_rows_us[0x8F])->level;
    if (level == 3) {
        *(s16 *)&m->bangles = 7;
    }
    if (level == 2) {
        *(s16 *)&m->bangles = 3;
    } else if (level == 1) {
        *(s16 *)&m->bangles = 1;
    }
    timer_tick_short_us(&vars->timer2);
    active = 1;
    if ((*(Hero_0037EFC8 *)&hero_us).state == 0x1D) {
        if (timer_tick_us(&(*(Hero_0037EFC8 *)&hero_us).wait) == 0) {
            active = 0;
        }
    } else {
        (*(Hero_0037EFC8 *)&hero_us).wait = 0x28;
    }
    vec_rotate_by_matrix_us(vars, &D_L01_001DDBE0_0037DEB0, &m->matrix[0]);
    vec_add_ab(&vars->pos, &vars->pos, &m->position);
    if ((*(Hero_0037EFC8 *)&hero_us).state == 1) {
        func_L01_004FC518_0037DEB0(0x1D, 1);
    }
    *(vu0_q *)&aim = 0;
    if ((*(Hero_0037EFC8 *)&hero_us).state == 0x1D && ((*(Hero_0037EFC8 *)&hero_us).camera->flags & 1)) {
        copy_matrix_rows3_us(&tmp[0], game_camera_us);
        matrix_transpose_rotation_us(mat, &tmp[0]);
        aim.z = 1.0f;
        vec4_transform_us(&aim, &aim, mat);
    } else if ((*(Hero_0037EFC8 *)&hero_us).unk_2874 == 1) {
        vec_scale_us(&aim, &m->matrix[1], -1.0f);
    } else {
        aim.x = 1.0f;
        vec_rotate_by_matrix_us(&aim, &aim, &(*(Hero_0037EFC8 *)&hero_us).unk_6C0);
    }
    vars->yaw = fast_atan2_us(aim.x, aim.y);
    vars->pitch = fast_atan2_us(vec_length_xy_us(&aim), aim.z);
    tmp[0] = vars->pos;
    target = func_L01_0037D7D8_0037DEB0(m, &tmp[0], &vars->yaw, &vars->pitch);
    if (target != 0) {
        target_mark_draw(&tmp[0], target, 0);
        if ((*(Hero_0037EFC8 *)&hero_us).state != 0x1D && (*(Hero_0037EFC8 *)&hero_us).mode == 0) {
            dist = vec_distance_us(&D_L01_001E2A40_0037DEB0, &tmp[0]) / 150.0f;
            ang = angle_add_us(vars->spin, DEG_TO_RAD(2.0f));
            dist *= 0.65f;
            vars->spin = ang;
            reticle_marker_add(0, m, 0xFF0FFF0F, &tmp[0], 0x26, -1, 4, fabs_asm(0.9f - dist), -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if ((*(Hero_0037EFC8 *)&hero_us).unk_25CC < 2 && (D_001D52FC_sda->mask & (*(Hero_0037EFC8 *)&hero_us).buttons) != 0 && active != 0) {
        if ((*(Hero_0037EFC8 *)&hero_us).unk_25E9 == 0) {
            hero_fire_anim_us(-1);
        }
        if (vars->unk_1E == 0) {
            vars->unk_1E = 1;
        }
        if (vars->timer2 == 0) {
            vars->timer2 = 15;
        }
        timer_tick_us(&vars->timer);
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
                rec = moby_damage_record_us(target);
                if (target != (s32)vars->target && vars->timer == 0) {
                    vars->target = (void *)target;
                    vars->max = (f32)rec->max_health;
                    vars->left = rec->health;
                    vars->timer = 30;
                    if (vars->max <= 1.0f) {
                        vars->left = 0.0f;
                    }
                }
            }
            D_L01_001DDBC8_0037DEB0 = (weapon_table_l01_us + item_weapon_rows_us[0x8F])->damage;
            vars->left = vars->left - D_L01_001DDBC8_0037DEB0 * NTSC_FRAME_TIME;
            if (vars->left < 0.0f) {
                vars->left = 0.0f;
            }
            D_L01_001DDBFC_0037DEB0 = vars->left / vars->max;
        } else {
            D_L01_001DDBFC_0037DEB0 = 1.0f;
        }
        ang = lerp_us(D_L01_001DDBD8_0037DEB0, D_L01_001DDBDC_0037DEB0, D_L01_001DDBFC_0037DEB0);
        screen_gauge_show(1, colour_pulse_step(vars->phase, D_L01_001DDBD0_0037DEB0, D_L01_001DDBD4_0037DEB0, ang * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME), 0, 0, D_L01_001DDBFC_0037DEB0);
        if (vars->target != 0 && vars->left <= 0.0f) {
            moby_play_sound_us(1, 0, m);
            lv = (weapon_table_l01_us + item_weapon_rows_us[0x8F])->level;
            if (lv == 3) {
                qwack_duck_v4_spawn_us(vars->target);
            } else if (lv >= 4) {
                if (D_L01_001DDBF0_0037DEB0 != 0) {
                    blitzer_duck_spawn_us(vars->target, &m->position);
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
            qwack_beam_light_slot_us = light_add(&m->position, (weapon_table_l01_us + item_weapon_rows_us[0x8F])->level >= 4 ? 0x204080 : 0x804020, 7.5f, 0.0f);
        }
        if (qwack_beam_light_slot_us >= 0) {
            qwack_beam_light_fade_frames_us = 20;
            vec_set_length_us(&tmp[0], &m->matrix[1], -0.5f);
            vec_add_ab(&tmp[1], &vars->pos, &tmp[0]);
            light_slots_us[qwack_beam_light_slot_us].pos.x = tmp[1].x;
            light_slots_us[qwack_beam_light_slot_us].pos.y = tmp[1].y;
            light_slots_us[qwack_beam_light_slot_us].pos.z = tmp[1].z;
            light_slots_us[qwack_beam_light_slot_us].pos.w = 7.5f;
        }
        if (sound_slot_active_for_moby(m, qwack_beam_sound_slot_us) == 0) {
            qwack_beam_sound_slot_us = moby_play_sound_us(0, 4, m);
        }
    } else {
        vars->target = 0;
        vars->unk_1E = 0;
        vars->timer = 0;
        qwack_beam_needs_reset_us = 1;
        if (qwack_beam_light_slot_us >= 0) {
            vec_set_length_us(&tmp[0], &m->matrix[1], -0.5f);
            sc = (f32)qwack_beam_light_fade_frames_us * 0.05f;
            vec_add_ab(&tmp[1], &vars->pos, &tmp[0]);
            x = tmp[1].x;
            y = tmp[1].y;
            z = tmp[1].z;
            light_slots_us[qwack_beam_light_slot_us].unk_04 = sc;
            light_slots_us[qwack_beam_light_slot_us].pos.x = x;
            light_slots_us[qwack_beam_light_slot_us].pos.y = y;
            light_slots_us[qwack_beam_light_slot_us].pos.z = z;
            light_slots_us[qwack_beam_light_slot_us].pos.w = 7.5f;
            light_slots_us[qwack_beam_light_slot_us].unk_08 = sc * 0.25f;
            light_slots_us[qwack_beam_light_slot_us].unk_00 = sc;
            if (timer_tick_us(&qwack_beam_light_fade_frames_us) != 0) {
                light_remove(qwack_beam_light_slot_us);
                qwack_beam_light_slot_us = -1;
            }
            if (qwack_beam_light_slot_us >= 0 && qwack_beam_light_fade_frames_us == 0) {
                light_remove(qwack_beam_light_slot_us);
                qwack_beam_light_slot_us = -1;
            }
        }
        if (qwack_beam_sound_slot_us >= 0) {
            if (qwack_beam_sound_slot_us != -1 && ((struct SoundSlot *)(sound_slots_base_us + qwack_beam_sound_slot_us * 128))->owner == m && ((struct SoundSlot *)(sound_slots_base_us + qwack_beam_sound_slot_us * 128))->state != 0) {
                sound_stop_us(qwack_beam_sound_slot_us);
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
