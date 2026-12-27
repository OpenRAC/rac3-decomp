#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L22_003B6698 */
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern struct GuiseTalkerSpentRecord guise_talker_spent_record;
extern u8 moby_kill_counts[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

/* Initializes the talking creature: sets its draw and collision values, fills its pvars
   (turning, movement, damage and conversation settings), marks it already beaten if the level's
   kill table says so, creates the moby it holds when one is asked for, and picks the starting
   state. Always returns 0. */
s32 guise_talker_init(struct Moby *moby) {
    struct GuiseTalkerVars *pvars;
    s32 uid, b, c;

    moby->update_dist = 64;
    moby->scale = moby->pclass->scale * 1.25f;
    pvars = moby->pvar;
    if (rand_below(2)) {
        moby->mode_flags |= 0x8000;
    }
    pvars->start_position = moby->position;
    pvars->unk_4F0 = moby->position;
    pvars->unk_448 = rand_range_signed(0.0f, 20.0f) * 0.017453292f;
    pvars->reaction.state = 17;
    pvars->unk_390 = 100;
    pvars->unk_394 = 167;
    pvars->unk_35C = 2.7925267f;
    pvars->unk_358 = -2.7925267f;
    pvars->unk_354 = 1.5707964f;
    pvars->reaction.behavior = 4;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.no_flinch = 1;
    if (rand_below(2)) {
        pvars->reaction.death_sequence = 9;
        pvars->reaction.death_end_frame = 17;
        pvars->reaction.death_stop_frame = 11;
    } else {
        pvars->reaction.death_end_frame = 19;
        pvars->reaction.death_sequence = 10;
        pvars->reaction.death_stop_frame = 10;
    }
    pvars->reaction.hit_speed = 0.3f;
    pvars->reaction.hit_up_speed = 0.020000001f;
    pvars->reaction.hit_acceleration = 0.010000001f;
    pvars->reaction.hit_fall_acceleration = 0.014f;
    pvars->reaction.damping = 0.00080000004f;
    pvars->reaction.death_key = 4;
    pvars->reaction.finish_frame = 255;
    pvars->reaction.checks_ground = 1;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.minimum_height = moby->position.z - 10.0f;
    pvars->walker.step_down = 1.0f;
    pvars->walker.radius = 0.5f;
    pvars->walker.clearance = 0.25f;
    pvars->walker.step_up = 0.65f;
    pvars->walker.max_slope = 1.553343f;
    pvars->walker.turn_limit = 0.17453292f;
    pvars->walker.gravity = 0.002f;
    pvars->walker.stop_distance = 0.3f;
    walker_set_params(moby, 0.0032000002f, 0.050000004f, 0.0050265486f, 0.12566371f);
    pvars->damage.look_distance = 20;
    pvars->damage.look_height = 14;
    if (pvars->damage.max_health == 0) {
        pvars->damage.health = 1.0f;
        pvars->damage.max_health = 1;
    }
    uid = moby->uid;
    if (guise_talker_spent_record.spent[(s16)uid] || (b = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)], b = (uid & 1) ? (b >> 4) & 7 : b & 7)) {
        pvars->damage.life_state = 1;
    } else {
        pvars->damage.life_state = 3;
    }
    pvars->damage.hit_sound = 1;
    pvars->damage.aim_height = 0.5f;
    if (level_current == 22) {
        pvars->damage.riftable = 0;
        pvars->damage.suckable = 0;
    }
    pvars->timer_450 = 0;
    pvars->unk_4AC = -1;
    pvars->timer_454 = 0;
    pvars->unk_458 = 0;
    pvars->unk_45C = 0;
    pvars->unk_490 = 0;
    pvars->unk_494 = 0;
    pvars->unk_498 = 0;
    pvars->unk_49C = 0;
    pvars->unk_4A0 = 0;
    pvars->unk_4A4 = 0;
    pvars->unk_460 = 0;
    pvars->unk_480 = 0;
    pvars->unk_484 = 0;
    pvars->child = 0;
    pvars->unk_47C = 0;
    uid = moby->uid;
    if (guise_talker_spent_record.spent[(s16)uid] || (c = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)], (uid & 1) ? (c >> 4) & 7 : c & 7)) {
        (pvars->unk_4A0)++;
    }
    if (pvars->unk_488) {
        pvars->child = moby_spawn(0x1A3C, 128);
        if (pvars->child) {
            moby_follow_parent(pvars->child, moby);
            pvars->child->update_dist = 0;
            pvars->child->draw_dist = moby->draw_dist;
            pvars->child->collision = 0;
            pvars->child->mode_flags |= 2;
        }
    }
    rand_below(10);
    if (pvars->unk_470 != -1) {
        moby_anim_blend(moby, 0, rand_below((*(u8 **)&moby->pclass->sequences[0])[0x10]), 0);
        moby_set_state(moby, 1, 0);
    } else {
        moby_anim_blend(moby, 0, rand_below((*(u8 **)&moby->pclass->sequences[0])[0x10]), 0);
        moby_set_state(moby, 4, 1);
    }
    return 0;
}
/* localdecomp:end func_L22_003B6698 */
