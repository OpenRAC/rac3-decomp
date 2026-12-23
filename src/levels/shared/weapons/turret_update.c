#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_update.h"

typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} TurretHandlerIface;
typedef struct {
    s32 a;
    f32 b;
    s32 c;
    f32 d;
} Src_3D1EB8;

typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} TurretHeroView;
typedef struct {
    u8 pad0[0x140];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 f1C8;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 f240;
    u8 pad244[0x274 - 0x244];
    f32 f274;
    f32 f278;
} TurretAimVars;

/* localdecomp:start func_L12_003D2E60 */
typedef struct {
    u8 pad0[0x40];
    f32 height;
    u8 pad44[0x130 - 0x44];
    u8 target_pos[0x10];
    s32 target;
    u8 pad144[0x270 - 0x144];
    s32 timer;
    f32 aim_yaw;
    f32 aim_pitch;
    f32 aim_error;
} TurretVars;

typedef struct {
    u8 pad0[0x18];
    f32 z;
    u8 pad1C[4];
    u8 state;
    u8 pad21[0x60 - 0x21];
    u8 anim_flags;
    u8 pad61[0x68 - 0x61];
    TurretVars *pvars;
} TurretMoby;

extern TurretHeroView hero;
extern s32 turret_l12_open_delay_frames;
extern s32 turret_l12_scan_frames_min;
extern s32 turret_l12_scan_frames_max;
extern f32 turret_l12_aim_error_degrees;
extern f32 turret_l12_scan_pitch_min;
extern f32 turret_l12_scan_pitch_max;
extern f32 turret_l12_near_range;
extern s32 turret_l12_aim_frames;
extern s32 turret_l12_refire_frames;
extern s32 turret_l12_vehicle_aim_frames;
extern s32 turret_l12_vehicle_refire_frames;
__asm__(".extern D_L12_001DEEE0, 4");
__asm__(".extern D_L12_001DEEE8, 4");
__asm__(".extern D_L12_001DEEEC, 4");
__asm__(".extern D_L12_001DEEF8, 4");
__asm__(".extern D_L12_001DEF04, 4");
__asm__(".extern D_L12_001DEF08, 4");
__asm__(".extern D_L12_001DEF10, 4");
__asm__(".extern D_L12_001DEF1C, 4");
__asm__(".extern D_L12_001DEF20, 4");
__asm__(".extern D_L12_001DEF24, 4");
__asm__(".extern D_L12_001DEF28, 4");
extern s32 turret_l12_setup_vars(u8 *, u8 *);
extern s32 turret_l12_check_hits(u8 *, u8 *);
extern void turret_l12_delete(u8 *, s32);
extern s32 turret_l12_find_target(s32, u8 *, s32);
extern void turret_l12_aim_joints(u8 *, TurretAimVars *);
extern void turret_l12_track_target(u8 *, u8 *);
extern void turret_fire(u8 *, u8 *);
extern s32 moby_state_entered(void *);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 dist2_xy(void *, void *);
extern f32 rand_range_signed(f32, f32);

/* Per-frame update of a turret: waits for a target (state 1), opens (2), scans in random
   directions (4), tracks and counts down (5) and fires (6). Its fire delays differ when the
   target is the hero riding the class 0x1A17 vehicle. */
