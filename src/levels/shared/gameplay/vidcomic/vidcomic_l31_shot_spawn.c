#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L31_003A12B0 */
extern s32 vidcomic_shot_lifetime_base;
extern struct Moby *moby_spawn(s32, s32);
extern void moby_set_state(void *, s32, s32);


/* Spawns a vid-comic shot (class 0x18C5) at a position with a velocity, an acceleration taken
   from x and z of accel, four colors, a primary flag, a damage value, a fragment speed and a
   scale. Returns the moby, or 0. */
struct Moby *vidcomic_l31_shot_spawn(VidcomicL31ShotSpawnSource *source, void *velocity, void *position, f32 *accel, s32 color_a0, s32 color_a1, s32 color_b0, s32 color_b1, s32 is_primary,
                      f32 damage, f32 fragment_speed, f32 scale) {
    struct Moby *moby = moby_spawn(0x18C5, 0x80);
    if (moby != 0) {
        struct VidcomicShotVars *vars;
        s32 lifetime;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        vars = moby->pvar;
        moby->light = source->light;
        *(vu0_q *)&moby->position = *(vu0_q *)position;
        *(vu0_q *)&vars->vel = *(vu0_q *)velocity;
        lifetime = (vidcomic_shot_lifetime_base * 5 + 2) / 6;
        vars->unk_20 = accel[0];
        vars->unk_24 = accel[2];
        vars->scale = scale;
        vars->damage = damage;
        vars->source = source;
        vars->fragment_speed = fragment_speed;
        vars->is_primary = is_primary;
        vars->color_a0 = color_a0;
        vars->color_a1 = color_a1;
        vars->color_b0 = color_b0;
        vars->color_b1 = color_b1;
        vars->sound_slot = -1;
        vars->light_handle = -1;
        vars->hit_moby = 0;
        *(s32 *)&vars->unk_58 = 0;
        *(s32 *)&vars->unk_5C = 0;
        vars->lifetime = lifetime;
        moby_set_state(moby, 0, -1);
    }
    return moby;
}
/* localdecomp:end func_L31_003A12B0 */
