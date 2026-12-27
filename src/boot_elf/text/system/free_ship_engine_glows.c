#include "common.h"
#include "names/boot_elf.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/particles_types.h"
#include "structs/effects_types.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern void particle_free(s32);
u8 scene_update(void);

/* localdecomp:start func_003C0210 */
extern s32 ship_engine_glows[];
/* Frees the six engine glow particles and clears their slots. */
void free_ship_engine_glows(void) {
    s32 *glow = ship_engine_glows;
    s32 i;
    for (i = 5; i >= 0; i--, glow++) {
        if (*glow) { particle_free(*glow); *glow = 0; }
    }
}
/* localdecomp:end func_003C0210 */
