#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `small_carrier_init` in src/levels/01_veldin/weapons/small_carrier_update.c.
 * Constants changed from PAL to NTSC-U: 0.0004 -> 0.000277778; 0.02 -> 0.0166667; 0.00392 ->
 * 0.00272222.
 */
extern struct MapPathTable *map_path_table_veldin_us[];
extern int small_carrier_init_us(void *);

/* localdecomp:start func_L01_003BC160 */
#include "vu0.h"
extern f32 rand_angle_us(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Initialises a walker moby: sets its state-flag bytes and movement tuning, calls
 * walker_set_params, snaps it to the start of its route if it has one, then calls moby_set_state
 * with state 1. Returns 0. */
int small_carrier_init_us(void *arg) {
    struct Moby *m = arg;
    SmallCarrierInitVars *p = (SmallCarrierInitVars *)m->pvar;
    m->scale = m->pclass->scale;
    p->angle = rand_angle_us();
    m->bangles = 0x1F;
    p->reaction.probe_range = 0.5f;
    p->reaction.no_flinch = 1;
    p->reaction.light_hit_sequence = 2;
    p->reaction.behavior = 0xFF;
    p->reaction.heavy_hit_sequence = 2;
    p->reaction.light_hit_key = 2;
    p->reaction.heavy_hit_key = 2;
    p->reaction.death_key = 0;
    p->reaction.probe_offset = 0.5f;
    p->walker.step_down = 1.0f;
    p->reaction.state = 8;
    p->reaction.repel = 0.15f;
    p->reaction.finish_frame = 0xFF;
    p->walker.radius = 0.9f;
    p->walker.clearance = 0.05f;
    p->walker.step_up = 0.5f;
    p->walker.max_slope = DEG_TO_RAD(45.0f);
    p->walker.turn_limit = DEG_TO_RAD(20.0f);
    p->walker.flags |= 4;
    p->walker.gravity = 0.00272222236f;
    walker_set_params(m, p->unk_338 * 0.000277777785f, p->unk_334 * NTSC_FRAME_TIME,
                      p->unk_338 * DEG_TO_RAD(1.0f) * 0.000277777785f, p->unk_334 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 4;
        p->damage.health = 4.0f;
    }
    p->damage.aim_height = 0.75f;
    p->damage.team = 2;
    p->damage.hit_sound = 1;
    p->damage.life_state = 1;
    p->damage.suckable = 0;
    p->damage.riftable = 0;
    if (p->map_path_index != -1) {
        vu0_v4 *b = (vu0_v4 *)map_path_table_veldin_us[p->map_path_index];
        vu0_v4 up;
        vu0_v4 d;
        vu0_v4 out;
        m->position = b[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (p->unk_32E == 0) vec_sub_ba(&d, &b[*(s32 *)b], &b[1]);
        else vec_sub_ab(&d, &b[1], &b[*(s32 *)b]);
        vec3_cross_us(&out, &d, &up);
        m->rotation.z = fast_atan2_us(out.x, out.y);
        p->rot = m->rotation;
    }
    p->damage.swallowed = 0;
    p->damage.infected = 0;
    p->unk_32C = 0;
    p->unk_330 = 0;
    if (p->unk_240 > 0) {
        SmallCarrierInitIface *r = class_vtable_get_kind0(0x19E1, 0x6C);
        p->unk_240 = -1;
        if (m->cur_seq != 1) moby_anim_blend_us(m, 1, 0, 0);
        p->unk_24E = 7;
        p->unk_24F = 2;
        r->unk_00(m);
    } else {
        moby_set_state(m, 1, 0);
    }
    return 0;
}
/* localdecomp:end func_L01_003BC160 */