void turret_update(TurretMoby *moby) {
    TurretVars *pvars;
    f32 point[4];

    pvars = moby->pvars;
    if (moby->state == 0 && turret_l12_setup_vars((u8 *)moby, (u8 *)pvars) == 0) {
        return;
    }
    if (turret_l12_check_hits((u8 *)moby, (u8 *)pvars) == 0) {
        turret_l12_delete((u8 *)moby, 1);
        return;
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby_point_position(moby, 2, point);
            pvars->height = point[2] - moby->z;
            pvars->timer = 0;
        }
        if (turret_l12_find_target((s32)moby, (u8 *)pvars, 0) != 0) {
            if (pvars->timer != 0) {
                if (timer_tick(&pvars->timer) != 0) {
                    moby_anim_blend(moby, 1, 0, 8);
                    moby_set_state(moby, 2, -1);
                }
            } else {
                pvars->timer = turret_l12_open_delay_frames;
            }
        }
        break;
    case 2:
        moby_point_position(moby, 2, point);
        pvars->height = point[2] - moby->z;
        if ((moby->anim_flags & 2) != 0) {
            moby_anim_blend(moby, 2, 0, 8);
            if (turret_l12_find_target((s32)moby, (u8 *)pvars, 1) != 0) {
                pvars->timer = (pvars->target == hero.f25C0 && hero.f19E0 != 0 && *(s16 *)(hero.f19E0 + 0xAA) == 0x1A17)
                              ? turret_l12_vehicle_aim_frames
                              : turret_l12_aim_frames;
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 3:
        moby_point_position(moby, 2, point);
        pvars->height = point[2] - moby->z;
        if ((moby->anim_flags & 2) != 0) {
            moby_anim_blend(moby, 0, 0, 8);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            pvars->aim_yaw = rand_angle();
            pvars->aim_pitch = rand_range(turret_l12_scan_pitch_min * 0.017453292f, turret_l12_scan_pitch_max * 0.017453292f);
            pvars->timer = rand_int(turret_l12_scan_frames_min, turret_l12_scan_frames_max);
        }
        if (timer_tick(&pvars->timer) != 0) {
            if (turret_l12_find_target((s32)moby, (u8 *)pvars, 1) != 0) {
                pvars->timer = turret_l12_aim_frames;
                moby_set_state(moby, 5, -1);
            } else if (turret_l12_find_target((s32)moby, (u8 *)pvars, 0) != 0) {
                pvars->aim_yaw = rand_angle();
                pvars->aim_pitch = rand_range(turret_l12_scan_pitch_min * 0.017453292f, turret_l12_scan_pitch_max * 0.017453292f);
                pvars->timer = rand_int(turret_l12_scan_frames_min, turret_l12_scan_frames_max);
            } else {
                moby_anim_blend(moby, 4, 0, 8);
                moby_set_state(moby, 3, -1);
            }
        } else if (hero.f19E0 != 0 && *(s16 *)(hero.f19E0 + 0xAA) == 0x1A17 && turret_l12_find_target((s32)moby, (u8 *)pvars, 1) != 0) {
            pvars->timer = (pvars->target == hero.f25C0) ? turret_l12_vehicle_aim_frames : turret_l12_aim_frames;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (dist2_xy((u8 *)moby + 0x10, pvars->target_pos) < turret_l12_near_range * turret_l12_near_range) {
                pvars->aim_error = rand_range_signed(turret_l12_aim_error_degrees * 0.75f * 0.017453292f, turret_l12_aim_error_degrees * 0.017453292f);
            } else {
                pvars->aim_error = 0.0f;
            }
        }
        if (timer_tick(&pvars->timer) != 0) {
            if (turret_l12_find_target((s32)moby, (u8 *)pvars, 1) != 0) {
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        } else if (turret_l12_find_target((s32)moby, (u8 *)pvars, 1) != 0) {
            turret_l12_track_target((u8 *)moby, (u8 *)pvars);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            moby_anim_blend(moby, 3, 0, 1);
            turret_fire((u8 *)moby, (u8 *)pvars);
        }
        if ((moby->anim_flags & 2) != 0) {
            if (pvars->target == hero.f25C0 && hero.f19E0 != 0 && *(s16 *)(hero.f19E0 + 0xAA) == 0x1A17) {
                pvars->timer = turret_l12_vehicle_refire_frames;
            } else {
                pvars->timer = turret_l12_refire_frames;
            }
            moby_anim_blend(moby, 2, 0, 1);
            moby_set_state(moby, 5, -1);
        }
        break;
    }
    turret_l12_aim_joints((u8 *)moby, (TurretAimVars *)pvars);
}
/* localdecomp:end func_L12_003D2E60 */

/* localdecomp:start func_L12_003D3338 */
extern u8 turret_l12_default_damage;
__asm__(".extern D_L12_001DEF14, 4");
extern void fill_words(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern TurretHandlerIface *class_vtable_get_kind0(s32 a0, s32 a1);
extern void moby_anim_cut(void *a0, s32 a1, s32 a2);

/* Initializes the turret's pvars. If pvars +0x150 is positive the moby is handed to class
   0x19E1's handler and 0 is returned; otherwise it enters state 1 and returns 1. */
s32 turret_l12_setup_vars(u8 *moby, u8 *pvars) {
    TurretHandlerIface *handler;
    s16 health;
    u8 *moby_class = *(u8 **)(moby + 0x24);

    *(f32 *)(moby + 0x2C) = *(f32 *)(moby_class + 0x24) + *(f32 *)(moby_class + 0x24);
    *(f32 *)(pvars + 0xC8) = 2.0f;
    pvars[0xB8] = 0xFF;
    *(f32 *)(pvars + 0xCC) = 2.0f;
    pvars[0x81] = 0xFF;
    health = *(s16 *)(pvars + 0x34);
    pvars[0xE7] = 1;
    if (health == 0) {
        *(s16 *)(pvars + 0x34) = 30;
        *(f32 *)(pvars + 0x30) = 30.0f;
    }
    *(f32 *)(pvars + 0x40) = 0.6f;
    pvars[0x38] = 2;
    pvars[0x64] = 1;
    pvars[0x3E] = 3;
    pvars[0x39] = 0;
    pvars[0x3F] = 0;
    if (pvars[0x44] == 0) {
        pvars[0x44] = turret_l12_default_damage;
    }
    *(f32 *)(pvars + 0x274) = *(f32 *)(moby + 0xF8);
    *(s32 *)(pvars + 0x278) = 0;
    fill_words(pvars + 0x160, 0, 0x80);
    fill_words(pvars + 0x1E0, 0, 0x80);
    if (*(s32 *)(pvars + 0x150) > 0) {
        handler = class_vtable_get_kind0(6625, 108);
        *(s32 *)(pvars + 0x150) = -1;
        moby_anim_cut(moby, 0, 0);
        pvars[0x15E] = 7;
        handler->f0(moby);
        return 0;
    }
    moby_set_state(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L12_003D3338 */

/* localdecomp:start func_L12_003D3488 */
extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
extern void turret_l12_destroy(u8 *, u8 *, s32);
extern void enemy_roster_add(u8 *, s32);

/* Handles hits on the turret. Destroys it and returns 0 when a hit kills it or pvars +0x5E or
   +0x3E ask for removal; otherwise registers it as an enemy and returns 1. */
s32 turret_l12_check_hits(u8 *moby, u8 *pvars) {
    s32 reaction = func_L01_00452FB0(moby, pvars + 112, 0, 0, 0);

    if (reaction != 0) {
        if ((u32)(reaction - 4) < 2) {
            turret_l12_destroy(moby, pvars, 1);
            return 0;
        }
    }
    if (pvars[94] != 0) {
        turret_l12_destroy(moby, pvars, 1);
        return 0;
    }
    if (pvars[62] == 2) {
        turret_l12_destroy(moby, pvars, 0);
        return 0;
    }
    enemy_roster_add(moby, 3);
    return 1;
}
/* localdecomp:end func_L12_003D3488 */
