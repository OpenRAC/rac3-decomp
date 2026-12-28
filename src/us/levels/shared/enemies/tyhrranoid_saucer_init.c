#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/enemies_types.h"
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 tyhrranoid_saucer_init_us(void *);

/* localdecomp:start func_L01_003A4E70 */
/* Initializes the saucer's private data (saves its start position and yaw, sets movement, health
   and timer defaults) and enters its first state. Returns 0. */
s32 tyhrranoid_saucer_init_us(void *arg) {
    extern f32 rand_angle_us(void);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern void tyhrranoid_saucer_park(struct Moby *);
    extern void moby_set_state(TyhrranoidSaucerUpdateView *, int, int);
    struct Moby *m = arg;
    struct TyhrranoidSaucerVars *v = m->pvar;
    SaucerHandlerVtable *t;
    m->scale = m->pclass->scale;
    v->point2 = m->position;
    v->rotation_z = m->rotation.z;
    v->phase = rand_angle_us();
    v->reaction.state = 0x11;
    v->reaction.repel = 0.15f;
    v->reaction.no_flinch = 1;
    v->reaction.death_key = 0;
    v->reaction.behavior = 4;
    v->reaction.light_hit_sequence = 4;
    v->reaction.heavy_hit_sequence = 4;
    v->walker.flags |= 4;
    v->reaction.probe_range = 0.5f;
    v->reaction.probe_offset = 0.5f;
    v->reaction.light_hit_key = 2;
    v->reaction.heavy_hit_key = 2;
    v->reaction.finish_frame = 255;
    v->walker.radius = 1.1f;
    v->walker.clearance = 0.05f;
    v->walker.step_up = 0.5f;
    v->walker.step_down = 1.0f;
    v->walker.max_slope = DEG_TO_RAD(45.0f);
    v->walker.turn_limit = DEG_TO_RAD(20.0f);
    v->walker.gravity = 0.00272222236f;
    walker_set_params(m, 0.00166666671f, 0.13333334f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->damage.look_distance = 20;
    v->damage.look_height = 14;
    if (v->damage.max_health == 0) {
        v->damage.max_health = 4;
        v->damage.health = 4.0f;
    }
    v->damage.aim_height = 0.75f;
    v->damage.team = 1;
    v->damage.life_state = 1;
    v->damage.hit_sound = 0;
    v->damage.suckable = 0;
    v->unk_31C = 0;
    v->timer_358 = -1;
    v->counter = 0;
    v->damage.swallowed = 0;
    v->damage.infected = 0;
    v->timer_2E0 = 0;
    v->timer_2E4 = 0;
    v->unk_2E8 = 0;
    v->goal = 0;
    v->timer_30C = 0;
    if (v->unk_240 > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        v->unk_240 = -1;
        if (m->cur_seq) moby_anim_blend_us(m, 0, 0, 0);
        v->unk_24E = 15;
        v->unk_24F = 5;
        t->unk_00(m);
    } else if (v->unk_3A8) {
        tyhrranoid_saucer_park(m);
    } else {
        moby_set_state((TyhrranoidSaucerUpdateView *)m, 2, 0);
        if (m->cur_seq) moby_anim_blend_us(m, 0, 0, 0);
        if (v->unk_310) moby_set_state((TyhrranoidSaucerUpdateView *)m, 1, -1);
        if (v->path_index != -1) moby_set_state((TyhrranoidSaucerUpdateView *)m, 3, -1);
    }
    return 0;
}
/* localdecomp:end func_L01_003A4E70 */
