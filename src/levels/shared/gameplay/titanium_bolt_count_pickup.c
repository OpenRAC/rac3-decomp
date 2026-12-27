#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L02_00326BD8 */

extern struct StoryFlags story_flags;
extern s32 titanium_bolt_pickup_count;
extern s32 titanium_bolts_found_in_level(s32);
extern s32 titanium_bolts_in_level(s32);
extern void objectives_refresh_all(void);
extern void message_show(s32, s32, s32);

/* Counts one more pickup, then totals two per-level values over all 36 levels; the first time
   the first total reaches the second (probably collected against available) it sets a flag and
   shows message 4784. */
void titanium_bolt_count_pickup(void) {
    s32 collected;
    s32 available;
    s32 i;

    titanium_bolt_pickup_count++;
    if (story_flags.done == 0) {
        collected = 0;
        available = 0;
        for (i = 0; i < 36; i++) {
            collected += titanium_bolts_found_in_level(i);
            available += titanium_bolts_in_level(i);
        }
        if (collected >= available) {
            story_flags.done = 1;
            objectives_refresh_all();
            message_show(4784, -1, 0);
        }
    }
}
/* localdecomp:end func_L02_00326BD8 */
