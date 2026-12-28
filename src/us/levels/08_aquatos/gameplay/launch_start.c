#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

typedef struct LaunchState {
    /* 0x00 */ f32 direction[4];
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 radius;
    /* 0x1C */ f32 height;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ s32 flags;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ s16 lifetime;
    /* 0x2E */ u8 pad2E[0x0E];
    /* 0x3C */ u8 active;
    /* 0x3D */ u8 pad3D;
    /* 0x3E */ s16 delay;
    /* 0x40 */ f32 heading;
    /* 0x44 */ s32 age;
} LaunchState;

/* localdecomp:start func_L08_004295F0 */
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern s32 moby_damage_record_us(u8 *);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);

/* Starts a launch in a record: sets its direction from the angle and radius, resets age and delay
 * with a lifetime of 300, checks the moby's damage record, and starts the given animation with the
 * matching blend call. */
void launch_start_us(struct Moby *m, LaunchState *p, s32 animation, s32 flags, s32 frames, f32 angle)
{
    s32 effect;
    s32 active;
    p->direction[0] = fast_cos_us(angle) * p->radius;
    p->direction[1] = fast_sin_us(angle) * p->radius;
    p->direction[2] = p->height;
    p->direction[3] = 1.0f;
    {
        f32 heading = angle_add_us(angle, DEG_TO_RAD(180.0f));
        s16 lifetime = 300;
        active = 1;
        p->age = 0;
        p->delay = 0;
        p->heading = heading;
        p->lifetime = lifetime;
        p->active = active;
    }
    effect = moby_damage_record_us(m);
    if (effect && *(f32 *)effect == 0.0f) {
        p->flags |= 0x20;
        m->collision = 0;
    }
    if (p->flags & 2)
        moby_anim_blend_flags(m, animation, frames, flags, active);
    else
        moby_anim_blend_us(m, animation, frames, flags);
}
/* localdecomp:end func_L08_004295F0 */
