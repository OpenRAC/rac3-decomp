#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L01_003104B8 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} EffectTimerEntry;
extern EffectTimerEntry *effect_timer_entries;
extern s32 timer_tick(void *);

/* Goes through the ten-entry table and, for each entry tagged with `key`, counts its timer down;
   an entry whose timer has run out is cleared. */
void effect_clear_finished_entry(s32 key) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (effect_timer_entries[i].b == key && timer_tick(&effect_timer_entries[i].c)) {
            effect_timer_entries[i].b = 0;
            effect_timer_entries[i].a = 0;
        }
    }
}
/* localdecomp:end func_L01_003104B8 */
