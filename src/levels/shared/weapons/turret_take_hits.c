#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"

typedef struct {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ u8 unk_60;
} TurretShieldVars;


/* localdecomp:start func_L12_003D8808 */
extern void moby_colour_pulse_update(struct Moby *, void *);
extern s32 enemy_take_hit(struct Moby *, void *, s32, s32, s32);
extern void turret_explode(struct Moby *, TurretHitVars *);
extern void enemy_roster_add(struct Moby *, s32);
/* Handles hits on the turret for one frame and puts it on the enemy roster. While its shield is
   solid it only runs the color pulse. Returns 0 when a hit has destroyed it, else 1. */
s32 turret_take_hits(struct Moby *moby, TurretHitVars *pvars) {
    if (pvars->unk_18C != 0 && ((TurretShieldVars *)pvars->unk_18C->pvar)->unk_60 != 0) {
        moby_colour_pulse_update(moby, pvars->pulse);
        moby->hit = 255;
    } else {
        s32 reaction = enemy_take_hit(moby, pvars->pulse, 0, 0, 0);
        if (reaction != 0) {
            if (reaction == 4 || reaction == 5) {
                turret_explode(moby, pvars);
                return 0;
            }
        }
    }
    if (pvars->unk_170 != 0) {
        enemy_roster_add(moby, 1);
    } else {
        enemy_roster_add(moby, 3);
    }
    return 1;
}
/* localdecomp:end func_L12_003D8808 */

/* localdecomp:start func_L12_003D88C8 */
extern s32 turret_death_burst_count;
__asm__(".extern D_L12_001DF0DC, 4");
extern f32 turret_death_burst_spread;
__asm__(".extern D_L12_001DF0E0, 4");
extern u8 camera_transform_rilgar[];
extern u8 zero_vector[8];
__asm__(".extern D_L12_001D6700, 16");
extern void moby_explosions_l07_spawn(void *, f32, f32, f32, f32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);

/* Destroys the turret with effects: debris bursts, a sound, an explosion and the usual rewards
   for a kill. */
void turret_explode(struct Moby *moby, TurretHitVars *pvars) {
    f32 size_ratio;
    s32 i;
    struct CameraTransformRilgar *burst_params;

    size_ratio = moby->scale / moby->pclass->scale;
    for (i = 0; i < turret_death_burst_count; i++) {
        moby_explosions_l07_spawn(moby, 0.0f, turret_death_burst_spread, 1.5f, size_ratio, 5, 0x32, 4);
    }
    burst_params = camera_transform_rilgar;
    burst_params->unk_2C = 0;
    burst_params->unk_28 = 0x25;
    burst_params->unk_20 = 1.5f;
    moby_play_sound(1, 0, moby);
    crate_debris_spawn(moby, 0x1FF, zero_vector, 3.0f, 7.0f, 3.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L12_003D88C8 */

/* localdecomp:start func_L12_003D89F8 */
/* from rac3-decomp's `small_carrier_remove` (same loop) */
typedef struct {
    void (*unk_00)(void *);
    void (*unk_04)(void *);
} TurretClassHandlers;
extern u8 *moby_array;
__asm__(".extern D_L12_001DFD1C, 16");
extern s16 *moby_groups[];
extern void joint_layer_reset(struct Moby *, u8 *);
extern void moby_group_remove(s32, u8 *);
extern void moby_remove(void *);
extern s32 moby_group_is_empty(s32);
extern void *class_vtable_get_kind0(s32, s32);

/* Removes the turret: resets its joint layers, deletes the mobys in its group and its shield,
   then deletes it or hands it to class 0x19E1's routines. A non-zero flag also runs the second
   of those. */
void turret_remove(struct Moby *moby, s32 flag) {
    struct Turret2Vars *pvars = moby->pvar;
    TurretClassHandlers *handlers;

    joint_layer_reset(moby, pvars->layer);
    joint_layer_reset(moby, pvars->layer2);
    if (pvars->group != -1) {
        while (!moby_group_is_empty(pvars->group)) {
            u8 *member = moby_array + ((*moby_groups[pvars->group] & 0x7FFF) << 8);
            moby_group_remove(pvars->group, member);
            moby_remove(member);
        }
        pvars->group = -1;
    }
    if (pvars->moby != 0) {
        moby_remove(pvars->moby);
        pvars->moby = 0;
    }
    if (pvars->unk_150 != 0) {
        handlers = class_vtable_get_kind0(0x19E1, 0x6C);
        handlers->unk_00(moby);
        if (flag) {
            handlers->unk_04(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L12_003D89F8 */

/* localdecomp:start func_L12_003D8B20 */
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Looks for a target for the turret. Engaged selects which zone and radius to use; a friendly
   turret (pvars +0x170) leaves out the hero and looks for another team. */
void turret_find_target(struct Moby *moby, TurretSightVars *pvars, s32 engaged) {
    if (pvars->unk_170 != 0) {
        if (engaged != 0) {
            enemy_find_target(moby, pvars->zone, 0, 0, 1, 1, 3, 0, 0, 0, pvars->scale2, pvars->scale + pvars->scale, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone2, 0, 0, 1, 1, 3, 0, 0, 0, pvars->scale, pvars->scale2 + pvars->scale2, 1.0f);
        }
    } else {
        if (engaged != 0) {
            enemy_find_target(moby, pvars->zone, 0, 0, 0, 1, 1, 0, 0, 0, pvars->scale2, pvars->scale + pvars->scale, 1.0f);
        } else {
            enemy_find_target(moby, pvars->zone2, 0, 0, 0, 1, 1, 0, 0, 0, pvars->scale, pvars->scale2 + pvars->scale2, 1.0f);
        }
    }
}
/* localdecomp:end func_L12_003D8B20 */
