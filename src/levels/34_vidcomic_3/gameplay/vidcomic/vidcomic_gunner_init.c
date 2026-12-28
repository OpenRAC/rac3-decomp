#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_34.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* declared by functions of L34_0034F718.c, which this file was cut from */
extern struct Hero hero;

/* localdecomp:start func_L34_00350710 */
extern f32 hero_position[];
__asm__(".extern D_001A4C60, 16");
extern s32 walker_turn_towards(struct Moby *, f32);

/* Turns the walking enemy toward the side the hero is on (+x or -x) and returns the turn's
   result. */
s32 vidcomic_gunner_turn_to_hero(struct Moby *moby) {
    s32 result;
    if (hero_position[0] < moby->position.x) {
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
void vidcomic_gunner_fire(struct Moby *moby) {
    struct VidcomicGunnerVars *pvars = moby->pvar;
    f32 muzzle_pos[4];
    f32 direction[4] __attribute__((aligned(16)));
    struct Moby *shot;

    moby_point_position(moby, 0, muzzle_pos);
    muzzle_pos[1] = moby->position.y;
    if (pvars->unk_254 != 0) {
        muzzle_pos[2] += vidcomic_gunner_stance_muzzle_height;
    }
    muzzle_pos[1] += 0.4f;
    if (angle_between(moby->rotation.z, 0.0f) < DEG_TO_RAD(90.0f)) {
        muzzle_pos[1] += 0.3f;
    } else {
        muzzle_pos[1] -= 0.3f;
    }
    qzero(direction);
    if (angle_between(moby->rotation.z, 3.1415927f) < DEG_TO_RAD(90.0f)) {
        direction[0] = -1.0f;
    } else {
        direction[0] = 1.0f;
    }
    shot = vidcomic_enemy_shot_spawn(moby, muzzle_pos, direction);
    if (shot != 0) {
        shot->rotation.z = fast_atan2(direction[0], direction[1]);
    }
}
/* localdecomp:end func_L34_00350768 */

/* localdecomp:start func_L34_003508A8 */


typedef struct {
    u8 pad0[0x50];
    f32 health;
    u8 pad54[0xC];
    f32 aim_height;
    u8 pad64[0x2C];
    f32 walker_radius;
    f32 clearance;
    f32 step_up;
    f32 step_down;
    f32 max_slope;
    u8 padA4[0x18];
    f32 gravity;
    f32 turn_limit;
    u8 padC4[0x260 - 0xC4];
    s32 spline_index;
    u8 pad264[8];
    s32 starts_hidden;
} VidcomicGunnerVars;


extern struct LevelSplines *level_splines[];
extern void moby_set_state(struct Moby *, s32, s32);

/* Sets up the armed enemy: health and walker settings, moves it and its spline into the hero's y
   plane, then enters state 1 (hidden, waiting for a trigger) or state 2. */
void vidcomic_gunner_init(struct Moby *moby) {
    struct VidcomicGunnerVars *pvars = moby->pvar;
    struct Hero *ratchet = &hero;
    s32 i;

    pvars->walker_radius = 0.5f;
    pvars->clearance = 0.5f;
    pvars->damage.aim_height = 0.75f;
    pvars->damage.health = 3.0f;
    pvars->step_up = 0.5f;
    pvars->step_down = 1.0f;
    pvars->max_slope = 0.7853982f;
    pvars->turn_limit = 0.34906584f;
    pvars->gravity = 0.00392f;
    moby->mode_flags |= 0x100;
    moby->position.y = ratchet->pos.y;
    if (pvars->spline_index != -1) {
        struct LevelSplines *spline = level_splines[pvars->spline_index];
        for (i = 0; i < spline->count; i++) {
            ((struct LevelSplinesX *)&spline->x)[i].pos_y = ratchet->pos.y;
        }
    }
    if (pvars->starts_hidden != 0) {
        moby->mode_flags |= 0x41;
        moby->collision = 0;
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L34_003508A8 */
