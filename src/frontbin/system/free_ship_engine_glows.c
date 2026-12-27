#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


extern s32 engine_glow_particles[];
extern void particle_free(s32);
/* localdecomp:start func_003BFE58 */
/* Frees the six engine glow particles and clears their slots. */
void free_ship_engine_glows(void) {
    s32 *glow = engine_glow_particles;
    s32 i;
    for (i = 5; i >= 0; i--, glow++) {
        if (*glow) { particle_free(*glow); *glow = 0; }
    }
}
/* localdecomp:end func_003BFE58 */
