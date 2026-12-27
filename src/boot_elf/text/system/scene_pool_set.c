#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/scene_pool_set.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
s32 play_movie(s32);

/* localdecomp:start func_003BE068 */
extern s32 scene_pool_skip_index;
extern s32 scene_pool_count;
extern s32 scene_pool_list[];
extern s8 scene_pool_used[];
/* Sets the list of up to 10 scenes that `scene_pool_pick_random` picks from, marks them all unused, and
   records the list length and an index to leave out of the all-used test. */
void scene_pool_set(s32 count, s32 *scenes, s32 skip_index) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (i < count) scene_pool_list[i] = scenes[i];
        else scene_pool_list[i] = -1;
        scene_pool_used[i] = 0;
        }
    scene_pool_skip_index = skip_index;
    scene_pool_count = count;
}
/* localdecomp:end func_003BE068 */

/* localdecomp:start func_003BE0C0 */
extern s8 scene_pool_used_last[];

/* Clears the ten used marks of the scene list. */
void scene_pool_clear_used(void) {
    s32 i;
    s8 *used;

    i = 9;
    used = scene_pool_used_last;
    do {
        *used = 0;
        i -= 1;
        used -= 1;
    } while (i >= 0);
}
/* localdecomp:end func_003BE0C0 */
