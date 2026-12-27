#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "names/variants/levels/28_aquatos_sewers/gameplay/two_hit_breakable_update_aquatos_sewers.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L28_00395B70 */
extern struct UidSpentFlagsBlock uid_spent_flags_block_aquatos_sewers;
extern u8 moby_kill_counts[];
extern s32 level_current;
extern u8 zero_vector[8];
extern s32 damage_queue_get(struct Moby *, s32, s32);
extern void moby_set_triggered(struct Moby *, s32);
extern void moby_play_sound(s32, s32, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void crate_debris_spawn(struct Moby *, s32, void *, f32, f32, f32, f32, s32, f32, f32,
                              s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(struct Moby *);

/* Update of a breakable that takes two hits. On the second it plays a sound, spawns an effect
   moby and debris, adds one to its saved destroy count (the moby_kill_counts nibble for its id,
   capped at 7) and removes itself; a new one removes itself at once if that count is already
   non-zero. */
void two_hit_breakable_update_aquatos_sewers(struct Moby *moby) {
    struct TwoHitBreakableUpdateAquatosSewersVars *hits_left = moby->pvar;
    struct Moby *effect;
    s32 uid;
    s32 saved_uid;
    s32 destroy_count;

    if (moby->state == 0) {
        uid = moby->uid;
        if (uid_spent_flags_block_aquatos_sewers.spent[(s16)uid] == 0) {
            destroy_count = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)];
            if (uid & 1)
                destroy_count = (destroy_count >> 4) & 7;
            else
                destroy_count = destroy_count & 7;
            if (destroy_count == 0) {
                hits_left->timer = 2;
                moby->state = 1;
                goto next;
            }
        }
        moby_remove(moby);
        return;
    }
next:
    if (damage_queue_get(moby, 0x10000, 0) != 0) {
        hits_left->timer -= 1;
        moby_set_triggered(moby, 1);
        if (hits_left->timer == 0) {
            moby_play_sound(0, 0, moby);
            effect = moby_spawn(0x8C4, 0x80);
            moby_follow_parent(effect, moby);
            effect->position.z += 1.5f;
            crate_debris_spawn(moby, 15, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                              -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            saved_uid = moby->uid;
            if (saved_uid & 1) {
                if (((moby_kill_counts[((s16)saved_uid >> 1) + (level_current << 10)] >> 4) & 7) != 7)
                    moby_kill_counts[((s16)saved_uid >> 1) + (level_current << 10)] += 0x10;
            } else {
                if ((moby_kill_counts[((s16)saved_uid >> 1) + (level_current << 10)] & 7) != 7)
                    moby_kill_counts[((s16)saved_uid >> 1) + (level_current << 10)] += 1;
            }
            moby_remove(moby);
        } else {
            moby->hit = 0xFF;
        }
    }
}
/* localdecomp:end func_L28_00395B70 */
