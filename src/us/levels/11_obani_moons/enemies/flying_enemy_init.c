#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `flying_enemy_init` in
 * src/levels/11_obani_moons/enemies/flying_enemy_glow_draw.c. Constants changed from PAL to
 * NTSC-U: 0.0064 -> 0.00444444; 0.06 -> 0.05; 0.0100531 -> 0.00698132; 0.251327 -> 0.20944.
 */
extern s32 flying_enemy_init_us(struct Moby *);

/* localdecomp:start func_L11_003A28A8 */
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Initialises a walker moby: sets its colour, saves its position, fills in vars (health-like
 * counters, speeds, angles), calls walker_set_params, then moby_set_state 1 and returns 0. */
s32 flying_enemy_init_us(struct Moby *a0)
{
    struct FlyingEnemyVars *v;
    vu0_v4 m[4];

    a0->glow_color = 0x7F7F1010;
    v = a0->pvar;
    v->position = a0->position;
    gravity_direction_us(&a0->position, m, 0);
    matrix_align_to_down(a0->matrix, &m[0], &m[1]);
    v->reaction.state = 0xA;
    v->reaction.behavior = 3;
    v->reaction.finish_frame = 0xFF;
    v->reaction.probe_range = 0.5f;
    v->reaction.repel = 0.15f;
    v->reaction.probe_offset = 0.5f;
    v->reaction.no_flinch = 1;
    v->reaction.light_hit_key = 0;
    v->reaction.heavy_hit_key = 0;
    v->reaction.death_key = 0;
    a0->mode_flags |= 0x100;
    v->walker.gravity = 0.0f;
    v->walker.flags |= 1;
    v->walker.radius = 0.45f;
    v->walker.clearance = 0.5f;
    v->walker.step_up = 0.5f;
    v->walker.step_down = 60.0f;
    v->walker.max_slope = DEG_TO_RAD(75.0f);
    v->walker.turn_limit = DEG_TO_RAD(20.0f);
    walker_set_params(a0, 0.00444444455f, 0.0500000045f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 0x14;
    v->damage.look_height = 0xE;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 1;
        v->damage.health = 1.0f;
    }
    v->damage.hit_sound = 1;
    v->damage.life_state = 1;
    v->damage.aim_height = 0.75f;
    moby_set_state(a0, 1, 0);
    if (a0->cur_seq != 0) {
        moby_anim_blend_us(a0, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L11_003A28A8 */
