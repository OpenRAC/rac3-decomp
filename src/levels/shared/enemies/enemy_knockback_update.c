#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00454370 */
extern s32 level_custom_gravity;
extern void moby_volume_flames(void *a0, void *a1, s32 a2);
extern void moby_volume_spray_textured(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0, f32 f12);
extern void moby_volume_spray(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1);
extern void moby_burn_particles_tinted(void *a0, void *a1, s32 a2);
extern s32 moby_knockback_step(void *a0, struct HitReaction *a1);
extern s32 moby_knockback_step_gravity(void *a0, struct HitReaction *a1);

/*
 * Runs one frame of the hit block that enemy_take_hit fills: applies the effect kind and, for
 * states 0 to 2, the knockback motion. Returns that motion's flags and ends the effect when bit 2
 * is set.
 */
s32 enemy_knockback_update(struct Moby *moby, struct HitReaction *hit_block) {
    s32 flags = 0;
    if (hit_block->effect == 1 && hit_block->effect_amount != 0) {
        moby_volume_flames(moby, &hit_block->velocity, hit_block->effect_amount);
    }
    if (hit_block->effect == 2 && hit_block->effect_amount != 0) {
        moby_volume_spray_textured(moby, &hit_block->velocity, hit_block->effect_amount, 0x4F804020, 10, 16, 94, 0, 0, 1.2f);
    }
    if (hit_block->effect == 3 && hit_block->effect_amount != 0) {
        moby_volume_spray(moby, &hit_block->velocity, hit_block->effect_amount, 0x4F804020, 2, 3);
    }
    if (hit_block->effect == 4 && hit_block->effect_amount != 0) {
        moby_burn_particles_tinted(moby, &hit_block->velocity, hit_block->effect_amount);
    }
    switch (hit_block->mode) {
    case 0:
    case 1:
    case 2:
        if (level_custom_gravity == 0) {
            flags = moby_knockback_step(moby, hit_block);
        } else {
            flags = moby_knockback_step_gravity(moby, hit_block);
        }
        break;
    }
    if (flags & 2) {
        hit_block->effect = 0;
    }
    return flags;
}
/* localdecomp:end func_L01_00454370 */
