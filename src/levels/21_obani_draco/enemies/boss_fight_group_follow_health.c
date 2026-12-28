#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_21.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/obani_draco_records.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L21_00338DF8 */
extern s16 *level_moby_groups[];
extern u8 *level_moby_array_base;
__asm__(".extern D_L21_001DED9C, 16");
extern s32 moby_group_last_index;
extern s32 boss_group_last_state_valid;
__asm__(".extern D_L21_001E065C, 4");
extern s32 boss_group_last_state;
__asm__(".extern D_L21_001E0658, 4");
extern s32 boss_fight_group_member_is_out(void *arg0);
extern s32 rand_below(s32);
extern void boss_fight_group_member_set_variant(void *arg0, s32 arg1);
extern void phoenix_actor_enter_state_6(s32 a0);


/* Walks the moby group (vars +0x34), lists the members `boss_fight_group_member_is_out` rejects, and
   when the moby's byte +0x20 changes from a value other than 0 and 1 runs
   `boss_fight_group_member_set_variant` on a random half of them; then, when the listed share is above the
   ratio in the vars of entity (vars +0x24), `phoenix_actor_enter_state_6` on one of them at random. */
void boss_fight_group_follow_health(struct Moby *moby) {
    struct BossFightGroupFollowHealthVars *pvars = moby->pvar;
    struct BossFightGroupFollowHealthBossPvars *boss_pvars;
    u16 *member_ref;
    u8 *member;
    s32 alive_indices[0x34];
    s32 member_count;
    s32 alive_count;
    s32 k;
    s32 phase;
    s32 last_phase;
    s32 phase_changed;

    member_count = 0;
    alive_count = 0;
    boss_pvars = *(u8 **)&((struct Moby *)(level_moby_array_base + (pvars->moby_index << 8)))->pvar;
    member_ref = ((u16 * *)&level_moby_groups)[pvars->level_moby_group_index];
    while ((pvars->level_moby_group_index & 0xFF) != 0xFF && pvars->level_moby_group_index <= moby_group_last_index && member_ref != 0 &&
           ((s16)member_ref[-1] >= 0 || member_ref == ((u16 * *)&level_moby_groups)[pvars->level_moby_group_index])) {
        member = level_moby_array_base + ((*member_ref & 0x7FFF) << 8);
        if (member == 0) break;
        if (boss_fight_group_member_is_out(member) == 0) {
            alive_indices[alive_count++] = member_count;
        }
        member_count++;
        member_ref++;
    }
    if (alive_count == 0) {
        return;
    }
    phase_changed = 0;
    if (boss_group_last_state_valid == 0) {
        boss_group_last_state = moby->state;
        boss_group_last_state_valid = 1;
    }
    phase = moby->state;
    last_phase = boss_group_last_state;
    if (phase != last_phase) {
        phase_changed = last_phase != 0;
        if (last_phase == 1) {
            phase_changed = 0;
        }
    }
    boss_group_last_state = phase;
    if (phase_changed) {
        for (k = 0; k < alive_count; k++) {
            if (rand_below(2) == 0) {
                u16 *row = ((u16 * *)&level_moby_groups)[pvars->level_moby_group_index] + alive_indices[k];
                member = level_moby_array_base + ((*row & 0x7FFF) << 8);
                boss_fight_group_member_set_variant(member, rand_below(5));
            }
        }
    }
    if (boss_pvars->unk_30 / boss_pvars->unk_34 < (f32)alive_count / (f32)member_count) {
        u16 *row;
        s32 *q;
        q = &alive_indices[rand_below(alive_count)];
        row = ((u16 * *)&level_moby_groups)[pvars->level_moby_group_index] + *q;
        member = level_moby_array_base + ((*row & 0x7FFF) << 8);
        phoenix_actor_enter_state_6((s32)member);
    }
}
/* localdecomp:end func_L21_00338DF8 */

/* localdecomp:start func_L21_00339088 */
__asm__(".extern D_L21_001DED9C, 16");
extern void item_machine_request_item(u8 *, s32);

