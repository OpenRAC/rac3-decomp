#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_boss_pick_jump_target.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
extern u8 hero_position[];

/* localdecomp:start func_L32_003A4270 */
extern f32 vidcomic4_boss_edge_margin;
extern f32 vidcomic4_boss_edge_turn_distance;

/*
 * Picks the x the boss jumps towards (pvars +0xE0): the hero's x or a spot near one end of the
 * arena, depending on the current mode, and notes its own height and the ground height.
 */
void vidcomic4_boss_pick_jump_target(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    f32 left_x = pvars->x_min + vidcomic4_boss_edge_margin;
    f32 right_x = pvars->x_max - vidcomic4_boss_edge_margin;
    s32 mode;

    pvars->position_y = moby->position.y;
    pvars->unk_E8 = pvars->unk_174;
    mode = pvars->state;
    if (mode == 0 || mode == 2 || mode == -1) {
        if (moby->position.x < pvars->x_min + vidcomic4_boss_edge_margin + vidcomic4_boss_edge_turn_distance) {
            pvars->unk_E0 = right_x;
        } else if (pvars->x_max - vidcomic4_boss_edge_margin - vidcomic4_boss_edge_turn_distance < moby->position.x) {
            pvars->unk_E0 = left_x;
        } else {
            pvars->unk_E0 = pvars->facing != 0 ? left_x : right_x;
        }
    } else if (mode == 1) {
        if (pvars->unk_FC != 0) {
            pvars->unk_E0 = *(f32 *)hero_position;
        } else {
            pvars->unk_E0 = moby->position.x < *(f32 *)hero_position ? left_x : right_x;
        }
    }
}
/* localdecomp:end func_L32_003A4270 */

/* localdecomp:start func_L32_003A4360 */
extern f32 vidcomic4_boss_retreat_step;
extern f32 rand_range(f32, f32);


/* Picks the x the boss walks to (pvars +0xE0), away from the hero: in mode 1 a random spot
   behind itself on the far side from him, otherwise the arena end opposite him. */
void vidcomic4_boss_pick_retreat_target(struct Moby *moby) {
    struct Moby *self = moby;
    struct Vidcomic4BossPickRetreatTargetVars *pvars = self->pvar;
    f32 left_x = pvars->unk_178 + vidcomic4_boss_edge_margin;
    f32 right_x = pvars->unk_180 - vidcomic4_boss_edge_margin;
    f32 near_x;
    s32 mode;

    *(vu0_v4 *)&pvars->unk_E0 = *(vu0_v4 *)&self->position;
    *(f32 *)&pvars->unk_E0.z = pvars->unk_174;
    mode = pvars->mode;
    if (mode == 1) {
        if (self->position.x < *(f32 *)hero_position) {
            near_x = self->position.x - vidcomic4_boss_retreat_step;
            if (near_x < pvars->unk_178 + vidcomic4_boss_edge_margin) {
                near_x = pvars->unk_178 + vidcomic4_boss_edge_margin;
            }
            if (pvars->unk_E0.x < left_x || near_x < pvars->unk_E0.x) {
                pvars->unk_E0.x = rand_range(left_x, near_x);
            }
        } else {
            near_x = self->position.x + vidcomic4_boss_retreat_step;
            if (pvars->unk_180 - vidcomic4_boss_edge_margin < near_x) {
                near_x = pvars->unk_180 - vidcomic4_boss_edge_margin;
            }
            if (pvars->unk_E0.x < near_x || right_x < pvars->unk_E0.x) {
                pvars->unk_E0.x = rand_range(near_x, right_x);
            }
        }
    } else if (mode == 2 || mode == 0 || mode == -1) {
        pvars->unk_E0.x = self->position.x < *(f32 *)hero_position ? left_x : right_x;
    }
}
/* localdecomp:end func_L32_003A4360 */
