#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"

extern void vec_scale_us(void *, void *, f32);
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(void *);

/* localdecomp:start func_U_L01_0046C788 */
typedef struct {
    u32 *colors;
    s16 *sizes;
    s16 *frames;
    s16 lastSegment;
    u8 padE[2];
    u16 duration;
    u8 pad12[2];
    f32 drag;
} ParticlePath;

typedef struct {
    vu0_v4 vel;
    ParticlePath *path;
    s16 segment;
    u8 pad16[2];
    u8 spinStep;
} PathState;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 spin;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    PathState st;
} PathParticle;

extern u32 colour_lerp_forward(u32, u32, f32);

/* Update of particle type 0x56, a keyframed particle: damps and moves it, and lerps its color and
   size between the keys of its animation by age. Frees it when its timer runs out. */
void particle_keyframe_update_us(PathParticle *o)
{
    PathState *p;
    ParticlePath *path;
    s32 t;
    f32 f;

    p = &o->st;
    path = p->path;
    vec_scale_us(&p->vel, &p->vel, path->drag);
    vec_add_ab(&o->pos, &o->pos, &p->vel);
    o->spin = o->spin + p->spinStep;
    t = (s16)(path->duration - o->life);
    if (path->frames[p->segment + 1] < t && p->segment < path->lastSegment) {
        p->segment = p->segment + 1;
    }
    f = (f32)(t - path->frames[p->segment]) / (f32)(path->frames[p->segment + 1] - path->frames[p->segment]);

    o->color = colour_lerp_forward(path->colors[p->segment], path->colors[p->segment + 1], f);
    o->size = ((f32)path->sizes[p->segment] + f * (f32)(path->sizes[p->segment + 1] - path->sizes[p->segment])) * 1000.0f;

    if (timer_tick_short_us(&o->life) != 0) {
        particle_free_us(o);
    }
}
/* localdecomp:end func_U_L01_0046C788 */
