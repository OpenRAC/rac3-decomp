#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `amoeboid_medium_init` in
 * src/levels/28_aquatos_sewers/gameplay/amoeboid_medium_update.c. Constants changed from PAL to
 * NTSC-U: 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.00392 -> 0.00272222; 0.0100531 ->
 * 0.00698132; 0.251327 -> 0.20944.
 */
#include "vu0.h"
extern f32 D_L28_001DDF40_0039CD08;
extern f32 D_L28_001DDF44_0039CD08;
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 amoeboid_medium_init_us(void *);

/* localdecomp:start func_L28_0039CD08 */
/* stores to 0x34 and 0xB8 go through a struct so sched1 sees them as not aliasing the $gp scalars */

extern u8 D_L28_001DDF70_0039CD08;
__asm__(".extern D_L28_001DDF40_0039CD08, 4");
__asm__(".extern D_L28_001DDF44_0039CD08, 4");
__asm__(".extern D_L28_001DDF70_0039CD08, 1");
extern void moby_sounds_stop(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
/* Sets up a medium amoeboid: saves its home position, movement and collision settings and 10
   health (unless already set), and starts it idle (state 3), or hidden and dormant (state 1) if
   it is waiting on linked mobys. Returns 0. */
s32 amoeboid_medium_init_us(void *self) {
    struct Moby *a0 = self;
    f32 fa, fb;
    struct AmoeboidMediumVars *st = a0->pvar;
    st->position = a0->position;
    if ((s16)a0->uid == 0) {
        st->linked_index = -1;
        st->unk_1C8 = -1;
    }
    a0->opacity = 0x70;
    a0->mode_flags |= 0x2100;
    a0->parent = 0;
    fa = D_L28_001DDF44_0039CD08 * 0.000277777785f;
    fb = D_L28_001DDF40_0039CD08 * NTSC_FRAME_TIME;
    st->walker.flags |= 5;
    st->walker.step_up = 2.0f;
    st->walker.radius = 0.75f;
    st->walker.clearance = 0.15000001f;
    st->walker.step_down = 2.0f;
    st->walker.max_slope = DEG_TO_RAD(720.0f);
    st->walker.turn_limit = DEG_TO_RAD(20.0f);
    st->walker.gravity = 0.00272222236f;
    walker_set_params(a0, fa, fb, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    st->damage.look_distance = 0x14;
    st->damage.look_height = 0xE;
    if (st->damage.max_health == 0) {
        st->damage.max_health = 10;
        st->damage.health = 10.0f;
    }
    st->damage.aim_height = 0.25f;
    st->damage.hit_sound = D_L28_001DDF70_0039CD08;
    st->damage.riftable = 1;
    st->damage.life_state = 1;
    st->damage.suckable = 0;
    moby_set_state(a0, 3, -1);
    if (a0->cur_seq != 1) moby_anim_blend_us(a0, 1, 0, 0);
    if (st->linked_index != -1 || *(unsigned long *)&st->unk_1C8 != 0xFFFFFFFFUL) {
        moby_set_state(a0, 1, -1);
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        a0->collision = 0;
        moby_sounds_stop(a0, 1);
    }
    refresh_moby_spatial_bounds_from_basis_us(a0);
    return 0;
}
/* localdecomp:end func_L28_0039CD08 */
