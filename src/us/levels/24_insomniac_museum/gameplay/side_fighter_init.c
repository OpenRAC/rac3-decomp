#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `side_fighter_init` in
 * src/levels/24_insomniac_museum/gameplay/side_fighter_face_attack_dir.c. Constants changed from
 * PAL to NTSC-U: 0.00392 -> 0.00272222; 0.004 -> 0.00277778; 0.16 -> 0.133333; 0.0100531 ->
 * 0.00698132; 0.251327 -> 0.20944.
 */
#include "vu0.h"

/* localdecomp:start func_L24_00356600 */
#include "vu0.h"
extern s32 D_L24_001E0FF0_00356600;
extern s32 D_L24_001E0FF4_00356600;
extern s32 D_L24_001E0FF8_00356600;
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void side_fighter_set_trail_colors(struct Moby *);

/* Initialises a walker moby: scales it by 0.9, clears three globals, saves its position, fills its
 * vars with speeds and limits and a health of 100 when unset, calls walker_set_params, sets state 1
 * and returns 0. */
s32 side_fighter_init_us(struct Moby *obj) {
    struct SideFighterVars *s = obj->pvar;

    obj->scale = obj->pclass->scale * 0.9f;
    D_L24_001E0FF0_00356600 = 0;
    D_L24_001E0FF4_00356600 = 0;
    D_L24_001E0FF8_00356600 = 0;
    *(vu0_q *)&s->start_position = *(vu0_q *)&obj->position;
    s->reaction.state = 9;
    s->reaction.behavior = 3;
    s->reaction.heavy_hit_share = 0.5f;
    s->walker.clearance = 0.5f;
    s->reaction.light_hit_share = 0.01f;
    s->reaction.light_hit_sequence = 8;
    s->reaction.death_sequence = 9;
    *(s32 *)&s->reaction.special_scale = 0;
    s->walker.radius = 0.7f;
    s->walker.step_up = 0.5f;
    s->walker.step_down = 1.0f;
    s->walker.max_slope = DEG_TO_RAD(45.0f);
    s->walker.turn_limit = DEG_TO_RAD(20.0f);
    s->walker.gravity = 0.00272222236f;
    walker_set_params(obj, 0.00277777785f, 0.13333334f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    if (s->damage.max_health == 0) {
        s->damage.max_health = 100;
        s->damage.health = 100.0f;
    }
    s->damage.hit_sound = 0;
    s->damage.aim_height = 2.0f;
    side_fighter_set_trail_colors(obj);
    s->unk_8E4 = -1;
    moby_set_state(obj, 1, 0);
    if (obj->cur_seq != 0) {
        moby_anim_blend_us(obj, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L24_00356600 */
