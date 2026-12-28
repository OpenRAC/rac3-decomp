#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `turret_update`: `moby_anim_blend_us`'s last argument 10 where PAL passes 8,
 * $gp data 0x40 higher.
 */
/* localdecomp:start func_L12_003D1258 */

typedef struct {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xC0];
    /* 0x130 */ struct TargetInfo target_info;
    /* 0x150 */ u8 unk_150[0x120];
    /* 0x270 */ s32  timer;
    /* 0x274 */ f32  angle;
    /* 0x278 */ f32  aim_pitch;
    /* 0x27C */ f32  aim_error;
} TurretVars;


extern struct Hero D_001A4BE0_003D1258;
extern s32 turret_l12_open_delay_frames_us;
extern s32 turret_l12_scan_frames_min_us;
extern s32 turret_l12_scan_frames_max_us;
extern f32 turret_l12_aim_error_degrees_us;
extern f32 turret_l12_scan_pitch_min_us;
extern f32 turret_l12_scan_pitch_max_us;
extern f32 turret_l12_near_range_us;
extern s32 turret_l12_aim_frames_us;
extern s32 turret_l12_refire_frames_us;
extern s32 turret_l12_vehicle_aim_frames_us;
extern s32 turret_l12_vehicle_refire_frames_us;
__asm__(".extern D_L12_001DEF20, 4");
__asm__(".extern D_L12_001DEF28, 4");
__asm__(".extern D_L12_001DEF2C, 4");
__asm__(".extern D_L12_001DEF38, 4");
__asm__(".extern D_L12_001DEF44, 4");
__asm__(".extern D_L12_001DEF48, 4");
__asm__(".extern D_L12_001DEF50, 4");
__asm__(".extern D_L12_001DEF5C, 4");
__asm__(".extern D_L12_001DEF60, 4");
__asm__(".extern D_L12_001DEF64, 4");
__asm__(".extern D_L12_001DEF68, 4");
extern s32 turret_l12_setup_vars(u8 *, u8 *);
extern s32 turret_l12_check_hits(u8 *, u8 *);
extern void turret_l12_delete(u8 *, s32);
extern s32 turret_l12_find_target(s32, u8 *, s32);
extern void turret_l12_aim_joints_us(u8 *, TurretAimVars *);
extern void turret_l12_track_target(u8 *, u8 *);
extern void turret_fire(u8 *, u8 *);
extern s32 moby_state_entered(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 dist2_xy(void *, void *);
extern f32 rand_range_signed_us(f32, f32);

/* Per-frame update of a turret: waits for a target (state 1), opens (2), scans in random
   directions (4), tracks and counts down (5) and fires (6). Its fire delays differ when the
   target is the hero riding the class 0x1A17 vehicle. */
void turret_update_us(struct Moby *a) {
    TurretVars *s;
    f32 v[4];

    s = a->pvar;
    if (a->state == 0 && turret_l12_setup_vars((u8 *)a, (u8 *)s) == 0) {
        return;
    }
    if (turret_l12_check_hits((u8 *)a, (u8 *)s) == 0) {
        turret_l12_delete((u8 *)a, 1);
        return;
    }
    switch (a->state) {
    case 1:
        if (moby_state_entered(a) != 0) {
            moby_point_position_us(a, 2, v);
            s->damage.aim_height = v[2] - a->position.z;
            s->timer = 0;
        }
        if (turret_l12_find_target((s32)a, (u8 *)s, 0) != 0) {
            if (s->timer != 0) {
                if (timer_tick_us(&s->timer) != 0) {
                    moby_anim_blend_us(a, 1, 0, 10);
                    moby_set_state(a, 2, -1);
                }
            } else {
                s->timer = turret_l12_open_delay_frames_us;
            }
        }
        break;
    case 2:
        moby_point_position_us(a, 2, v);
        s->damage.aim_height = v[2] - a->position.z;
        if ((a->anim_flags & 2) != 0) {
            moby_anim_blend_us(a, 2, 0, 10);
            if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
                s->timer = (s->target_info.target == (s32)D_001A4BE0_003D1258.body_moby && (u8 *)D_001A4BE0_003D1258.vehicle_moby != 0 && ((struct Moby *)D_001A4BE0_003D1258.vehicle_moby)->oclass == 0x1A17)
                              ? turret_l12_vehicle_aim_frames_us
                              : turret_l12_aim_frames_us;
                moby_set_state(a, 5, -1);
            } else {
                moby_set_state(a, 4, -1);
            }
        }
        break;
    case 3:
        moby_point_position_us(a, 2, v);
        s->damage.aim_height = v[2] - a->position.z;
        if ((a->anim_flags & 2) != 0) {
            moby_anim_blend_us(a, 0, 0, 10);
            moby_set_state(a, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0) {
            s->angle = rand_angle_us();
            s->aim_pitch = rand_range_us(turret_l12_scan_pitch_min_us * DEG_TO_RAD(1.0f), turret_l12_scan_pitch_max_us * DEG_TO_RAD(1.0f));
            s->timer = rand_int_us(turret_l12_scan_frames_min_us, turret_l12_scan_frames_max_us);
        }
        if (timer_tick_us(&s->timer) != 0) {
            if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
                s->timer = turret_l12_aim_frames_us;
                moby_set_state(a, 5, -1);
            } else if (turret_l12_find_target((s32)a, (u8 *)s, 0) != 0) {
                s->angle = rand_angle_us();
                s->aim_pitch = rand_range_us(turret_l12_scan_pitch_min_us * DEG_TO_RAD(1.0f), turret_l12_scan_pitch_max_us * DEG_TO_RAD(1.0f));
                s->timer = rand_int_us(turret_l12_scan_frames_min_us, turret_l12_scan_frames_max_us);
            } else {
                moby_anim_blend_us(a, 4, 0, 10);
                moby_set_state(a, 3, -1);
            }
        } else if ((u8 *)D_001A4BE0_003D1258.vehicle_moby != 0 && ((struct Moby *)D_001A4BE0_003D1258.vehicle_moby)->oclass == 0x1A17 && turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
            s->timer = (s->target_info.target == (s32)D_001A4BE0_003D1258.body_moby) ? turret_l12_vehicle_aim_frames_us : turret_l12_aim_frames_us;
            moby_set_state(a, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            if (dist2_xy(&a->position, &s->target_info.position.x) < turret_l12_near_range_us * turret_l12_near_range_us) {
                s->aim_error = rand_range_signed_us(turret_l12_aim_error_degrees_us * 0.75f * DEG_TO_RAD(1.0f), turret_l12_aim_error_degrees_us * DEG_TO_RAD(1.0f));
            } else {
                s->aim_error = 0.0f;
            }
        }
        if (timer_tick_us(&s->timer) != 0) {
            if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
                moby_set_state(a, 6, -1);
            } else {
                moby_set_state(a, 4, -1);
            }
        } else if (turret_l12_find_target((s32)a, (u8 *)s, 1) != 0) {
            turret_l12_track_target((u8 *)a, (u8 *)s);
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            moby_anim_blend_us(a, 3, 0, 1);
            turret_fire((u8 *)a, (u8 *)s);
        }
        if ((a->anim_flags & 2) != 0) {
            if (s->target_info.target == (s32)D_001A4BE0_003D1258.body_moby && (u8 *)D_001A4BE0_003D1258.vehicle_moby != 0 && ((struct Moby *)D_001A4BE0_003D1258.vehicle_moby)->oclass == 0x1A17) {
                s->timer = turret_l12_vehicle_refire_frames_us;
            } else {
                s->timer = turret_l12_refire_frames_us;
            }
            moby_anim_blend_us(a, 2, 0, 1);
            moby_set_state(a, 5, -1);
        }
        break;
    }
    turret_l12_aim_joints_us((u8 *)a, (TurretAimVars *)s);
}
/* localdecomp:end func_L12_003D1258 */
