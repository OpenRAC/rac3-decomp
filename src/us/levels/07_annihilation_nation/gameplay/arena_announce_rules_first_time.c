#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003349B0 */
typedef struct {
    u8 pad[0xC];
    u8 unk_0C;
    u8 pad2[3];
} Ent;

extern Ent D_L07_002B0D40_003349B0[];
extern struct ArenaAnnounceRulesObjective *arena_objective_get(s32, s32);
extern s32 sound_stream_queue_add(s32, u8 *, s32, s32);
extern s32 rand_int_us(s32, s32);

/* Picks and starts a sound or speech entry (`sound_stream_queue_add` with a 0x78 argument) for the moby:
 * id 0x3A if its table entry's flag is set, otherwise 0x2B, 0x36, 0x2D or 0x2F by what the
 * looked-up record has set, else a random id 0x27-0x29. */
void arena_announce_rules_first_time_us(struct Moby *a0) {
    u8 *s = a0->pvar;
    u8 idx = s[0x9E];
    struct ArenaAnnounceRulesObjective *r;
    s32 done = 0;

    if (((Ent *)((u8 *)D_L07_002B0D40_003349B0 + (idx << 4)))->unk_0C == 0) {
        r = arena_objective_get(idx, s[0x9F]);
        if (r->unk_04 != -1) {
            sound_stream_queue_add(0x2B, a0, 0, 0x78);
            done = 1;
        }
        if (done == 0) {
            if (r->unk_02 != 0) {
                sound_stream_queue_add(0x36, a0, 0, 0x78);
                done = 1;
            }
        }
        if (done == 0) {
            if (r->unk_08 != -1) {
                sound_stream_queue_add(0x2D, a0, 0, 0x78);
                done = 1;
            }
        }
        if (done == 0) {
            if (r->unk_03 != 0) {
                sound_stream_queue_add(0x2F, a0, 0, 0x78);
                done = 1;
            }
        }
    } else {
        sound_stream_queue_add(0x3A, a0, 0, 0x78);
        done = 1;
    }
    if (done == 0) {
        sound_stream_queue_add(rand_int_us(0x27, 0x29) & 0xFF, a0, 0, 0x78);
    }
}
/* localdecomp:end func_L07_003349B0 */