/* Calls `item_machine_request_item` with 0 on every member of the group whose id is at pvars +0x3C. */
void boss_fight_machines_produce(struct Moby *moby) {
    struct BossFightVars *pvars = moby->pvar;
    s16 *member_ref = level_moby_groups[pvars->level_moby_group_index];
    u8 *member;
    s32 i;

    while (i = pvars->level_moby_group_index, (u8)i != 0xFF && i <= moby_group_last_index && member_ref != 0 && (member_ref[-1] >= 0 || member_ref == level_moby_groups[i])) {
        member = level_moby_array_base + ((*(u16 *)member_ref & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        item_machine_request_item(member, 0);
        member_ref++;
    }
}
/* localdecomp:end func_L21_00339088 */

/* localdecomp:start func_L21_00339148 */
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);

/* Sets the camera distance to 7 units and tilts it by 20 degrees. */
void obani_boss_camera_setup(void) {
    camera_set_distance(0, 0, 7.0f, 0.003f);
    camera_set_tilt(0, DEG_TO_RAD(20.0f));
}
/* localdecomp:end func_L21_00339148 */

/* localdecomp:start func_L21_00339190 */
extern u8 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 vec_distance_xy(void *, void *);
extern s32 segment_clip_vertical_cylinder(void *, void *, void *, void *, void *, void *, void *, f32);

/* `segment_clip_vertical_cylinder` takes a float (in $f12) after its seven pointers: retail loads the
   9.0f of the range test straight into $f12 because the same value is that argument. */
void obani_boss_keep_in_arena(struct Moby *moby, f32 *target, s32 collide) {
    u8 *position = &moby->position;
    f32 hit_point[4] __attribute__((aligned(16)));
    f32 clamped[4] __attribute__((aligned(16)));
    f32 a;
    f32 b;

    if (vec_distance_xy(position, &obani_arena_center) < 9.0f) {
        return;
    }
    if (collide == 0) {
        *(vu0_q *)&moby->position = *(vu0_q *)target;
        return;
    }
    if (segment_clip_vertical_cylinder(hit_point, clamped, &a, &b, &obani_arena_center, position, &obani_arena_center, 9.0f) != 1) {
        return;
    }
    clamped[2] = target[2];
    *(vu0_q *)&moby->position = *(vu0_q *)clamped;
}
/* localdecomp:end func_L21_00339190 */

/* localdecomp:start func_L21_00339248 */
/* Returns 1 if the moby's state is 6. */
s32 obani_boss_state_is_6(struct Moby *moby) {
    return (moby->state) == 6;
}
/* localdecomp:end func_L21_00339248 */

/* localdecomp:start func_L21_00339258 */
extern void moby_set_substate(struct Moby *a, u8 v);

/* Starts line idx from the moby's table at pvars +0x80 (probably a voice line), unless it was
   already used and force is 0, or the moby is already in a substate. Returns 1 if it started. */
s32 boss_fight_line_start(struct Moby *moby, s32 line, s32 force) {
    struct BossFightLineVars *pvars;
    s32 *line_ref;
    s32 used_mask;

    if (moby == 0) {
        return 0;
    }
    pvars = moby->pvar;
    if (moby->behavior != 0 || line == -1) {
        pvars->unk_CC = -1;
        return 0;
    }
    line_ref = (s32 *)&pvars->unk_20[96];
    line_ref += line;
    used_mask = line << 1;
    if (force != 0 || !(pvars->unk_1C & used_mask)) {
        pvars->unk_CC = *line_ref;
        pvars->unk_1C |= used_mask;
        moby_set_substate(moby, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L21_00339258 */

/* localdecomp:start func_L21_003392E0 */
extern StreamState sound_stream_state;

typedef struct {
    /* 0x00 */ u8 pad_00[0xCC];
    /* 0xCC */ s32 unk_CC;
} BossFightLineFinishedVars;


/*
 * If the moby is in a substate, clears its current line and returns it to substate 0. When certain
 * fields of `sound_stream_state` are set, it first forces the halfwords there to 5 (unless they
 * are 6 or 7). Returns 1 if the moby was in a substate.
 */
s32 boss_fight_line_stop(struct Moby *moby) {
    struct BossFightLineVars *pvars;
    struct StreamState *state_words;

    if (moby == 0) {
        return 0;
    }
    pvars = moby->pvar;
    if (moby->behavior != 0) {
        if (sound_stream_state.channels[1].handle != 0 || sound_stream_state.voice_request != -1 || sound_stream_state.channels[2].handle != 0 ||
            (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58)) {
            state_words = (struct StreamState *)&sound_stream_state;
            if ((u16)(state_words->unk_76 - 6) >= 2) state_words->unk_76 = 5;
            if ((u16)(state_words->unk_9E - 6) >= 2) state_words->unk_9E = 5;
        }
        pvars->unk_CC = -1;
        moby_set_substate(moby, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L21_003392E0 */

/* localdecomp:start func_L21_003393C0 */
/*
 * Whether the moby is set up (vars +0xCC is not -1) and its busy byte is clear. Same shape as
 * `controller_line_done`: a 64-bit `long` result that the int comparison is widened into with a
 * register copy.
 */
long boss_fight_line_finished(struct Moby *moby) {
    long result;

    if (moby == 0) {
        return 0;
    }
    result = 0;
    if (((BossFightLineFinishedVars *)moby->pvar)->unk_CC != -1) {
        s32 clear = moby->behavior == 0;
        result = clear;
    }
    return result;
}
/* localdecomp:end func_L21_003393C0 */
