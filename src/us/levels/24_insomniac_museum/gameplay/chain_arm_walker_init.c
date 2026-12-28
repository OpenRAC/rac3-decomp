#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `chain_arm_walker_init` in
 * src/levels/24_insomniac_museum/gameplay/museum_flame_exhibit_update.c. Constants changed from
 * PAL to NTSC-U: 0.002 -> 0.00138889; 0.0048 -> 0.00333333; 0.12 -> 0.1; 0.00698132 -> 0.00484814;
 * 0.47473 -> 0.395608.
 */
extern s32 chain_arm_walker_init_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L24_0034ABE0 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void chain_arms_create(void *);
extern void chain_arms_points_init(struct Moby *);
__asm__(".extern D_L24_001DD3DC, 4");
__asm__(".extern D_L24_001DD3E0, 4");
extern s32 museum_hover_gravity;
extern s32 museum_hover_wall_probe_radius;

/* Initialises a walker moby: fills its vars with speeds, limits and a health of 100 when unset,
 * calls walker_set_params, scales it by 0.75, runs two setup helpers, sets state 1 and returns 0. */
s32 chain_arm_walker_init_us(void *arg) {
    struct Moby *obj = arg;
    struct ChainArmWalkerVars *s = obj->pvar;
    f32 y;

    s->unk_580 = 0;
    museum_hover_gravity = 0;
    y = obj->position.z;
    museum_hover_wall_probe_radius = 0;
    s->start_z = y;
    if ((s16)obj->uid == 0x34) {
        obj->mode_flags |= 0x8000;
    }
    s->reaction.behavior = 3;
    s->reaction.probe_range = 0.5f;
    s->reaction.state = 0xE;
    s->reaction.death_sequence = 3;
    s->reaction.probe_offset = 0.5f;
    s->reaction.repel = 0.15f;
    s->reaction.no_flinch = 1;
    if (s->damage.max_health == 0) {
        s->damage.max_health = 100;
        s->damage.health = 100.0f;
    }
    s->damage.aim_height = 2.0f;
    s->walker.max_slope = DEG_TO_RAD(55.0f);
    s->walker.turn_limit = DEG_TO_RAD(85.0f);
    s->walker.gravity = 0.00138888892f;
    s->walker.stop_distance = 1.5f;
    s->walker.clearance = 4.5f;
    s->walker.radius = 6.0f;
    walker_set_params(obj, 0.00333333341f, 0.100000009f, (DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(1360.0f) * NTSC_FRAME_TIME);
    obj->scale = obj->pclass->scale * 0.75f;
    s->unk_584 = 0;
    chain_arms_create(obj);
    chain_arms_points_init(obj);
    moby_set_state(obj, 1, 0);
    if (obj->cur_seq != 0) {
        moby_anim_blend_us(obj, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L24_0034ABE0 */
