#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x60]; u8 x60; } TurretShieldVars;
typedef struct { u8 pad[0x68]; TurretShieldVars *x68; } TurretShieldMoby;
typedef struct { u8 pad[0x70]; u8 x70[0x100]; s32 x170; u8 pad174[0x18C - 0x174]; TurretShieldMoby *x18C; } TurretHitVars;
typedef struct { u8 pad[0xA8]; u8 xA8; } HitTurretMoby;

typedef struct { s32 x0; f32 x4; s32 x8; f32 xC; u8 pad10[0x20 - 0x10]; s32 x20; s32 x24; u8 pad28[0x3C - 0x28]; s32 x3C; u8 pad40[0x54 - 0x40]; s32 x54; } Src_003D9000;
typedef struct { u8 pad[0x68]; Src_003D9000 *x68; } Req_003D9000;
typedef struct { u8 pad[0x160]; f32 x160; s32 x164; f32 x168; s32 x16C; s32 x170; s32 x174; u8 pad178[0x180 - 0x178]; s32 x180; s32 x184; } TurretSightVars;
typedef struct { u8 pad[0x68]; TurretSightVars *x68; } Obj_003D9000;

/* localdecomp:start func_L12_003D8808 */
extern void moby_colour_pulse_update(HitTurretMoby *, void *);
extern s32 func_L01_00452FB0(HitTurretMoby *, void *, s32, s32, s32);
extern void turret_explode(HitTurretMoby *, TurretHitVars *);
extern void enemy_roster_add(HitTurretMoby *, s32);
/* Handles hits on the turret for one frame and puts it on the enemy roster. While its shield is
   solid it only runs the color pulse. Returns 0 when a hit has destroyed it, else 1. */
s32 turret_take_hits(HitTurretMoby *moby, TurretHitVars *pvars) {
    if (pvars->x18C != 0 && pvars->x18C->x68->x60 != 0) {
        moby_colour_pulse_update(moby, pvars->x70);
        moby->xA8 = 255;
    } else {
        s32 reaction = func_L01_00452FB0(moby, pvars->x70, 0, 0, 0);
        if (reaction != 0) {
            if (reaction == 4 || reaction == 5) {
                turret_explode(moby, pvars);
                return 0;
            }
        }
    }
    if (pvars->x170 != 0) {
        enemy_roster_add(moby, 1);
    } else {
        enemy_roster_add(moby, 3);
    }
    return 1;
}
/* localdecomp:end func_L12_003D8808 */

/* localdecomp:start func_L12_003D88C8 */
/* from the NTSC-U draft nonmatching/levels/`turret_explode`.c (func_L12_003D6AE8), with PAL names */
extern s32 turret_death_burst_count;
__asm__(".extern D_L12_001DF0DC, 4");
extern f32 turret_death_burst_spread;
__asm__(".extern D_L12_001DF0E0, 4");
extern u8 camera_transform_rilgar[];
extern u8 zero_vector[8];
__asm__(".extern D_L12_001D6700, 16");
extern void moby_explosions_l07_spawn(void *, f32, f32, f32, f32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_killed(void *, s32, s32);

/* Destroys the turret with effects: debris bursts, a sound, an explosion and the usual rewards
   for a kill. */
void turret_explode(HitTurretMoby *moby, TurretHitVars *pvars) {
    f32 size_ratio;
    s32 i;
    u8 *burst_params;

    size_ratio = *(f32 *)((u8 *)moby + 0x2C) / *(f32 *)(*(u8 **)((u8 *)moby + 0x24) + 0x24);
    for (i = 0; i < turret_death_burst_count; i++) {
        moby_explosions_l07_spawn(moby, 0.0f, turret_death_burst_spread, 1.5f, size_ratio, 5, 0x32, 4);
    }
    burst_params = camera_transform_rilgar;
    *(s32 *)(burst_params + 0x2C) = 0;
    *(s32 *)(burst_params + 0x28) = 0x25;
    *(f32 *)(burst_params + 0x20) = 1.5f;
    moby_play_sound(1, 0, moby);
    func_L01_00451FE0(moby, 0x1FF, zero_vector, 3.0f, 7.0f, 3.0f, 7.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L12_003D88C8 */

/* localdecomp:start func_L12_003D89F8 */
/* from rac3-decomp's `small_carrier_remove` (same loop) */
typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} TurretClassHandlers;
extern u8 *moby_array;
__asm__(".extern D_L12_001DFD1C, 16");
extern s16 *moby_groups[];
extern void joint_layer_reset(u8 *, u8 *);
extern void moby_group_remove(s32, u8 *);
extern void moby_remove(void *);
extern s32 moby_group_is_empty(s32);
extern void *class_vtable_get_kind0(s32, s32);

/* Removes the turret: resets its joint layers, deletes the mobys in its group and its shield,
   then deletes it or hands it to class 0x19E1's routines. A non-zero flag also runs the second
   of those. */
void turret_remove(u8 *moby, s32 flag) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    TurretClassHandlers *handlers;

    joint_layer_reset(moby, pvars + 0x1A0);
    joint_layer_reset(moby, pvars + 0x220);
    if (*(s32 *)(pvars + 0x188) != -1) {
        while (!moby_group_is_empty(*(s32 *)(pvars + 0x188))) {
            u8 *member = moby_array + ((*moby_groups[*(s32 *)(pvars + 0x188)] & 0x7FFF) << 8);
            moby_group_remove(*(s32 *)(pvars + 0x188), member);
            moby_remove(member);
        }
        *(s32 *)(pvars + 0x188) = -1;
    }
    if (*(void **)(pvars + 0x18C) != 0) {
        moby_remove(*(void **)(pvars + 0x18C));
        *(void **)(pvars + 0x18C) = 0;
    }
    if (*(s32 *)(pvars + 0x150) != 0) {
        handlers = class_vtable_get_kind0(0x19E1, 0x6C);
        handlers->f0(moby);
        if (flag) {
            handlers->f4(moby);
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
void turret_find_target(void *moby, TurretSightVars *pvars, s32 engaged) {
    if (pvars->x170 != 0) {
        if (engaged != 0) {
            enemy_find_target(moby, pvars->x164, 0, 0, 1, 1, 3, 0, 0, 0, pvars->x168, pvars->x160 + pvars->x160, 1.0f);
        } else {
            enemy_find_target(moby, pvars->x16C, 0, 0, 1, 1, 3, 0, 0, 0, pvars->x160, pvars->x168 + pvars->x168, 1.0f);
        }
    } else {
        if (engaged != 0) {
            enemy_find_target(moby, pvars->x164, 0, 0, 0, 1, 1, 0, 0, 0, pvars->x168, pvars->x160 + pvars->x160, 1.0f);
        } else {
            enemy_find_target(moby, pvars->x16C, 0, 0, 0, 1, 1, 0, 0, 0, pvars->x160, pvars->x168 + pvars->x168, 1.0f);
        }
    }
}
/* localdecomp:end func_L12_003D8B20 */
