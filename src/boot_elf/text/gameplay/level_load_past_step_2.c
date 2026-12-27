#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/level_load_past_step_2.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern s32 transition_load_started[];
s32 play_movie(s32);
extern s32 transition_load_progress;

/* localdecomp:start func_003BE2D0 */
/* Returns 1 when the flag at `transition_load_started` (set when a level transition starts) is nonzero and the
   background load has reached step 2. */
s32 level_load_past_step_2(void) {
    if (transition_load_started[0] != 0 && transition_load_progress >= 2) return 1;
    return 0;
}
/* localdecomp:end func_003BE2D0 */

/* localdecomp:start func_003BE2F8 */
extern s32 D_001DA5C4[];
extern s32 D_001DA5C8[];
extern s32 D_001DA5CC;
/* Resets three words of state: D_001DA5C4 to 0, D_001DA5C8 to -1 and D_001DA5CC to 0. */
void level_load_words_reset(void) {
    D_001DA5C4[0] = 0;
    D_001DA5C8[0] = -1;
    D_001DA5CC = 0;
}
/* localdecomp:end func_003BE2F8 */
