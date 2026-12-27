#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/turret_update.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L12_003D2E60 */
typedef struct {
    u8 pad0[0x40];
    f32 height;
    u8 pad_44[0x84];
    f32 light_hit_share;
    f32 heavy_hit_share;
    u8 pad_D0[0x60];
    u8 target_pos[0x10];
    s32 target;
    u8 pad144[0x270 - 0x144];
    s32 timer;
    f32 aim_yaw;
    f32 aim_pitch;
    f32 aim_error;
} TurretVars;


extern struct Hero hero;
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
extern s32 turret_l12_setup_vars(struct Moby *, struct TurretVars *);
extern s32 turret_l12_check_hits(struct Moby *, struct TurretVars *);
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
void turret_update(struct Moby *moby) {
    TurretVars *pvars;
    f32 point[4];

    pvars = moby->pvar;
    if (moby->state == 0 && turret_l12_setup_vars(moby, pvars) == 0) {
        return;
    }
    if (turret_l12_check_hits(moby, pvars) == 0) {
        turret_l12_delete(moby, 1);
        return;
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby_point_position(moby, 2, point);
            pvars->height = point[2] - moby->position.z;
            pvars->timer = 0;
        }
        if (turret_l12_find_target(moby, (u8 *)pvars, 0) != 0) {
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
        pvars->height = point[2] - moby->position.z;
        if ((moby->anim_flags & 2) != 0) {
            moby_anim_blend(moby, 2, 0, 8);
            if (turret_l12_find_target((s32)moby, (u8 *)pvars, 1) != 0) {
                pvars->timer = (pvars->target == (s32)hero.body_moby && hero.vehicle_moby != 0 && hero.vehicle_moby->oclass == 0x1A17)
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
        pvars->height = point[2] - moby->position.z;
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
        } else if (hero.vehicle_moby != 0 && hero.vehicle_moby->oclass == 0x1A17 && turret_l12_find_target((s32)moby, (u8 *)pvars, 1) != 0) {
            pvars->timer = (pvars->target == (s32)hero.body_moby) ? turret_l12_vehicle_aim_frames : turret_l12_aim_frames;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            if (dist2_xy(&moby->position, pvars->target_pos) < turret_l12_near_range * turret_l12_near_range) {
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
            if (pvars->target == (s32)hero.body_moby && hero.vehicle_moby != 0 && hero.vehicle_moby->oclass == 0x1A17) {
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
extern TurretHandlerIface *class_vtable_get_kind0(s32 a0, s32 a1);
extern void moby_anim_cut(void *a0, s32 a1, s32 a2);

/* Initializes the turret's pvars. If pvars +0x150 is positive the moby is handed to class
   0x19E1's handler and 0 is returned; otherwise it enters state 1 and returns 1. */
s32 turret_l12_setup_vars(struct Moby *moby, struct TurretVars *pvars) {
    TurretHandlerIface *handler;
    s16 health;
    struct MobyClass *moby_class = (struct MobyClass *)moby->pclass;

    moby->scale = moby_class->scale + moby_class->scale;
    *(f32 *)&pvars->light_slot = 2.0f;
    *(u8 *)&pvars->position_z = 0xFF;
    *(f32 *)&pvars->count = 2.0f;
    pvars->unk_81 = 0xFF;
    health = pvars->max_health;
    pvars->unk_E4[3] = 1;
    if (health == 0) {
        pvars->max_health = 30;
        pvars->health = 30.0f;
    }
    pvars->aim_height = 0.6f;
    pvars->unk_36[2] = 2;
    pvars->unk_45[31] = 1;
    pvars->unk_36[8] = 3;
    pvars->unk_36[3] = 0;
    pvars->unk_36[9] = 0;
    if (pvars->velocity == 0) {
        pvars->velocity = turret_l12_default_damage;
    }
    pvars->reaction.velocity.y = moby->rotation.z;
    *(s32 *)&pvars->reaction.velocity.z = 0;
    fill_words(&pvars->layer_F0.factor, 0, 0x80);
    fill_words(&pvars->layer_170.factor, 0, 0x80);
    if (*(s32 *)&pvars->layer_F0.target.x > 0) {
        handler = class_vtable_get_kind0(6625, 108);
        *(s32 *)&pvars->layer_F0.target.x = -1;
        moby_anim_cut(moby, 0, 0);
        ((u8 *)pvars)[0x15E] = 7;
        handler->unk_00(moby);
        return 0;
    }
    moby_set_state(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L12_003D3338 */

/* localdecomp:start func_L12_003D3488 */
extern s32 enemy_take_hit(struct Moby *, u8 *, s32, s32, s32);
extern void turret_l12_destroy(struct Moby *, struct TurretVars *, s32);
extern void enemy_roster_add(struct Moby *, s32);

/* Handles hits on the turret. Destroys it and returns 0 when a hit kills it or pvars +0x5E or
   +0x3E ask for removal; otherwise registers it as an enemy and returns 1. */
s32 turret_l12_check_hits(struct Moby *moby, struct TurretVars *pvars) {
    s32 reaction = enemy_take_hit(moby, &pvars->unk_45[43], 0, 0, 0);

    if (reaction != 0) {
        if ((u32)(reaction - 4) < 2) {
            turret_l12_destroy(moby, pvars, 1);
            return 0;
        }
    }
    if (pvars->unk_45[25] != 0) {
        turret_l12_destroy(moby, pvars, 1);
        return 0;
    }
    if (pvars->unk_36[8] == 2) {
        turret_l12_destroy(moby, pvars, 0);
        return 0;
    }
    enemy_roster_add(moby, 3);
    return 1;
}
/* localdecomp:end func_L12_003D3488 */
