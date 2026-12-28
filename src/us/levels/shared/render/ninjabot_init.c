#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 rand_below_us(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
#include "vu0.h"
extern s32 ninjabot_init_us(struct Moby *);

/* localdecomp:start func_L06_0034ECC8 */
extern void moby_set_variant_colors(void *);
extern void moby_sounds_stop(void *, s32);
/* Sets up a new Ninjabot: remembers its start position, fills in its hit reaction and movement
   settings, gives it 20 health if none is set, picks at random one of three values for +0x176
   (255 makes it blow up as soon as its health runs out), and chooses the starting state from the
   flags in its pvars. Returns 0. */
s32 ninjabot_init_us(struct Moby *a) {
    struct NinjabotVars *d = a->pvar;
    { vu0_q t = *(vu0_q *)&a->position;
      *(vu0_q *)&d->unk_910 = t;
      d->reaction.state = 41; }
    d->reaction.probe_range = 0.5f;
    d->reaction.behavior = 3;
    d->reaction.probe_offset = 0.5f;
    d->reaction.repel = 0.15f;
    d->reaction.light_hit_sequence = 22;
    d->reaction.heavy_hit_sequence = 24;
    d->reaction.death_sequence = 26;
    if (!rand_below_us(3)) d->reaction.death_sequence = 25;
    else if (!rand_below_us(2)) d->reaction.death_sequence = 255;
    if (d->reaction.death_sequence == 25) {
        d->reaction.death_end_frame = 12; d->reaction.death_stop_frame = 7;
        d->reaction.hit_speed = 0.9166666865f;
        d->reaction.hit_up_speed = 0.21666668f;
        d->reaction.hit_acceleration = 0.21666668f;
        d->reaction.hit_fall_acceleration = 0.21666668f;
    }
    d->walker.boundary_path = d->unk_97C;
    d->reaction.no_flinch = 1; d->reaction.checks_ground = 1;
    d->walker.radius = 0.65f; d->walker.clearance = 0.2f;
    d->walker.step_up = 0.5f; d->walker.step_down = 1.5f;
    d->walker.max_slope = DEG_TO_RAD(87.0f); d->walker.turn_limit = DEG_TO_RAD(20.0f);
    d->walker.gravity = 0.0027222223f;
    walker_set_params(a, 0.005f, 0.13333334f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    d->damage.look_distance = 20; d->damage.look_height = 14;
    if (!d->damage.max_health) { d->damage.max_health = 20; d->damage.health = 20.0f; }
    d->damage.life_state = 1; d->damage.hit_sound = 0; d->damage.suckable = 0; d->damage.aim_height = 1.0f;
    moby_set_variant_colors(a);
    d->unk_934 = -1;
    moby_set_state(a, 1, 0);
    if (a->cur_seq) moby_anim_blend_us(a, 0, 0, 0);
    if (d->unk_94C) {
        moby_set_state(a, 31, -1);
        if (a->cur_seq != 5) moby_anim_blend_us(a, 5, 0, 4);
    }
    if (d->unk_954) {
        if (a->cur_seq != 6) moby_anim_blend_us(a, 6, 0, 6);
        moby_set_state(a, 4, -1);
    }
    if (d->unk_950 != -1) {
        moby_set_state(a, 5, -1);
        if (a->cur_seq != 6) moby_anim_blend_us(a, 6, 0, 10);
    }
    if (d->unk_958) {
        a->collision = 0;
        a->mode_flags = (a->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(a, 1);
        moby_set_state(a, 37, 5);
    }
    return 0;
}
/* localdecomp:end func_L06_0034ECC8 */
