#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "pvars/obani_draco.h"

#include "vu0.h"
#include "structs/moby.h"
extern s32 obani_teleporter_init_us(struct Moby *);
extern void obani_teleporter_reset(void *);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);

/* localdecomp:start func_L21_003ADC08 */

/* On the first frame (state 0), sets up the enemy's pvars (health 25 if none is set, movement and
   effect settings), resets it and returns 1. Returns 0 on later frames. */
s32 obani_teleporter_init_us(struct Moby *a0) {
    struct ObaniTeleporterVars *s;
    if (a0->state != 0) {
        return 0;
    }
    s = a0->pvar;
    s->reaction.flags = 0;
    a0->collision = a0->pclass->collision;
    s->reaction.probe_range = 0.5f;
    s->reaction.probe_offset = 0.5f;
    s->reaction.state = 9;
    s->reaction.light_hit_sequence = 7;
    s->reaction.repel = 0.15f;
    s->reaction.behavior = 0xFF;
    s->reaction.heavy_hit_sequence = 9;
    s->reaction.death_sequence = 10;
    s->reaction.hit_speed = 0.25f;
    s->reaction.hit_up_speed = 1.0f / 60.0f;
    s->reaction.hit_acceleration = 0.0069444444961845875f;
    s->reaction.hit_fall_acceleration = 0.009722222574055195f;
    s->reaction.damping = 0.0005555555690079927f;
    s->reaction.finish_frame = 0xFF;
    s->reaction.no_flinch = 0;
    s->reaction.light_hit_key = 0;
    s->reaction.heavy_hit_key = 0;
    s->reaction.death_key = 0;
    s->reaction.death_stop_frame = 0;
    s->reaction.death_end_frame = 0;
    s->reaction.minimum_height = a0->position.z - 10.0f;
    s->reaction.heavy_hit_share = 0.8f;
    s->reaction.light_hit_share = 0.4f;
    s->walker.radius = 0.1f;
    s->walker.clearance = 0.2f;
    s->reaction.ground_snap = 1.0f;
    s->walker.step_up = 2.0f;
    s->walker.step_down = 2.0f;
    s->walker.max_slope = DEG_TO_RAD(75.0f);
    s->walker.turn_limit = DEG_TO_RAD(180.0f);
    s->walker.gravity = 0.0027222223579883575f;
    s->walker.stop_distance = 1.0f;
    s->damage.aim_height = 1.0f;
    s->damage.life_state = 1;
    s->damage.hit_sound = 0;
    s->damage.suckable = 0;
    s->damage.riftable = 0;
    s->damage.infected = 0;
    if (s->damage.max_health == 0 || s->damage.health <= 0.0f) {
        s->damage.max_health = 25;
        s->damage.health = 25.0f;
    }
    if (s->damage.damage == 0) {
        s->damage.damage = 2;
    }
    s->damage.look_distance = 0x28;
    s->damage.look_height = 0x60;
    if (a0->cur_seq != 0) {
        moby_anim_blend_us(a0, 0, 0, 0);
    }
    obani_teleporter_reset(a0);
    return 1;
}
/* localdecomp:end func_L21_003ADC08 */
