#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 obani_trooper_init_us(struct Moby *);

/* localdecomp:start func_L11_003A9580 */
extern vu0_v4 D_L11_001E84E0_003A9580;
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Initialises a walking moby: sets its rotation matrix, drops its position back to a safe point if
 * coll_line finds a wall behind it, and fills its walker parameter block (state and speed fields)
 * with defaults. */
s32 obani_trooper_init_us(struct Moby *a0)
{
    struct ObaniTrooperVars *v = a0->pvar;
    vu0_v4 m[4];
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 m2[4];
    vu0_q qp, qa, qb;

    gravity_direction_us(&a0->position, m, 0);
    matrix_align_to_down(a0->matrix, &m[0], &m[1]);
    a0->bangles = 0xFF;
    vec_set_length_us(&a, &a0->matrix[2], 0.5f);
    vec_set_length_us(&b, &a0->matrix[2], -4.0f);
    /* a + pos and b + pos with one load of the position (VU0) */
    __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(a0->position));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qp));
    __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qa));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qp));
    __asm__("sqc2 %1, %0" : "=m"(b) : "j"(qb));
    if (coll_line_us(&a, &b, 2, a0, 0) != 0) {
        a0->position = D_L11_001E84E0_003A9580;
        gravity_direction_us(&a0->position, m2, 0);
        matrix_align_to_down(a0->matrix, &m2[0], &m2[1]);
    }
    v->position = a0->position;
    v->reaction.state = 0xB;
    v->reaction.finish_frame = 0xFF;
    v->reaction.probe_range = 0.5f;
    v->reaction.probe_offset = 0.1f;
    v->reaction.no_flinch = 1;
    v->reaction.light_hit_key = 0;
    v->reaction.heavy_hit_key = 0;
    v->reaction.repel = 0.15f;
    v->reaction.death_key = 0;
    v->reaction.behavior = 3;
    a0->mode_flags |= 0x100;
    v->walker.radius = 0.5f;
    v->walker.clearance = 0.1f;
    v->walker.step_up = 0.75f;
    v->walker.step_down = 1.25f;
    v->walker.max_slope = DEG_TO_RAD(89.0f);
    v->walker.turn_limit = DEG_TO_RAD(20.0f);
    v->walker.gravity = 0.0027222224f;
    walker_set_params(a0, 0.0044444446f, 0.10000001f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 0x14;
    v->damage.look_height = 0xE;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 10;
        v->damage.health = 10.0f;
    }
    v->damage.hit_sound = 1;
    v->damage.life_state = 1;
    v->damage.suckable = 0;
    v->damage.aim_height = 1.0f;
    moby_set_state(a0, 2, 0);
    if (a0->cur_seq != 0) {
        moby_anim_blend_us(a0, 0, 0, 0);
    }
    if (v->map_path_index2 != -1) {
        moby_set_state(a0, 9, -1);
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 10);
        }
    } else if (v->unk_2EC == 0) {
        moby_set_state(a0, 10, -1);
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 10);
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003A9580 */
