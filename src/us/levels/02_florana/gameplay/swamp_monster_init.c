#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `swamp_monster_init`. Constants changed from PAL to NTSC-U: 0.0024 ->
 * 0.00166667; 0.04 -> 0.0333333; 0.00251327 -> 0.00174533; 0.0418879 -> 0.0349066.
 */
void moby_sounds_stop(void *, s32);
void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L02_003503C0 */
extern void moby_sounds_stop(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Initialises a walker-type moby: fills its state block with default movement and animation
 * parameters, calls walker_set_params and moby_set_state, stops its sounds, and starts animation
 * 0xE. Returns 0. */
s32 swamp_monster_init_us(struct Moby *a0)
{
    struct SwampMonsterVars *p;
    f32 zero = 0.0f;

    a0->position.z = a0->position.z - zero;
    a0->collision = 0;
    a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
    p = a0->pvar;
    moby_sounds_stop(a0, 1);
    p->probe_range = 0.5f;
    p->behavior = 3;
    p->state = 0xB;
    p->probe_offset = 0.5f;
    p->light_hit_key = 1;
    p->heavy_hit_key = 1;
    p->light_hit_sequence = 3;
    p->repel = 0.15f;
    p->finish_frame = 0x1C;
    p->death_key = 0;
    p->death_sequence = 0x10;
    p->walker_radius = 0.7f;
    p->clearance = 3.0f;
    p->gravity = zero;
    p->step_up = 1.0f;
    p->step_down = 1.0f;
    p->max_slope = DEG_TO_RAD(90.0f);
    p->turn_limit = DEG_TO_RAD(20.0f);
    p->heavy_hit_sequence = 3;
    walker_set_params(a0, 0.00166666671f, 0.0333333351f, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 5;
        p->damage.health = 5.0f;
    }
    p->damage.hit_sound = 1;
    p->damage.aim_height = 2.0f;
    p->damage.suckable = 0;
    a0->scale = a0->pclass->scale * 1.5f;
    p->damage.life_state = 1;
    moby_set_state(a0, 1, 0);
    if (a0->cur_seq != 0xE) {
        moby_anim_blend_us(a0, 0xE, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003503C0 */
