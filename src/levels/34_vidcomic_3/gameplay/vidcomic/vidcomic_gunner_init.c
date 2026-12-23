#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_34.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"

/* declared by functions of L34_0034F718.c, which this file was cut from */
extern u8 hero[];

/* localdecomp:start func_L34_00350710 */
extern f32 hero_position[];
__asm__(".extern D_001A4C60, 16");
extern s32 walker_turn_towards(u8 *, f32);

/* Turns the walking enemy toward the side the hero is on (+x or -x) and returns the turn's
   result. */
s32 vidcomic_gunner_turn_to_hero(u8 *moby) {
    s32 result;
    if (hero_position[0] < *(f32 *)(moby + 0x10)) {
        result = walker_turn_towards(moby, 3.1415927f);
    } else {
        result = walker_turn_towards(moby, 0.0f);
    }
    return result;
}
/* localdecomp:end func_L34_00350710 */

/* localdecomp:start func_L34_00350768 */
#include "vu0.h"
__asm__(".extern D_L34_001DD720, 4");
extern f32 vidcomic_gunner_stance_muzzle_height __attribute__((section(".sdata")));
extern void moby_point_position(void *, s32, void *);
extern f32 angle_between(f32, f32);
extern u8 *vidcomic_enemy_shot_spawn(void *, void *, void *);
extern f32 fast_atan2(f32, f32);

/* Fires a projectile from the enemy's point 0, offset toward the camera and to the side it
   faces, flying along +x or -x. */
void vidcomic_gunner_fire(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 muzzle_pos[4];
    f32 direction[4] __attribute__((aligned(16)));
    u8 *shot;

    moby_point_position(moby, 0, muzzle_pos);
    muzzle_pos[1] = *(f32 *)(moby + 0x14);
    if (*(s32 *)(pvars + 0x254) != 0) {
        muzzle_pos[2] += vidcomic_gunner_stance_muzzle_height;
    }
    muzzle_pos[1] += 0.4f;
    if (angle_between(*(f32 *)(moby + 0xF8), 0.0f) < 1.5707964f) {
        muzzle_pos[1] += 0.3f;
    } else {
        muzzle_pos[1] -= 0.3f;
    }
    qzero(direction);
    if (angle_between(*(f32 *)(moby + 0xF8), 3.1415927f) < 1.5707964f) {
        direction[0] = -1.0f;
    } else {
        direction[0] = 1.0f;
    }
    shot = vidcomic_enemy_shot_spawn(moby, muzzle_pos, direction);
    if (shot != 0) {
        *(f32 *)(shot + 0xF8) = fast_atan2(direction[0], direction[1]);
    }
}
/* localdecomp:end func_L34_00350768 */

/* localdecomp:start func_L34_003508A8 */
typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[8];
} VidcomicGunnerSplinePoint;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    VidcomicGunnerSplinePoint e[1];
} VidcomicGunnerSpline;

typedef struct {
    u8 pad0[0x50];
    f32 health;
    u8 pad54[0xC];
    f32 f60;
    u8 pad64[0x2C];
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    u8 padA4[0x18];
    f32 fBC;
    f32 fC0;
    u8 padC4[0x260 - 0xC4];
    s32 spline_index;
    u8 pad264[8];
    s32 starts_hidden;
} VidcomicGunnerVars;


extern VidcomicGunnerSpline *level_splines[];
extern void moby_set_state(u8 *, s32, s32);

/* Sets up the armed enemy: health and walker settings, moves it and its spline into the hero's y
   plane, then enters state 1 (hidden, waiting for a trigger) or state 2. */
void vidcomic_gunner_init(u8 *moby) {
    VidcomicGunnerVars *pvars = *(VidcomicGunnerVars **)(moby + 0x68);
    u8 *ratchet = hero;
    s32 i;

    pvars->f90 = 0.5f;
    pvars->f94 = 0.5f;
    pvars->f60 = 0.75f;
    pvars->health = 3.0f;
    pvars->f98 = 0.5f;
    pvars->f9C = 1.0f;
    pvars->fA0 = 0.7853982f;
    pvars->fC0 = 0.34906584f;
    pvars->fBC = 0.00392f;
    *(u16 *)(moby + 0x34) |= 0x100;
    *(f32 *)(moby + 0x14) = *(f32 *)(ratchet + 0x84);
    if (pvars->spline_index != -1) {
        VidcomicGunnerSpline *spline = level_splines[pvars->spline_index];
        for (i = 0; i < spline->count; i++) {
            spline->e[i].f4 = *(f32 *)(ratchet + 0x84);
        }
    }
    if (pvars->starts_hidden != 0) {
        *(u16 *)(moby + 0x34) |= 0x41;
        *(s32 *)(moby + 0x98) = 0;
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L34_003508A8 */
