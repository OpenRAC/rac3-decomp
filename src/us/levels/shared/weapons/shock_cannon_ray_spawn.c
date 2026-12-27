#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003887F8 */
#include "vu0.h"
typedef struct {
    vu0_q position;             /* 0x00 */
    u8 pad_10[0x10];
    vu0_v4 velocity;           /* 0x20 */
    u8 pad_30[4];
    s32 owner;                 /* 0x34 */
    s32 life;                  /* 0x38 */
    f32 fade;                  /* 0x3C */
    u8 pad_40[0x10];
    vu0_v4 back;               /* 0x50 */
    f32 value;                 /* 0x60 */
} ShockRayVars;
extern u8 *moby_spawn_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void shock_cannon_hit_sparks_us(void *);

/* Spawns a Shock Cannon ray moby (class 0x1883) at the ray's end point, with its tail starting
   just behind the start and moving 0.13333 u a frame along the direction for 20 frames, and
   throws sparks at the end point. value is the ray's angle off the aim in radians; returns the
   moby, or 0. */
struct Moby *shock_cannon_ray_spawn_us(vu0_q *position, void *direction, vu0_q *rotation, s32 owner, f32 value)
{
    struct Moby *moby = (struct Moby *)moby_spawn_us(0x1883, 0x80);
    if (moby != 0) {
        ShockRayVars *vars = *(ShockRayVars **)&moby->pvar;
        vu0_q *pos = &*(vu0_q *)&moby->position;
        vu0_v4 back;
        moby->update_dist = 0xFF;
        moby->state = 0;
        *(u16 *)&moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->mode_flags |= 0x41;
        vec_set_length_us(&vars->velocity, direction, 0.13333334f);
        vars->position = *position;
        *(vu0_q *)&moby->position = *rotation;
        vec_set_length_us(&back, &vars->velocity, -1.5f);
        vec_add_ab(&vars->back, position, &back);
        vars->value = value;
        vars->owner = owner;
        vars->fade = 0.0500000007f;
        vars->life = 20;
        shock_cannon_hit_sparks_us(pos);
    }
    return moby;
}
/* localdecomp:end func_L01_003887F8 */
