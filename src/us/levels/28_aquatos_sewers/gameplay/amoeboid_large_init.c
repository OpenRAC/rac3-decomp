#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `amoeboid_large_init` in
 * src/levels/28_aquatos_sewers/gameplay/amoeboid_large_update.c. Constants changed from PAL to
 * NTSC-U: 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.00392 -> 0.00272222; 0.0100531 ->
 * 0.00698132; 0.251327 -> 0.20944.
 */
#include "vu0.h"
extern s32 amoeboid_large_init_us(void *);

/* localdecomp:start func_L28_0039E8B8 */
extern f32 amoeboid_large_walk_speed_us;
extern f32 amoeboid_large_walk_accel_us;
extern u8 amoeboid_large_spray_end_color_a;
__asm__(".extern D_L28_001DE080, 4");
__asm__(".extern D_L28_001DE084, 4");
__asm__(".extern D_L28_001DE0B0, 1");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);

/* Initializes a walker moby: copies its position into vars, sets flags and tuning floats, calls
 * walker_set_params, sets state 3 and animation 1, and if it was saved as active switches to state
 * 1 and moby_sounds_stop; returns 0. */
s32 amoeboid_large_init_us(void *self) {
    struct Moby *a0 = self;
    f32 fa, fb;
    struct AmoeboidLargeVars *st = a0->pvar;
    st->position = a0->position;
    if ((s16)a0->uid == 0) {
        st->linked_index = -1;
        st->unk_2F8 = -1;
    }
    a0->opacity = 0x70;
    a0->mode_flags |= 0x2100;
    a0->parent = 0;
    st->reaction.state = 8;
    st->reaction.finish_frame = 0xFF;
    st->reaction.behavior = 1;
    st->reaction.no_flinch = 1;
    st->reaction.light_hit_key = 0;
    st->reaction.heavy_hit_key = 0;
    st->reaction.death_key = 0;
    fa = amoeboid_large_walk_accel_us * 0.000277777785f;
    fb = amoeboid_large_walk_speed_us * NTSC_FRAME_TIME;
    st->walker.flags |= 5;
    st->reaction.probe_range = 0.5f;
    st->reaction.repel = 0.15000001f;
    st->walker.step_up = 2.0f;
    st->reaction.probe_offset = 0.5f;
    st->walker.radius = 1.0f;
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
    st->damage.hit_sound = amoeboid_large_spray_end_color_a;
    st->damage.life_state = 1;
    st->damage.suckable = 0;
    moby_set_state(a0, 3, -1);
    if (a0->cur_seq != 1) moby_anim_blend_us(a0, 1, 0, 0);
    if (st->linked_index != -1 || *(unsigned long *)&st->unk_2F8 != 0xFFFFFFFFUL) {
        moby_set_state(a0, 1, -1);
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        a0->collision = 0;
        moby_sounds_stop(a0, 1);
    }
    refresh_moby_spatial_bounds_from_basis_us(a0);
    return 0;
}
/* localdecomp:end func_L28_0039E8B8 */
