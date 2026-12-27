#include "common.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/globals_system.h"

/* localdecomp:start func_L04_004BAD40 */

extern struct LineSounds line_sounds_marcadia[];
extern u16 line_sound_next_id __attribute__((section(".sdata")));

static __inline__ void init_004BAD40(struct LineSounds *p) {
    p->unk_01 = -1;
    p->unk_02 = -1;
    p->unk_03 = -1;
    p->id = 0xFFFF;
    p->unk_0C = 0;
    p->radius = 0;
    p->unk_10 = 0xFFFFFFFF;
    p->unk_14 = 0;
    p->unk_18 = -1;
}

/* Claims a free line-sound record out of 12, resets it and gives it a new id. Returns it, or 0
   if all are in use. */
u8 *line_sound_alloc(void) {
    u16 i;
    struct LineSounds *record;

    for (i = 0; line_sounds_marcadia[i].active != 0 && i < 12; i++) {
    }
    if (i == 12) {
        return 0;
    }
    init_004BAD40(&line_sounds_marcadia[i]);
    record = &line_sounds_marcadia[i];
    record->id = line_sound_next_id++;
    record->active = 1;
    return (u8 *)record;
}
/* localdecomp:end func_L04_004BAD40 */
