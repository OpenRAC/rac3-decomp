#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003E3C90 */

extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, u8 *);
extern f32 rand_angle(void);

/* Spawns a shot moby (class 0x1EC4) from parent at pos with the given velocity and returns it,
   or 0. lifetime is in frames, coll_mask goes to the collision line test, scale multiplies the
   class size and gravity is added to the vertical speed each frame. */
struct Moby *glow_shot_spawn(u8 *parent, vu0_q *pos, vu0_q *velocity, f32 damage, s32 damage_flags, s32 lifetime, s32 coll_mask, f32 scale, f32 gravity)
{
    struct Moby *moby = moby_spawn(0x1EC4, 0x80);
    struct GlowShotVars *vars;
    vu0_q velocity_copy;

    if (moby != 0) {
        moby_follow_parent(moby, parent);
        moby->state = 0;
        moby->update_dist = moby->draw_dist = 0xFF;
        vars = moby->pvar;
        *(vu0_q *)&moby->position = *pos;
        velocity_copy = *velocity;
        vars->damage_flags = damage_flags;
        *(vu0_q *)&vars->velocity_copy = velocity_copy;
        *(u8 * *)&vars->owner = parent;
        vars->angle = rand_angle();
        vars->damage = damage;
        vars->light_slot = -1;
        vars->age = 0;
        moby->scale = moby->pclass->scale * scale;
        vars->lifetime = lifetime;
        vars->gravity = gravity;
        vars->coll_mask = coll_mask;
        moby->collision = 0;
    }
    return moby;
}
/* localdecomp:end func_L07_003E3C90 */
