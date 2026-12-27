#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L08_003A3C90 */
extern u8 *moby_array;
extern struct CheckpointSavedRecord checkpoint_saved_record;
extern u8 moby_kill_counts[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 point_in_shape_group(u8 *, s32);
extern s32 moby_is_triggered(void *);
extern f32 vec_distance_squared(void *, void *);

/* Tests the trigger conditions of set 0 or 1 (sel) in the moby's pvars: the tracked point is
   inside a shape group, a linked moby has been triggered or was killed within 7 units of the
   point, or a second linked moby is gone (its index is then cleared). Returns 1 if any holds. */
s32 trigger_set_conditions_met(struct Moby *moby, s32 set)
{
    struct TwoPostAmbushEnemyVars *pvars = moby->pvar;
    s32 shape_group = set ? pvars->unk_2EC : pvars->unk_2D4;
    s32 trigger_index = set ? pvars->unk_2F4 : pvars->unk_2DC;
    s32 watched_index = set ? pvars->unk_2FC : pvars->unk_2E4;
    struct Moby *trigger_moby;

    if (shape_group != -1 && point_in_shape_group(&pvars->target_info.position, shape_group) != 0) {
        return 1;
    }
    if (trigger_index != -1) {
        s16 uid;
        s32 kill_byte;
        u16 uid_raw;
        trigger_moby = moby_array + (trigger_index << 8);
        if (moby_is_triggered(trigger_moby) != 0) {
            return 1;
        }
        uid_raw = trigger_moby->uid;
        uid = uid_raw;
        if (checkpoint_saved_record.arr[uid] != 0
            || ((kill_byte = moby_kill_counts[(uid >> 1) + (level_current << 10)]), ((uid_raw & 1) ? kill_byte >> 4 : kill_byte) & 7)) {
            if (vec_distance_squared(&pvars->target_info.position, &trigger_moby->position) < 49.0f) {
                return 1;
            }
        }
    }
    if (watched_index != -1) {
        struct Moby *watched_moby = moby_array + (watched_index << 8);
        if (watched_moby == 0 || watched_moby->state == 0xFE || watched_moby->state == 0xFD) {
            if (set) {
                pvars->unk_2FC = -1;
            } else {
                pvars->unk_2E4 = -1;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L08_003A3C90 */

/* localdecomp:start func_L08_003A3E20 */

/*
 * Returns 1 if the tracked point in the moby's pvars is inside the second shape group of set 0 or
 * 1 (sel).
 */
s32 trigger_set_second_group_entered(struct Moby *moby, s32 set) {
    struct TwoPostAmbushEnemyVars *pvars = moby->pvar;
    s32 shape_group;
    if (set != 0) {
        shape_group = pvars->shape_group_2F0;
    } else {
        shape_group = pvars->shape_group_2D8;
    }
    if (shape_group != -1) {
        if (point_in_shape_group(&pvars->target_info.position, shape_group) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A3E20 */
