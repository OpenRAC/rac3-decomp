#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"

LINKER_REMNANT("asm/levels", func_L03_0034B2F0);

/* localdecomp:start func_L03_0034B348 */
extern u8 level_current;
extern u8 story_flags[];
extern u8 player_bolts[];
extern struct Hero hero;
extern void request_level_change(s32 a0, s32 a1);
/* Records the current level number, clears a set of per-visit counters and flags, and requests a
   change to the given level. */
void level_visit_start(s32 level) {
    u8 current_level = level_current;
    struct StoryFlag *p = story_flags;
    struct Hero *g = &hero;
    struct PlayerBolt *q;
    s32 *slot;
    s32 i;
    p->current_level = current_level;
    p->unk_52 = 0;
    p->unk_55 = 0;
    p->unk_56 = 0;
    g->unavailable = 0;
    p->unk_57 = 0;
    g->vidcomic_flags = 0;
    q = player_bolts;
    q->unk_72 = 0;
    q->unk_70 = 0;
    q->unk_74 = 0;
    q->unk_76 = 0;
    q->unk_75 = 0;
    q->unk_77 = 0;
    slot = (s32 *)&q->unk_5C[16];
    for (i = 3; i >= 0; i--) {
        *slot-- = 0;
    }
    request_level_change(level, 1);
}
/* localdecomp:end func_L03_0034B348 */
