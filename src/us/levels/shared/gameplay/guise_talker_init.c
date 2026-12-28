#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L22_003B4E48 */
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern struct GuiseTalkerSpentRecord D_L22_00236640_003B4E48;
extern u8 moby_kill_counts_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

/* Initializes the talking creature: sets its draw and collision values, fills its pvars (turning,
   movement, damage and conversation settings), marks it already beaten if the level's kill table
   says so, creates the moby it holds when one is asked for, and picks the starting state. Always
   returns 0. */
s32 guise_talker_init_us(struct Moby *m) {
    struct GuiseTalkerVars *p;
    s32 id, b, c;

    m->update_dist = 64;
    m->scale = m->pclass->scale * 1.25f;
    p = m->pvar;
    if (rand_below_us(2)) {
        m->mode_flags |= 0x8000;
    }
    p->start_position = m->position;
    p->unk_4F0 = m->position;
    p->unk_448 = rand_range_signed_us(0.0f, 20.0f) * DEG_TO_RAD(1.0f);
    p->reaction.state = 17;
    p->unk_390 = 120;
    p->unk_394 = 200;
    p->unk_35C = DEG_TO_RAD(160.0f);
    p->unk_358 = -DEG_TO_RAD(160.0f);
    p->unk_354 = DEG_TO_RAD(90.0f);
    p->reaction.behavior = 4;
    p->reaction.probe_range = 0.5f;
    p->reaction.probe_offset = 0.5f;
    p->reaction.repel = 0.15f;
    p->reaction.no_flinch = 1;
    if (rand_below_us(2)) {
        p->reaction.death_sequence = 9;
        p->reaction.death_end_frame = 17;
        p->reaction.death_stop_frame = 11;
    } else {
        p->reaction.death_end_frame = 19;
        p->reaction.death_sequence = 10;
        p->reaction.death_stop_frame = 10;
    }
    p->reaction.hit_speed = 0.25f;
    p->reaction.hit_up_speed = NTSC_FRAME_TIME;
    p->reaction.hit_acceleration = 0.0069444445f;
    p->reaction.hit_fall_acceleration = 0.0097222226f;
    p->reaction.damping = 0.00055555557f;
    p->reaction.death_key = 4;
    p->reaction.finish_frame = 255;
    p->reaction.checks_ground = 1;
    p->reaction.light_hit_key = 0;
    p->reaction.heavy_hit_key = 0;
    p->reaction.minimum_height = m->position.z - 10.0f;
    p->walker.step_down = 1.0f;
    p->walker.radius = 0.5f;
    p->walker.clearance = 0.25f;
    p->walker.step_up = 0.65f;
    p->walker.max_slope = DEG_TO_RAD(89.0f);
    p->walker.turn_limit = DEG_TO_RAD(10.0f);
    p->walker.gravity = 0.0013888889f;
    p->walker.stop_distance = 0.3f;
    walker_set_params(m, 0.0022222223f, 0.041666668f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance = 20;
    p->damage.look_height = 14;
    if (p->damage.max_health == 0) {
        p->damage.health = 1.0f;
        p->damage.max_health = 1;
    }
    id = m->uid;
    if (D_L22_00236640_003B4E48.spent[(s16)id] || (b = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], b = (id & 1) ? (b >> 4) & 7 : b & 7)) {
        p->damage.life_state = 1;
    } else {
        p->damage.life_state = 3;
    }
    p->damage.hit_sound = 1;
    p->damage.aim_height = 0.5f;
    if (level_current_us == 22) {
        p->damage.riftable = 0;
        p->damage.suckable = 0;
    }
    p->timer_450 = 0;
    p->unk_4AC = -1;
    p->timer_454 = 0;
    p->unk_458 = 0;
    p->unk_45C = 0;
    p->unk_490 = 0;
    p->unk_494 = 0;
    p->unk_498 = 0;
    p->unk_49C = 0;
    p->unk_4A0 = 0;
    p->unk_4A4 = 0;
    p->unk_460 = 0;
    p->unk_480 = 0;
    p->unk_484 = 0;
    p->child = 0;
    p->unk_47C = 0;
    id = m->uid;
    if (D_L22_00236640_003B4E48.spent[(s16)id] || (c = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], (id & 1) ? (c >> 4) & 7 : c & 7)) {
        (p->unk_4A0)++;
    }
    if (p->unk_488) {
        p->child = moby_spawn_us(0x1A3C, 128);
        if (p->child) {
            moby_follow_parent(p->child, m);
            p->child->update_dist = 0;
            p->child->draw_dist = m->draw_dist;
            p->child->collision = 0;
            p->child->mode_flags |= 2;
        }
    }
    rand_below_us(10);
    if (p->unk_470 != -1) {
        moby_anim_blend_us(m, 0, rand_below_us((*(u8 **)&m->pclass->sequences[0])[0x10]), 0);
        moby_set_state(m, 1, 0);
    } else {
        moby_anim_blend_us(m, 0, rand_below_us((*(u8 **)&m->pclass->sequences[0])[0x10]), 0);
        moby_set_state(m, 4, 1);
    }
    return 0;
}
/* localdecomp:end func_L22_003B4E48 */
