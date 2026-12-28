#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 zapper_init_us(struct Moby *);

/* localdecomp:start func_L05_003C0858 */
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(struct Moby *a0, s32 a1, s32 a2);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern vu0_v4 collision_hit_point_us[];

/* Sets up a new zapper enemy: snaps it to the surface under it if flying, fills in its movement,
   health and collision settings and picks its first state. Always returns 0. */
s32 zapper_init_us(struct Moby *m) {
    struct ZapperVars *v;
    vu0_v4 a;
    vu0_v4 b;
    s32 f;

    m->glow_color = 0x7F107F10;
    v = m->pvar;
    v->position2 = m->position;
    v->rotation = m->rotation;
    if (v->unk_2F4 != 0) {
        m->mode_flags |= 0x100;
        vec_set_length_us(&a, &m->matrix[2], -2.0f);
        vec_set_length_us(&b, &m->matrix[2], 0.5f);
        vec_add_ba(&b, &b, &m->position);
        vec_add_ba(&a, &a, &m->position);
        if (coll_line_us(&b, &a, 0, m, 0) != 0) {
            m->position = collision_hit_point_us[0];
            matrix_align_to_down(m->matrix, &collision_hit_point_us[2], 0);
        }
    }
    f = v->move_flags;
    v->position = m->position;
    v->reaction.probe_range = 0.5f;
    v->reaction.state = 0xB;
    v->reaction.behavior = 3;
    v->reaction.no_flinch = 1;
    v->reaction.probe_offset = 0.5f;
    v->reaction.repel = 0.15f;
    v->reaction.finish_frame = 0xFF;
    v->move_flags = f | 1;
    v->walker_radius = 0.45f;
    v->clearance = 0.1f;
    v->reaction.light_hit_key = 0;
    v->reaction.heavy_hit_key = 0;
    v->reaction.death_key = 0;
    v->step_up = 1.0f;
    v->step_down = 60.0f;
    v->max_slope = DEG_TO_RAD(120.0f);
    v->turn_limit = DEG_TO_RAD(20.0f);
    v->unk_9C = 0;
    if (v->unk_2F4 == 0) {
        v->move_flags = f | 5;
    }
    walker_set_params(m, 0.0044444445f, 0.083333336f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 0x14;
    v->damage.look_height = 0xE;
    if (v->damage.max_health == 0) {
        v->damage.health = 1.0f;
        v->damage.max_health = 1;
    }
    v->damage.hit_sound = 1;
    v->damage.life_state = 1;
    v->damage.aim_height = 0.75f;
    moby_set_state(m, 3, 0);
    if (m->cur_seq != 3) {
        moby_anim_blend_us(m, 3, 0, 0);
    }
    if (v->map_path_index != -1) {
        moby_set_state(m, 1, -1);
    }
    return 0;
}
/* localdecomp:end func_L05_003C0858 */
