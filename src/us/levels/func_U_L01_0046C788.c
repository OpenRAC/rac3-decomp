#include "common.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_0046FE60. */
extern void func_003886E8(void *, void *, f32);
extern s32 func_003883C8(s16 *);
extern void func_003C7CE0(void *);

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

extern u32 func_L01_00444338(u32, u32, f32);

void func_U_L01_0046C788(PathParticle *o)
{
    PathState *p;
    ParticlePath *path;
    s32 t;
    f32 f;

    p = &o->st;
    path = p->path;
    func_003886E8(&p->vel, &p->vel, path->drag);
    vec_add_ab(&o->pos, &o->pos, &p->vel);
    o->spin = o->spin + p->spinStep;
    t = (s16)(path->duration - o->life);
    if (path->frames[p->segment + 1] < t && p->segment < path->lastSegment) {
        p->segment = (u16)p->segment + 1;
    }
    f = (f32)(t - path->frames[p->segment]) / (f32)(path->frames[p->segment + 1] - path->frames[p->segment]);

    o->color = func_L01_00444338(path->colors[p->segment], path->colors[p->segment + 1], f);
    o->size = ((f32)path->sizes[p->segment] + f * (f32)(path->sizes[p->segment + 1] - path->sizes[p->segment])) * 1000.0f;

    if (func_003883C8(&o->life) != 0) {
        func_003C7CE0(o);
    }
}
/* localdecomp:end func_U_L01_0046C788 */
